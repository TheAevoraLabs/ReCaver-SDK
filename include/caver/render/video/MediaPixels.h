#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <cstring>
namespace Caver { namespace Media {
constexpr int kMaxImage=4096, kMaxVideo=2048;
constexpr size_t kMaxPixels=4096u*4096u;
inline bool dimensions(int w,int h,int limit=kMaxImage) {
 return w>0 && h>0 && w<=limit && h<=limit && size_t(w)*size_t(h)<=kMaxPixels;
}
inline bool copyRgba(const uint8_t* input,size_t bytes,int w,int h,bool flip,bool pre,std::vector<uint8_t>& out){
 if(!input || !dimensions(w,h) || bytes<size_t(w)*h*4)return false;
 out.resize(size_t(w)*h*4);
 for(int y=0;y<h;++y){
  const uint8_t* s=input+size_t(y)*w*4;uint8_t* d=out.data()+size_t(flip?h-1-y:y)*w*4;
  std::memcpy(d,s,size_t(w)*4);
  if(pre)for(int x=0;x<w;++x){unsigned a=d[x*4+3];for(int k=0;k<3;++k)d[x*4+k]=uint8_t((d[x*4+k]*a+127)/255);}
 }return true;
}
enum class Chroma { I420, NV12, NV21 };
struct YuvLayout {
 int width=0,height=0,stride=0,slice=0,left=0,top=0;
 Chroma chroma=Chroma::I420;bool full=false,bt709=false;
};
inline uint8_t clip(int v){return uint8_t(std::max(0,std::min(255,v)));}
inline bool yuvToRgba(const uint8_t* src,size_t n,const YuvLayout& l,bool flip,std::vector<uint8_t>& out) {
 if(!src||!dimensions(l.width,l.height,kMaxVideo)||l.stride<1||l.slice<1||l.stride>4096||l.slice>4096||
    l.left<0||l.top<0||l.left>l.stride-l.width||l.top>l.slice-l.height)return false;
 const size_t ys=size_t(l.stride)*l.slice, ch=(size_t(l.slice)+1)/2, cs=(size_t(l.stride)+1)/2;
 const bool planar=l.chroma==Chroma::I420;
 const size_t uvStride=planar?cs:size_t(l.stride);
 const size_t need=ys+uvStride*ch*(planar?2:1);
 if(n<need || (!planar && (size_t(l.left+l.width-1)/2)*2+1>=uvStride))return false;
 out.resize(size_t(l.width)*l.height*4);
 for(int y=0;y<l.height;++y){int sy=y+l.top;uint8_t* d=out.data()+size_t(flip?l.height-1-y:y)*l.width*4;
  for(int x=0;x<l.width;++x){int sx=x+l.left;int Y=src[size_t(sy)*l.stride+sx];
   size_t uv=size_t(sy/2)*uvStride+size_t(sx/2)*(planar?1:2);
   int u,v;
   if(planar){u=src[ys+uv];v=src[ys+uv+uvStride*ch];}
   else {u=src[ys+uv+(l.chroma==Chroma::NV21)];v=src[ys+uv+(l.chroma==Chroma::NV12)];}
   u-=128;v-=128;int c=l.full?256*Y:298*std::max(0,Y-16);
   int r,g,b;
   if(l.full){r=c+(l.bt709?403:359)*v;g=c-(l.bt709?48:88)*u-(l.bt709?120:183)*v;b=c+(l.bt709?475:454)*u;}
   else {r=c+(l.bt709?459:409)*v;g=c-(l.bt709?55:100)*u-(l.bt709?136:208)*v;b=c+(l.bt709?541:516)*u;}
   d[x*4]=clip((r+128)>>8);d[x*4+1]=clip((g+128)>>8);d[x*4+2]=clip((b+128)>>8);d[x*4+3]=255;
  }
 }return true;
}
}} // namespace Caver::Media
