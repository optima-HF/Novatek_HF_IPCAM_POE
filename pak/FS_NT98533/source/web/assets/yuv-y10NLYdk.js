import{ax as ae}from"./vendor-tQJQxqpL.js";var H={exports:{}},M={exports:{}},K;function z(){return K||(K=1,function(){function v(r,a){throw new Error("abstract")}v.prototype.drawFrame=function(r){throw new Error("abstract")},v.prototype.clear=function(){throw new Error("abstract")},M.exports=v}()),M.exports}var k={exports:{}},O={exports:{}},q={exports:{}},J;function oe(){return J||(J=1,function(){/**
 * Convert a ratio into a bit-shift count; for instance a ratio of 2
 * becomes a bit-shift of 1, while a ratio of 1 is a bit-shift of 0.
 *
 * @author Brooke Vibber <bvibber@pobox.com>
 * @copyright 2016-2024
 * @license MIT-style
 *
 * @param {number} ratio - the integer ratio to convert.
 * @returns {number} - number of bits to shift to multiply/divide by the ratio.
 * @throws exception if given a non-power-of-two
 */function v(r){for(var a=0,i=r>>1;i!=0;)i=i>>1,a++;if(r!==1<<a)throw"chroma plane dimensions must be power of 2 ratio to luma plane dimensions; got "+r;return a}q.exports=v}()),q.exports}var Q;function ue(){return Q||(Q=1,function(){var v=oe();/**
 * Basic YCbCr->RGB conversion
 *
 * @author Brooke Vibber <bvibber@pobox.com>
 * @copyright 2014-2024
 * @license MIT-style
 *
 * @param {YUVFrame} buffer - input frame buffer
 * @param {Uint8ClampedArray} output - array to draw RGBA into
 * Assumes that the output array already has alpha channel set to opaque.
 */function r(a,i){var t=a.format.width|0,e=a.format.height|0,E=v(a.format.width/a.format.chromaWidth)|0,s=v(a.format.height/a.format.chromaHeight)|0,f=a.y.bytes,_=a.u.bytes,l=a.v.bytes,m=a.y.stride|0,R=a.u.stride|0,T=a.v.stride|0,x=t<<2,A=0,F=0,Y=0,X=0,S=0,b=0,P=0,d=0,U=0,D=0,c=0,g=0,L=0,C=0,y=0,n=0,o=0,u=0;if(E==1&&s==1)for(P=0,d=x,u=0,n=0;n<e;n+=2){for(F=n*m|0,Y=F+m|0,X=u*R|0,S=u*T|0,y=0;y<t;y+=2)U=_[X++]|0,D=l[S++]|0,g=(409*D|0)-57088|0,L=(100*U|0)+(208*D|0)-34816|0,C=(516*U|0)-70912|0,c=298*f[F++]|0,i[P]=c+g>>8,i[P+1]=c-L>>8,i[P+2]=c+C>>8,P+=4,c=298*f[F++]|0,i[P]=c+g>>8,i[P+1]=c-L>>8,i[P+2]=c+C>>8,P+=4,c=298*f[Y++]|0,i[d]=c+g>>8,i[d+1]=c-L>>8,i[d+2]=c+C>>8,d+=4,c=298*f[Y++]|0,i[d]=c+g>>8,i[d+1]=c-L>>8,i[d+2]=c+C>>8,d+=4;P+=x,d+=x,u++}else for(b=0,n=0;n<e;n++)for(o=0,u=n>>s,A=n*m|0,X=u*R|0,S=u*T|0,y=0;y<t;y++)o=y>>E,U=_[X+o]|0,D=l[S+o]|0,g=(409*D|0)-57088|0,L=(100*U|0)+(208*D|0)-34816|0,C=(516*U|0)-70912|0,c=298*f[A++]|0,i[b]=c+g>>8,i[b+1]=c-L>>8,i[b+2]=c+C>>8,b+=4}O.exports={convertYCbCr:r}}()),O.exports}var Z;function Te(){return Z||(Z=1,function(){var v=z(),r=ue();function a(i){var t=this,e=i.getContext("2d"),E=null,s=null,f=null;function _(m,R){E=e.createImageData(m,R);for(var T=E.data,x=m*R*4,A=0;A<x;A+=4)T[A+3]=255}function l(m,R){s=document.createElement("canvas"),s.width=m,s.height=R,f=s.getContext("2d")}return t.drawFrame=function(R){var T=R.format;(i.width!==T.displayWidth||i.height!==T.displayHeight)&&(i.width=T.displayWidth,i.height=T.displayHeight),(E===null||E.width!=T.width||E.height!=T.height)&&_(T.width,T.height),r.convertYCbCr(R,E.data);var x=T.cropWidth!=T.displayWidth||T.cropHeight!=T.displayHeight,A;x?(s||l(T.cropWidth,T.cropHeight),A=f):A=e,A.putImageData(E,-T.cropLeft,-T.cropTop,T.cropLeft,T.cropTop,T.cropWidth,T.cropHeight),x&&e.drawImage(s,0,0,T.displayWidth,T.displayHeight)},t.clear=function(){e.clearRect(0,0,i.width,i.height)},t}a.prototype=Object.create(v.prototype),k.exports=a}()),k.exports}var V={exports:{}},$,ee;function se(){return ee||(ee=1,$={vertex:`precision mediump float;

attribute vec2 aPosition;
attribute vec2 aLumaPosition;
attribute vec2 aChromaPosition;
varying vec2 vLumaPosition;
varying vec2 vChromaPosition;
void main() {
    gl_Position = vec4(aPosition, 0, 1);
    vLumaPosition = aLumaPosition;
    vChromaPosition = aChromaPosition;
}
`,fragment:`// inspired by https://github.com/mbebenita/Broadway/blob/master/Player/canvas.js

precision mediump float;

uniform sampler2D uTextureY;
uniform sampler2D uTextureCb;
uniform sampler2D uTextureCr;
varying vec2 vLumaPosition;
varying vec2 vChromaPosition;
void main() {
   // Y, Cb, and Cr planes are uploaded as ALPHA textures.
   float fY = texture2D(uTextureY, vLumaPosition).w;
   float fCb = texture2D(uTextureCb, vChromaPosition).w;
   float fCr = texture2D(uTextureCr, vChromaPosition).w;

   // Premultipy the Y...
   float fYmul = fY * 1.1643828125;

   // And convert that to RGB!
   gl_FragColor = vec4(
     fYmul + 1.59602734375 * fCr - 0.87078515625,
     fYmul - 0.39176171875 * fCb - 0.81296875 * fCr + 0.52959375,
     fYmul + 2.017234375   * fCb - 1.081390625,
     1
   );
}
`,vertexStripe:`precision mediump float;

attribute vec2 aPosition;
attribute vec2 aTexturePosition;
varying vec2 vTexturePosition;

void main() {
    gl_Position = vec4(aPosition, 0, 1);
    vTexturePosition = aTexturePosition;
}
`,fragmentStripe:`// extra 'stripe' texture fiddling to work around IE 11's poor performance on gl.LUMINANCE and gl.ALPHA textures

precision mediump float;

uniform sampler2D uStripe;
uniform sampler2D uTexture;
varying vec2 vTexturePosition;
void main() {
   // Y, Cb, and Cr planes are mapped into a pseudo-RGBA texture
   // so we can upload them without expanding the bytes on IE 11
   // which doesn't allow LUMINANCE or ALPHA textures
   // The stripe textures mark which channel to keep for each pixel.
   // Each texture extraction will contain the relevant value in one
   // channel only.

   float fLuminance = dot(
      texture2D(uStripe, vTexturePosition),
      texture2D(uTexture, vTexturePosition)
   );

   gl_FragColor = vec4(0, 0, 0, fLuminance);
}
`}),$}var re;function Ee(){return re||(re=1,function(){var v=z(),r=se();function a(i){var t=this,e=a.contextForCanvas(i);if(e===null)throw new Error("WebGL unavailable");function E(n,o){var u=e.createShader(n);if(e.shaderSource(u,o),e.compileShader(u),!e.getShaderParameter(u,e.COMPILE_STATUS)){var h=e.getShaderInfoLog(u);throw e.deleteShader(u),new Error("GL shader compilation for "+n+" failed: "+h)}return u}var s,f,_=new Float32Array([-1,-1,1,-1,-1,1,-1,1,1,-1,1,1]),l={},m={},R={},T,x,A,F,Y,X,S,b,P,d;function U(n,o){return(!l[n]||o)&&(l[n]=e.createTexture()),l[n]}function D(n,o,u,h,p){var w=!l[n]||o,G=U(n,o);if(e.activeTexture(e.TEXTURE0),a.stripe){var I=!l[n+"_temp"]||o,N=U(n+"_temp",o);e.bindTexture(e.TEXTURE_2D,N),I?(e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_S,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_T,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MIN_FILTER,e.NEAREST),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MAG_FILTER,e.NEAREST),e.texImage2D(e.TEXTURE_2D,0,e.RGBA,u/4,h,0,e.RGBA,e.UNSIGNED_BYTE,p)):e.texSubImage2D(e.TEXTURE_2D,0,0,0,u/4,h,e.RGBA,e.UNSIGNED_BYTE,p);var B=l[n+"_stripe"],W=!B||o;W&&(B=U(n+"_stripe",o)),e.bindTexture(e.TEXTURE_2D,B),W&&(e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_S,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_T,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MIN_FILTER,e.NEAREST),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MAG_FILTER,e.NEAREST),e.texImage2D(e.TEXTURE_2D,0,e.RGBA,u,1,0,e.RGBA,e.UNSIGNED_BYTE,L(u)))}else e.bindTexture(e.TEXTURE_2D,G),w?(e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_S,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_T,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MIN_FILTER,e.LINEAR),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MAG_FILTER,e.LINEAR),e.texImage2D(e.TEXTURE_2D,0,e.ALPHA,u,h,0,e.ALPHA,e.UNSIGNED_BYTE,p)):e.texSubImage2D(e.TEXTURE_2D,0,0,0,u,h,e.ALPHA,e.UNSIGNED_BYTE,p)}function c(n,o,u,h){var p=l[n];e.useProgram(f);var w=m[n];(!w||o)&&(e.activeTexture(e.TEXTURE0),e.bindTexture(e.TEXTURE_2D,p),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_S,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_T,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MIN_FILTER,e.LINEAR),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MAG_FILTER,e.LINEAR),e.texImage2D(e.TEXTURE_2D,0,e.RGBA,u,h,0,e.RGBA,e.UNSIGNED_BYTE,null),w=m[n]=e.createFramebuffer()),e.bindFramebuffer(e.FRAMEBUFFER,w),e.framebufferTexture2D(e.FRAMEBUFFER,e.COLOR_ATTACHMENT0,e.TEXTURE_2D,p,0);var G=l[n+"_temp"];e.activeTexture(e.TEXTURE1),e.bindTexture(e.TEXTURE_2D,G),e.uniform1i(X,1);var I=l[n+"_stripe"];e.activeTexture(e.TEXTURE2),e.bindTexture(e.TEXTURE_2D,I),e.uniform1i(Y,2),e.bindBuffer(e.ARRAY_BUFFER,T),e.enableVertexAttribArray(x),e.vertexAttribPointer(x,2,e.FLOAT,!1,0,0),e.bindBuffer(e.ARRAY_BUFFER,A),e.enableVertexAttribArray(F),e.vertexAttribPointer(F,2,e.FLOAT,!1,0,0),e.viewport(0,0,u,h),e.drawArrays(e.TRIANGLES,0,_.length/2),e.bindFramebuffer(e.FRAMEBUFFER,null)}function g(n,o,u){e.activeTexture(o),e.bindTexture(e.TEXTURE_2D,l[n]),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_S,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_T,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MIN_FILTER,e.LINEAR),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MAG_FILTER,e.LINEAR),e.uniform1i(e.getUniformLocation(s,n),u)}function L(n){if(R[n])return R[n];for(var o=n,u=new Uint32Array(o),h=0;h<o;h+=4)u[h]=255,u[h+1]=65280,u[h+2]=16711680,u[h+3]=4278190080;return R[n]=new Uint8Array(u.buffer)}function C(n,o){var u=E(e.VERTEX_SHADER,n),h=E(e.FRAGMENT_SHADER,o),p=e.createProgram();if(e.attachShader(p,u),e.attachShader(p,h),e.linkProgram(p),!e.getProgramParameter(p,e.LINK_STATUS)){var w=e.getProgramInfoLog(p);throw e.deleteProgram(p),new Error("GL program linking failed: "+w)}return p}function y(){if(a.stripe){f=C(r.vertexStripe,r.fragmentStripe),e.getAttribLocation(f,"aPosition"),A=e.createBuffer();var n=new Float32Array([0,0,1,0,0,1,0,1,1,0,1,1]);e.bindBuffer(e.ARRAY_BUFFER,A),e.bufferData(e.ARRAY_BUFFER,n,e.STATIC_DRAW),F=e.getAttribLocation(f,"aTexturePosition"),Y=e.getUniformLocation(f,"uStripe"),X=e.getUniformLocation(f,"uTexture")}s=C(r.vertex,r.fragment),T=e.createBuffer(),e.bindBuffer(e.ARRAY_BUFFER,T),e.bufferData(e.ARRAY_BUFFER,_,e.STATIC_DRAW),x=e.getAttribLocation(s,"aPosition"),S=e.createBuffer(),b=e.getAttribLocation(s,"aLumaPosition"),P=e.createBuffer(),d=e.getAttribLocation(s,"aChromaPosition")}return t.drawFrame=function(n){var o=n.format,u=!s||i.width!==o.displayWidth||i.height!==o.displayHeight;if(u&&(i.width=o.displayWidth,i.height=o.displayHeight,t.clear()),s||y(),u){var h=function(p,w,G){var I=o.cropLeft/G,N=(o.cropLeft+o.cropWidth)/G,B=(o.cropTop+o.cropHeight)/o.height,W=o.cropTop/o.height,ne=new Float32Array([I,B,N,B,I,W,I,W,N,B,N,W]);e.bindBuffer(e.ARRAY_BUFFER,p),e.bufferData(e.ARRAY_BUFFER,ne,e.STATIC_DRAW)};h(S,b,n.y.stride),h(P,d,n.u.stride*o.width/o.chromaWidth)}D("uTextureY",u,n.y.stride,o.height,n.y.bytes),D("uTextureCb",u,n.u.stride,o.chromaHeight,n.u.bytes),D("uTextureCr",u,n.v.stride,o.chromaHeight,n.v.bytes),a.stripe&&(c("uTextureY",u,n.y.stride,o.height),c("uTextureCb",u,n.u.stride,o.chromaHeight),c("uTextureCr",u,n.v.stride,o.chromaHeight)),e.useProgram(s),e.viewport(0,0,i.width,i.height),g("uTextureY",e.TEXTURE0,0),g("uTextureCb",e.TEXTURE1,1),g("uTextureCr",e.TEXTURE2,2),e.bindBuffer(e.ARRAY_BUFFER,T),e.enableVertexAttribArray(x),e.vertexAttribPointer(x,2,e.FLOAT,!1,0,0),e.bindBuffer(e.ARRAY_BUFFER,S),e.enableVertexAttribArray(b),e.vertexAttribPointer(b,2,e.FLOAT,!1,0,0),e.bindBuffer(e.ARRAY_BUFFER,P),e.enableVertexAttribArray(d),e.vertexAttribPointer(d,2,e.FLOAT,!1,0,0),e.drawArrays(e.TRIANGLES,0,_.length/2)},t.clear=function(){e.viewport(0,0,i.width,i.height),e.clearColor(0,0,0,0),e.clear(e.COLOR_BUFFER_BIT)},t.clear(),t}a.stripe=!1,a.contextForCanvas=function(i){var t={preferLowPowerToHighPerformance:!0,powerPreference:"low-power",failIfMajorPerformanceCaveat:!0,preserveDrawingBuffer:!0};return i.getContext("webgl",t)||i.getContext("experimental-webgl",t)},a.isAvailable=function(){var i=document.createElement("canvas"),t;i.width=1,i.height=1;try{t=a.contextForCanvas(i)}catch{return!1}if(t){var e=t.TEXTURE0,E=4,s=4,f=t.createTexture(),_=new Uint8Array(E*s),l=a.stripe?E/4:E,m=a.stripe?t.RGBA:t.ALPHA,R=a.stripe?t.NEAREST:t.LINEAR;t.activeTexture(e),t.bindTexture(t.TEXTURE_2D,f),t.texParameteri(t.TEXTURE_2D,t.TEXTURE_WRAP_S,t.CLAMP_TO_EDGE),t.texParameteri(t.TEXTURE_2D,t.TEXTURE_WRAP_T,t.CLAMP_TO_EDGE),t.texParameteri(t.TEXTURE_2D,t.TEXTURE_MIN_FILTER,R),t.texParameteri(t.TEXTURE_2D,t.TEXTURE_MAG_FILTER,R),t.texImage2D(t.TEXTURE_2D,0,m,l,s,0,m,t.UNSIGNED_BYTE,_);var T=t.getError();return!T}else return!1},a.prototype=Object.create(v.prototype),V.exports=a}()),V.exports}var te;function ce(){return te||(te=1,function(){var v=z(),r=Te(),a=Ee(),i={FrameSink:v,SoftwareFrameSink:r,WebGLFrameSink:a,attach:function(t,e){e=e||{};var E="webGL"in e?e.webGL:a.isAvailable();return E?new a(t,e):new r(t,e)}};H.exports=i}()),H.exports}var fe=ce();const ve=ae(fe);var j,ie;function he(){if(ie)return j;ie=1;var v={validateDimension:function(r){if(r<=0||r!==(r|0))throw"YUV plane dimensions must be a positive integer"},validateOffset:function(r){if(r<0||r!==(r|0))throw"YUV plane offsets must be a non-negative integer"},format:function(r){var a=r.width,i=r.height,t=r.chromaWidth||a,e=r.chromaHeight||i,E=r.cropLeft||0,s=r.cropTop||0,f=r.cropWidth||a-E,_=r.cropHeight||i-s,l=r.displayWidth||f,m=r.displayHeight||_;return this.validateDimension(a),this.validateDimension(i),this.validateDimension(t),this.validateDimension(e),this.validateOffset(E),this.validateOffset(s),this.validateDimension(f),this.validateDimension(_),this.validateDimension(l),this.validateDimension(m),{width:a,height:i,chromaWidth:t,chromaHeight:e,cropLeft:E,cropTop:s,cropWidth:f,cropHeight:_,displayWidth:l,displayHeight:m}},suitableStride:function(r){v.validateDimension(r);var a=4,i=r%a;return i==0?r:r+(a-i)},allocPlane:function(r,a,i,t,e){var E,s;if(this.validateDimension(r),this.validateDimension(a),e=e||0,t=t||this.suitableStride(r),this.validateDimension(t),t<r)throw"Invalid input stride for YUV plane; must be larger than width";if(E=t*a,i){if(i.length-e<E)throw"Invalid input buffer for YUV plane; must be large enough for stride times height";s=i.slice(e,e+E)}else s=new Uint8Array(E),t=t||this.suitableStride(r);return{bytes:s,stride:t}},lumaPlane:function(r,a,i,t){return this.allocPlane(r.width,r.height,a,i,t)},chromaPlane:function(r,a,i,t){return this.allocPlane(r.chromaWidth,r.chromaHeight,a,i,t)},frame:function(r,a,i,t){return a=a||this.lumaPlane(r),i=i||this.chromaPlane(r),t=t||this.chromaPlane(r),{format:r,y:a,u:i,v:t}},copyPlane:function(r){return{bytes:r.bytes.slice(),stride:r.stride}},copyFrame:function(r){return{format:r.format,y:this.copyPlane(r.y),u:this.copyPlane(r.u),v:this.copyPlane(r.v)}},transferables:function(r){return[r.y.bytes.buffer,r.u.bytes.buffer,r.v.bytes.buffer]}};return j=v,j}var le=he();const Re=ae(le);export{ve as a,Re as y};
