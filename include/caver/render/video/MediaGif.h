#pragma once
#include "MediaPixels.h"
#include <cmath>
#include <atomic>
#include <utility>
namespace Caver { namespace Media {
struct GifFrames {
 int width=0,height=0;
 std::vector<uint8_t> pixels;
 std::vector<double> ends;
 double elapsed=0;
 size_t index=0;
 size_t reserved=0;
 GifFrames()=default;
 ~GifFrames();
 GifFrames(const GifFrames&)=delete;
 GifFrames& operator=(const GifFrames&)=delete;
 const uint8_t* frame() const {return pixels.data()+index*size_t(width)*height*4;}
 size_t frameBytes() const {return size_t(width)*height*4;}
 bool advance(double dt) {
  if(ends.size()<2||!std::isfinite(dt)||dt<=0)return false;
  elapsed=std::fmod(elapsed+std::min(dt,1.0),ends.back());
  size_t next=size_t(std::upper_bound(ends.begin(),ends.end(),elapsed)-ends.begin());
  if(next>=ends.size())next=0;
  bool changed=next!=index;index=next;return changed;
 }
};
bool decodeGif(const uint8_t*,size_t,bool,GifFrames&);
}} // namespace Caver::Media
