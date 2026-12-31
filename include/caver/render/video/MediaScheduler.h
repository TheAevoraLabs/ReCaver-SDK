#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>
namespace Caver { namespace Media {
// Registered textures do not consume a codec session. Budget only live,
// recently drawn videos. The bounded working set is independent of how
// many media textures the resource library caches.
// A frame which is slow must not evict the very textures it drew. Binding
// in the previous render is stronger evidence than a wall-clock grace.
inline bool recentlyBound(double at, uint64_t boundFrame, double now,
                          uint64_t frame, double grace=0.45) {
 return at>0&&(boundFrame==frame-1||now-at<=grace);
}
struct DecoderDemand {
 std::size_t pixels=0;
 bool visible=false,running=false;
 double activeSince=0,lastServed=0,retryAt=0;
};
struct DecoderBudget {
 std::size_t sessions=24,pixels=8u*1024u*1024u;
 double quantum=2.0;
};
struct DecoderPlan {
 std::vector<std::size_t> stop;
 std::size_t start=std::numeric_limits<std::size_t>::max();
};
inline DecoderPlan planDecoders(const std::vector<DecoderDemand>& demand,double now,DecoderBudget budget={}) {
 DecoderPlan result;
 std::vector<std::size_t> kept,waiting;
 std::size_t pixels=0;
 for(std::size_t i=0;i<demand.size();++i){
  const auto& d=demand[i];
  if(d.running){
   if(!d.visible||!d.pixels||d.pixels>budget.pixels)result.stop.push_back(i);
   else{kept.push_back(i);pixels+=d.pixels;}
  }else if(d.visible&&d.pixels&&d.pixels<=budget.pixels&&now>=d.retryAt)waiting.push_back(i);
 }
 // Prefer the longest-served sessions as eviction candidates. A capacity
 // decrease (real codec failure) may require an immediate contraction.
 std::stable_sort(kept.begin(),kept.end(),[&](auto a,auto b){return demand[a].activeSince<demand[b].activeSince;});
 while(!kept.empty()&&(kept.size()>budget.sessions||pixels>budget.pixels)){
  auto i=kept.front();kept.erase(kept.begin());pixels-=demand[i].pixels;result.stop.push_back(i);
 }
 if(!budget.sessions||waiting.empty())return result;
 std::stable_sort(waiting.begin(),waiting.end(),[&](auto a,auto b){return demand[a].lastServed<demand[b].lastServed;});
 // At most one new codec per frame. Never reject a texture just because
 // its decoder cannot start at this moment; leave its poster/last frame.
 for(auto i:waiting){
  const auto need=demand[i].pixels;
  if(kept.size()<budget.sessions&&pixels<=budget.pixels-need){result.start=i;return result;}
  // Over-budget visible clips share the pool in multi-second leases.
  // Do not repeatedly tear down sessions freshly started this frame.
  std::vector<std::size_t> evict;
  std::size_t trialPixels=pixels,trialCount=kept.size();
  for(auto victim:kept){
   if(now-demand[victim].activeSince<budget.quantum)continue;
   if(demand[victim].lastServed<=demand[i].lastServed)continue;
   evict.push_back(victim);trialPixels-=demand[victim].pixels;--trialCount;
   if(trialCount<budget.sessions&&trialPixels<=budget.pixels-need){
    result.stop.insert(result.stop.end(),evict.begin(),evict.end());result.start=i;return result;
   }
  }
 }
 return result;
}
}} // namespace Caver::Media
