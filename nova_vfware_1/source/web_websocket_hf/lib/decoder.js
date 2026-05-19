self.Decoder = class {
  constructor() {
    this.frameQueue = [];
    this.isDecoding = false;
    this.lastFrame = null;  // 只保存成功解码的关键帧
    this.sps = null;
    this.pps = null;
    this.vps = null;
    this.lastBuffer = null; // 上一帧的buffer
    this.needKeyFrame = true; // 切换流后必须等关键帧
    this.codecType = null;
    this._wasmLoaded = false;
  }

  loadWASM(event) {
    const libPath = event.data.libPath;
    const newCodecType = event.data.codecType;

    if (!self.Module) {
      this.codecType = newCodecType;
      self.Module = {
        locateFile(wasm) { return libPath + wasm; }
      };
      self.importScripts(libPath + 'libffmpeg_264_265.js');
      self.Module.onRuntimeInitialized = () => {
        this._wasmLoaded = true;
        this.openDecoder();
        this.onWasmLoaded();
        if (this.frameQueue.length > 0) {
          this.processQueue();
        }
      };
    } else {
      if (this.codecType !== newCodecType) {
        this.codecType = newCodecType;
        if (this._wasmLoaded && self.Module._flushDecoder && self.Module._closeDecoder) {
          try {
            self.Module._flushDecoder();
            self.Module._closeDecoder();
          } catch (e) { }
        }
        this.openDecoder();
      }
    }
  }

  openDecoder() {
    const that = this;
    // console.log(self.Module.addFunction());
    const videoCallback = self.Module.addFunction(function (
      addr_y, addr_u, addr_v,
      stride_y, stride_u, stride_v,
      width, height, pts
    ) {
      // console.log('解码回调 triggered', addr_y, addr_u, addr_v, stride_y, stride_u, stride_v, width, height, pts); // 添加日志输出
      try {
        const ySize = stride_y * height;
        const uSize = (stride_u * height) / 2;
        const vSize = (stride_v * height) / 2;

        const out_y = self.Module.HEAPU8.subarray(addr_y, addr_y + ySize);
        const out_u = self.Module.HEAPU8.subarray(addr_u, addr_u + uSize);
        const out_v = self.Module.HEAPU8.subarray(addr_v, addr_v + vSize);

        const obj = {
          stride_y, stride_u, stride_v,
          width, height,
          buf_y: new Uint8Array(out_y),
          buf_u: new Uint8Array(out_u),
          buf_v: new Uint8Array(out_v),
          pts
        };
        // console.log('解码成功', obj); // 添加日志输出
        that.onDecoded(obj);

        // 如果是关键帧，更新 lastFrame，并允许后续解码
        if (that.isKeyFrame(that.lastBuffer)) {
          that.lastFrame = obj;
          that.needKeyFrame = false;
        }

      } catch (err) {
        console.warn('[Decoder] callback error:', err);
      }
    });
    // console.log('[Decoder] openDecoder with codecType:',);
    const ret = self.Module._openDecoder(that.codecType, videoCallback, 2);
    if (ret !== 0) {
      console.error('[Decoder] openDecoder failed', ret);
    }
  }

  dataIn(data) {
    const buffer = data.data;
    this.frameQueue.push({
      buffer,
      pts: data.pts,
      width: data.width,
      height: data.height
    });

    this.lastBuffer = buffer;

    if (!this.isDecoding && this._wasmLoaded && self.Module && self.Module._malloc) {
      this.processQueue();
    }
  }

  async processQueue() {
    if (this.isDecoding) return;
    if (!this._wasmLoaded || !self.Module || typeof self.Module._malloc !== 'function' ||
        typeof self.Module._free !== 'function' || typeof self.Module._decodeData !== 'function') {
      return;
    }
    this.isDecoding = true;

    while (this.frameQueue.length) {
      const frame = this.frameQueue.shift();
      const typedArray = new Uint8Array(frame.buffer);
      const size = typedArray.length;
      let cacheBuffer = 0;

      try {
        cacheBuffer = self.Module._malloc(size);

        if (cacheBuffer === 0) continue;

        self.Module.HEAPU8.set(typedArray, cacheBuffer);
        const ret = self.Module._decodeData(cacheBuffer, size, frame.pts);

        if (ret < 0) {
          console.warn('[Decoder] decodeData failed, waiting keyframe');
          this.needKeyFrame = true;
          if (this.lastFrame) this.onDecoded(this.lastFrame);
          await new Promise(r => setTimeout(r, 0));
          continue;
        }
      } catch (err) {
        console.warn('[Decoder] processQueue error:', err);
        this.frameQueue.unshift(frame);
        break;
      } finally {
        if (cacheBuffer !== 0) {
          try { self.Module._free(cacheBuffer); } catch (e) {}
        }
      }

      await new Promise(r => setTimeout(r, 0));
    }

    this.isDecoding = false;
  }
  isKeyFrame(buffer) {
    const arr = new Uint8Array(buffer);
    let hasKeyFrame = false;

    for (let i = 0; i < arr.length - 4; i++) {
      // 查找 NAL 单元头
      if (arr[i] === 0 && arr[i + 1] === 0 && arr[i + 2] === 1) {
        const nalUnitType = arr[i + 3] & 0x1f;  // 获取 H.264 NAL 单元类型（取后5位）
        const nalUnitTypeH265 = (arr[i + 3] >> 1) & 0x3f;  // 获取 H.265 NAL 单元类型（取后6位）

        // 对于 H.264
        if (nalUnitType === 5) {
          hasKeyFrame = true; // H.264 中的 IDR 帧
        } else if (nalUnitType === 7) {
          this.sps = arr.slice(i, this.findNALUnitEnd(arr, i)); // SPS
        } else if (nalUnitType === 8) {
          this.pps = arr.slice(i, this.findNALUnitEnd(arr, i)); // PPS
        }

        // 对于 H.265
        if (nalUnitTypeH265 === 19 || nalUnitTypeH265 === 20 || (nalUnitTypeH265 >= 16 && nalUnitTypeH265 <= 21)) {
          hasKeyFrame = true; // H.265 中的 IDR 帧
        } else if (nalUnitTypeH265 === 32) {
          this.vps = arr.slice(i, this.findNALUnitEnd(arr, i)); // VPS
        } else if (nalUnitTypeH265 === 33) {
          this.sps = arr.slice(i, this.findNALUnitEnd(arr, i)); // SPS
        } else if (nalUnitTypeH265 === 34) {
          this.pps = arr.slice(i, this.findNALUnitEnd(arr, i)); // PPS
        }
      }
    }

    // 确保 H.264 或 H.265 的参数集都已收到
    return (hasKeyFrame && this.sps && this.pps) || (hasKeyFrame && this.sps && this.pps && this.vps);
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
      } catch (e) { }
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
    if (this._wasmLoaded && self.Module &&
        typeof self.Module._flushDecoder === 'function' &&
        typeof self.Module._closeDecoder === 'function' &&
        typeof self.Module._openDecoder === 'function') {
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
      locateFile(wasm) { return libPath + wasm; }
    };
    self.importScripts(libPath + 'libffmpeg_264_265.js');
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
    self.postMessage({ type: 'decoded', data });
  }
};
