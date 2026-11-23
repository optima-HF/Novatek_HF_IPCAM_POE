self.Decoder = class {
  constructor() {
    this.frameQueue = [];
    this.isDecoding = false;
    this.lastFrame = null;
    this.sps = null;
    this.pps = null;
    this.vps = null;
    this.lastBuffer = null;
    this.needKeyFrame = true;
    this.codecType = null;
    this._wasmLoaded = false;

    // ---- 低延迟策略参数（H.264 偏实时；H.265 高码率适当放宽，避免 6M 主码流一顿一顿）----
    this.MAX_BACKLOG_FRAMES = 15;
    this.HARD_BACKLOG_FRAMES = 60;
    this.CATCHUP_HARD_BACKLOG_FRAMES = 300;
    this.SKIP_OUTPUT_BACKLOG = 2;
    this.MIN_OUTPUT_INTERVAL_MS = 50;
    this._lastOutputMs = 0;
    this._caughtUp = false;
    this._firstOutputPosted = false;
    this._yieldChannel = null;
    this._yieldCounter = 0;
    // 录像回放不能丢帧/跳帧，由 loadwasm 消息传入 false 关闭低延迟策略
    this.lowLatency = true;
  }

  _applyCodecLatencyProfile() {
    if (this.codecType === 1) {
      this.MAX_BACKLOG_FRAMES = 36;
      this.HARD_BACKLOG_FRAMES = 90;
      this.CATCHUP_HARD_BACKLOG_FRAMES = 360;
      this.SKIP_OUTPUT_BACKLOG = 8;
    } else {
      this.MAX_BACKLOG_FRAMES = 15;
      this.HARD_BACKLOG_FRAMES = 60;
      this.CATCHUP_HARD_BACKLOG_FRAMES = 300;
      this.SKIP_OUTPUT_BACKLOG = 2;
    }
  }

  /**
   * 让出事件循环以便接收新帧 / reset / close 消息。
   * 用 MessageChannel 而不是 setTimeout(0)：后者连续嵌套会被浏览器钳到 ≥4ms，
   * 积压追赶时每帧白白多等 4ms。
   */
  _yield() {
    if (typeof MessageChannel === 'undefined') {
      return new Promise(r => setTimeout(r, 0));
    }
    if (!this._yieldChannel) {
      this._yieldChannel = new MessageChannel();
    }
    const ch = this._yieldChannel;
    return new Promise(resolve => {
      ch.port1.onmessage = () => {
        ch.port1.onmessage = null;
        resolve();
      };
      ch.port2.postMessage(0);
    });
  }

  /** 无状态关键帧判断（按已知 codec 精确匹配，只扫描帧头部），用于积压时选择安全的跳转点。 */
  _isIdrFrame(buffer) {
    const arr = buffer instanceof Uint8Array ? buffer : new Uint8Array(buffer);
    // 按第一个 VCL NAL 判定；VPS/SPS/PPS/SEI 较大时 IDR 可能在 4KB 之后，所以扫描整帧（命中 VCL 即返回）
    const limit = arr.length - 4;
    const h265 = this.codecType === 1;
    for (let i = 0; i < limit; i++) {
      if (arr[i] === 0 && arr[i + 1] === 0 && arr[i + 2] === 1) {
        const b = arr[i + 3];
        if (h265) {
          const t = (b >> 1) & 0x3f;
          if (t < 32) return t >= 16 && t <= 21;
        } else {
          const t = b & 0x1f;
          if (t === 5) return true;
          if (t === 1) return false;
        }
        i += 3;
      }
    }
    return false;
  }

  /** 非参考帧（H.265 子层非参考 TRAIL_N/TSA_N/STSA_N/RADL_N/RASL_N，H.264 nal_ref_idc=0）：丢弃不影响后续解码。 */
  _isDisposableFrame(arr) {
    const limit = Math.min(arr.length - 4, 4096);
    const h265 = this.codecType === 1;
    for (let i = 0; i < limit; i++) {
      if (arr[i] !== 0 || arr[i + 1] !== 0 || arr[i + 2] !== 1) continue;
      const b = arr[i + 3];
      if (h265) {
        // 子层非参考帧仍可能被更高时间层引用（编码器开 SVC-T 时），丢掉会马赛克；H.265 只靠跳输出和按 IDR 截断追帧
        return false;
      } else {
        const t = b & 0x1f;
        if (t === 5) return false;
        if (t === 1) return ((b >> 5) & 3) === 0;
      }
    }
    return false;
  }

  /** 积压控制：保证端到端延迟有界，而不是随解码落后无限增长。 */
  _trimBacklog() {
    if (!this.lowLatency) return;
    const q = this.frameQueue;
    if (q.length <= this.MAX_BACKLOG_FRAMES) return;
    // 从尾部往前找最新的关键帧；跳到它之后，之前的陈旧帧全部丢弃（P 帧依赖的参考链随之整体丢弃，画面不会花）。
    for (let i = q.length - 1; i > 0; i--) {
      if (this._isIdrFrame(q[i].buffer)) {
        q.splice(0, i);
        return;
      }
    }
    const hard = this._caughtUp ? this.HARD_BACKLOG_FRAMES : this.CATCHUP_HARD_BACKLOG_FRAMES;
    if (q.length > hard) {
      // 积压严重且没有关键帧可跳：只能清空并等下一个关键帧
      this.frameQueue = [];
      this.needKeyFrame = true;
      this._waitIdrAfterDrop = true;
      try {
        if (self.Module && typeof self.Module._flushDecoder === 'function') {
          self.Module._flushDecoder();
        }
      } catch (e) {}
    }
  }

  loadWASM(event) {
    const libPath = event.data.libPath;
    const newCodecType = event.data.codecType;
    if (event.data.lowLatency === false) this.lowLatency = false;

    if (!self.Module) {
      this.codecType = newCodecType;
      this._applyCodecLatencyProfile();
      self.Module = {
        locateFile(wasm) {
          return libPath + wasm;
        }
      };
      self.importScripts(`${libPath}libffmpeg_264_265.js`);
      self.Module.onRuntimeInitialized = () => {
        this._wasmLoaded = true;
        this.openDecoder();
        this.onWasmLoaded();
        if (this.frameQueue.length > 0) {
          this.processQueue();
        }
      };
    } else if (this.codecType !== newCodecType) {
      this.codecType = newCodecType;
      this._applyCodecLatencyProfile();
      if (this._wasmLoaded && self.Module._flushDecoder && self.Module._closeDecoder) {
        try {
          self.Module._flushDecoder();
          self.Module._closeDecoder();
        } catch (e) {}
      }
      this.openDecoder();
    }
  }

  openDecoder() {
    const that = this;
    // console.log(self.Module.addFunction());
    const videoCallback = self.Module.addFunction(
      function (addr_y, addr_u, addr_v, stride_y, stride_u, stride_v, width, height, pts) {

        try {
          const backlog = that.frameQueue.length;
          const keyOut = that._lastBufferIsKey;
          if (that.lowLatency && that._firstOutputPosted && !keyOut) {
            if (that.codecType === 1) {
              // 6M H.265 软解长期慢于实时，队列常驻积压；按积压丢输出会变成只显示关键帧。
              // 改为限速输出（与主线程 HEVC 软解绘制上限一致），落后时仍保持连续画面。
              const now = performance.now();
              if (backlog > 0 && now - (that._lastOutputMs || 0) < that.MIN_OUTPUT_INTERVAL_MS) {
                return;
              }
              that._lastOutputMs = now;
            } else if (backlog > that.SKIP_OUTPUT_BACKLOG) {
              return;
            }
          }
          const ySize = stride_y * height;
          const uSize = (stride_u * height) / 2;
          const vSize = (stride_v * height) / 2;

          const out_y = self.Module.HEAPU8.subarray(addr_y, addr_y + ySize);
          const out_u = self.Module.HEAPU8.subarray(addr_u, addr_u + uSize);
          const out_v = self.Module.HEAPU8.subarray(addr_v, addr_v + vSize);

          const obj = {
            stride_y,
            stride_u,
            stride_v,
            width,
            height,
            buf_y: new Uint8Array(out_y),
            buf_u: new Uint8Array(out_u),
            buf_v: new Uint8Array(out_v),
            pts
          };

          if (keyOut) {
            // lastFrame 留一份拷贝（每个 GOP 仅一次）：obj 的缓冲区随后会被转移（transfer）给主线程
            that.lastFrame = {
              stride_y,
              stride_u,
              stride_v,
              width,
              height,
              buf_y: obj.buf_y.slice(),
              buf_u: obj.buf_u.slice(),
              buf_v: obj.buf_v.slice(),
              pts
            };
            that.needKeyFrame = false;
          }

          that._firstOutputPosted = true;
          that.onDecoded(obj);
        } catch (err) {
          console.warn('[Decoder] callback error:', err);
        }
      }
    );
    // console.log('[Decoder] openDecoder with codecType:',);
    const ret = self.Module._openDecoder(that.codecType, videoCallback, 2);
    if (ret !== 0) {
      console.error('[Decoder] openDecoder failed', ret);
    }
  }

  dataIn(data) {
    const buffer = data.data;

    // 积压清空 / 解码失败后必须等关键帧：继续喂 P 帧只会花屏或一直解不出
    if (this._waitIdrAfterDrop || this.needKeyFrame) {
      // 参数集（VPS/SPS/PPS）即使在等 IDR 时也要收下，H.265 软解缺它们会永久不出图
      const isIdr = this._isIdrFrame(buffer);
      const isParamOnly = this._isParamSetOnly(buffer);
      if (!isIdr && !isParamOnly) {
        this._droppedWhileWaiting = (this._droppedWhileWaiting || 0) + 1;
        if (!this._keyFrameRequested || this._droppedWhileWaiting % 50 === 0) {
          this._keyFrameRequested = true;
          try {
            self.postMessage({ type: 'needKeyFrame' });
          } catch (e) {}
        }
        return;
      }
      if (isIdr) {
        this.needKeyFrame = false;
        this._waitIdrAfterDrop = false;
        this._keyFrameRequested = false;
        this._droppedWhileWaiting = 0;
      }
    }

    this.frameQueue.push({
      buffer,
      pts: data.pts,
      width: data.width,
      height: data.height
    });

    this.lastBuffer = buffer;

    if (this._wasmLoaded) {
      this._trimBacklog();
    }

    if (!this.isDecoding && this._wasmLoaded && self.Module && self.Module._malloc) {
      this.processQueue();
    }
  }

  /** 是否仅含参数集 NAL（无 VCL），用于等关键帧期间仍接收 VPS/SPS/PPS */
  _isParamSetOnly(buffer) {
    const arr = buffer instanceof Uint8Array ? buffer : new Uint8Array(buffer);
    const limit = Math.min(arr.length - 4, 4096);
    const h265 = this.codecType === 1;
    let sawParam = false;
    let sawVcl = false;
    for (let i = 0; i < limit; i++) {
      if (arr[i] !== 0 || arr[i + 1] !== 0 || arr[i + 2] !== 1) continue;
      const b = arr[i + 3];
      if (h265) {
        const t = (b >> 1) & 0x3f;
        if (t === 32 || t === 33 || t === 34) sawParam = true;
        else if (t < 32) sawVcl = true;
      } else {
        const t = b & 0x1f;
        if (t === 7 || t === 8) sawParam = true;
        else if (t === 1 || t === 5) sawVcl = true;
      }
    }
    return sawParam && !sawVcl;
  }

  async processQueue() {
    if (this.isDecoding) return;
    if (
      !this._wasmLoaded ||
      !self.Module ||
      typeof self.Module._malloc !== 'function' ||
      typeof self.Module._free !== 'function' ||
      typeof self.Module._decodeData !== 'function'
    ) {
      return;
    }
    this.isDecoding = true;

    while (this.frameQueue.length) {
      const frame = this.frameQueue.shift();
      const typedArray = new Uint8Array(frame.buffer);
      const size = typedArray.length;
      let cacheBuffer = 0;

      if (this.lowLatency && this.frameQueue.length > this.SKIP_OUTPUT_BACKLOG && this._isDisposableFrame(typedArray)) {
        continue;
      }

      try {
        cacheBuffer = self.Module._malloc(size);

        if (cacheBuffer === 0) continue;

        self.Module.HEAPU8.set(typedArray, cacheBuffer);
        // 供输出回调判断"当前解码的这一帧是不是关键帧"（比扫描 lastBuffer 更准确，lastBuffer 是最新入队帧）
        this._lastBufferIsKey = this._isIdrFrame(typedArray);
        const ret = self.Module._decodeData(cacheBuffer, size, frame.pts);

        if (ret < 0) {
          console.warn('[Decoder] decodeData failed, waiting keyframe');
          this.needKeyFrame = true;
          this._waitIdrAfterDrop = true;
          if (!this._keyFrameRequested) {
            this._keyFrameRequested = true;
            try {
              self.postMessage({ type: 'needKeyFrame' });
            } catch (e) {}
          }
          if (this.lastFrame) {
            // 回放一份拷贝（transfer 会让原缓冲区失效）
            const lf = this.lastFrame;
            this.onDecoded({
              stride_y: lf.stride_y,
              stride_u: lf.stride_u,
              stride_v: lf.stride_v,
              width: lf.width,
              height: lf.height,
              buf_y: lf.buf_y.slice(),
              buf_u: lf.buf_u.slice(),
              buf_v: lf.buf_v.slice(),
              pts: lf.pts
            });
          }
          await this._yield();
          continue;
        }
      } catch (err) {
        console.warn('[Decoder] processQueue error:', err);
        this.frameQueue.unshift(frame);
        break;
      } finally {
        if (cacheBuffer !== 0) {
          try {
            self.Module._free(cacheBuffer);
          } catch (e) {}
        }
      }

      this._yieldCounter = (this._yieldCounter || 0) + 1;
      const yieldEvery = this.codecType === 1 ? 4 : 1;
      if ((this._yieldCounter % yieldEvery) === 0) {
        await this._yield();
      }
    }

    this._caughtUp = true;
    this.isDecoding = false;
  }
  isKeyFrame(buffer) {
    const arr = new Uint8Array(buffer);
    let hasKeyFrame = false;

    for (let i = 0; i < arr.length - 4; i++) {

      if (arr[i] === 0 && arr[i + 1] === 0 && arr[i + 2] === 1) {
        const nalUnitType = arr[i + 3] & 0x1f;
        const nalUnitTypeH265 = (arr[i + 3] >> 1) & 0x3f;


        if (nalUnitType === 5) {
          hasKeyFrame = true;
        } else if (nalUnitType === 7) {
          this.sps = arr.slice(i, this.findNALUnitEnd(arr, i)); // SPS
        } else if (nalUnitType === 8) {
          this.pps = arr.slice(i, this.findNALUnitEnd(arr, i)); // PPS
        }

        if (nalUnitTypeH265 === 19 || nalUnitTypeH265 === 20 || (nalUnitTypeH265 >= 16 && nalUnitTypeH265 <= 21)) {
          hasKeyFrame = true;
        } else if (nalUnitTypeH265 === 32) {
          this.vps = arr.slice(i, this.findNALUnitEnd(arr, i)); // VPS
        } else if (nalUnitTypeH265 === 33) {
          this.sps = arr.slice(i, this.findNALUnitEnd(arr, i)); // SPS
        } else if (nalUnitTypeH265 === 34) {
          this.pps = arr.slice(i, this.findNALUnitEnd(arr, i)); // PPS
        }
      }
    }


    if (hasKeyFrame && (!this.sps || !this.pps)) {
      // 参数集尚未缓存（个别固件把 VPS/SPS/PPS 放在相邻包里）：先放行一次，
      // 真正解不出来会走 decodeData<0 分支再次请求关键帧，不会永久卡住
      return true;
    }

    return hasKeyFrame && this.sps && this.pps;
  }

  findNALUnitEnd(arr, start) {
    let i = start + 3;
    while (i < arr.length - 3) {
      if (arr[i] === 0 && arr[i + 1] === 0 && arr[i + 2] === 1) return i;
      i++;
    }
    return arr.length;
  }

  close() {
    if (this._wasmLoaded && self.Module._flushDecoder && self.Module._closeDecoder) {
      try {
        self.Module._flushDecoder();
        self.Module._closeDecoder();
      } catch (e) {}
    }
    this.frameQueue = [];
    this.needKeyFrame = true;
  }

  reset() {
    this.frameQueue = [];
    this.isDecoding = false;
    this.lastFrame = null;
    this.lastBuffer = null;
    this.needKeyFrame = true;
    this._waitIdrAfterDrop = false;
    this._caughtUp = false;
    this._firstOutputPosted = false;
    if (
      this._wasmLoaded &&
      self.Module &&
      typeof self.Module._flushDecoder === 'function' &&
      typeof self.Module._closeDecoder === 'function' &&
      typeof self.Module._openDecoder === 'function'
    ) {
      try {
        self.Module._flushDecoder();
        self.Module._closeDecoder();
        this.openDecoder();
      } catch (e) {
        console.warn('[Decoder] reset error:', e);
        this._wasmLoaded = false;
      }
    }
  }

  reloadWASM(event) {
    const libPath = event.data.libPath;
    this.frameQueue = [];
    this.isDecoding = false;
    this.lastFrame = null;
    this.lastBuffer = null;
    this.needKeyFrame = true;
    this.sps = null;
    this.pps = null;
    this.vps = null;
    this._wasmLoaded = false;

    if (self.Module) {
      try {
        if (typeof self.Module._flushDecoder === 'function' && typeof self.Module._closeDecoder === 'function') {
          self.Module._flushDecoder();
          self.Module._closeDecoder();
        }
      } catch (e) {
        console.warn('[Decoder] reloadWASM close error:', e);
      }
    }

    self.Module = {
      locateFile(wasm) {
        return libPath + wasm;
      }
    };
    self.importScripts(`${libPath}libffmpeg_264_265.js`);
    self.Module.onRuntimeInitialized = () => {
      this._wasmLoaded = true;
      this.openDecoder();
      self.postMessage({ type: 'dataProcessorReady' });
      if (this.frameQueue.length > 0) {
        this.processQueue();
      }
    };
  }

  onWasmLoaded() {
    self.postMessage({ type: 'dataProcessorReady' });
  }

  onDecoded(data) {
    // 转移（零拷贝）而不是结构化克隆：1080p 每帧 ~3MB，4K ~12MB，克隆会明显拖慢软解
    const transfer = [];
    if (data && data.buf_y && data.buf_y.buffer) transfer.push(data.buf_y.buffer);
    if (data && data.buf_u && data.buf_u.buffer) transfer.push(data.buf_u.buffer);
    if (data && data.buf_v && data.buf_v.buffer) transfer.push(data.buf_v.buffer);
    self.postMessage({ type: 'decoded', data }, transfer);
  }
};
