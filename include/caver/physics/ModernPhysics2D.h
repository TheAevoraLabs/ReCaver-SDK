#pragma once
// Project Overdrive: opt-in, experimental geometry layer. No legacy layout
// changes. Consumers must supply actual previous/current positions, select
// solid terrain, and resolve the earliest hit before emitting gameplay events.
#if !defined(CAVER_ORIGINAL)
#include "../core/Vector2.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numeric>
#include <vector>

namespace Caver { namespace ModernPhysics2D {
struct Edge { Vector2 a, b; };
struct SweepHit {
    double fraction = 1.0;
    Vector2 normal{0, 0}; // from edge toward circle
    std::size_t edge = std::numeric_limits<std::size_t>::max();
    double initialPenetration = 0.0;
};
namespace Detail {
struct V { double x,y; };
inline V v(const Vector2& p) { return {p.x,p.y}; }
inline V add(V a,V b) { return {a.x+b.x,a.y+b.y}; }
inline V sub(V a,V b) { return {a.x-b.x,a.y-b.y}; }
inline V mul(V a,double s) { return {a.x*s,a.y*s}; }
inline double dot(V a,V b) { return a.x*b.x+a.y*b.y; }
inline bool finite(V a) { return std::isfinite(a.x)&&std::isfinite(a.y); }
inline V unit(V a,V fallback) { double l=std::sqrt(dot(a,a)); return l>0?mul(a,1/l):fallback; }
struct Bounds { double x0,y0,x1,y1; };
inline Bounds bounds(V a,V b) { return {std::min(a.x,b.x),std::min(a.y,b.y),std::max(a.x,b.x),std::max(a.y,b.y)}; }
inline Bounds merge(Bounds a,Bounds b){return {std::min(a.x0,b.x0),std::min(a.y0,b.y0),std::max(a.x1,b.x1),std::max(a.y1,b.y1)};}
inline bool overlaps(Bounds a,Bounds b){return a.x0<=b.x1&&a.x1>=b.x0&&a.y0<=b.y1&&a.y1>=b.y0;}
inline Bounds swept(V a,V b,double r){auto x=bounds(a,b);return {x.x0-r,x.y0-r,x.x1+r,x.y1+r};}
} // Detail

// Exact translational sweep against a TWO-SIDED finite segment (capsule
// Minkowski sum). No one-way platform policy or rotational sweep is implied.
// Initial overlap returns t=0 with penetration. Tangency counts as contact.
// On miss, out is unchanged. All calculations use double intermediates.
inline bool SweepCircleEdge(const Vector2& start,const Vector2& end,float radius,
                            const Edge& edge,SweepHit& out) {
    using namespace Detail;
    V p=v(start), q=v(end), a=v(edge.a), b=v(edge.b);
    if(!finite(p)||!finite(q)||!finite(a)||!finite(b)||!std::isfinite(radius)||radius<=0) return false;
    const double r=radius, r2=r*r;
    V d=sub(q,p), e=sub(b,a), pa=sub(p,a);
    double ee=dot(e,e), dd=dot(d,d);
    V nearest=ee>0?add(a,mul(e,std::max(0.0,std::min(1.0,dot(pa,e)/ee)))):a;
    V sep=sub(p,nearest); double dist2=dot(sep,sep);
    if(dist2<=r2){
        V fallback=ee>0?unit(V{-e.y,e.x},V{1,0}):unit(mul(d,-1),V{1,0});
        if(dot(fallback,d)>0)fallback=mul(fallback,-1);
        V n=unit(sep,fallback);
        out.edge=std::numeric_limits<std::size_t>::max();out.fraction=0;out.normal=Vector2(float(n.x),float(n.y));out.initialPenetration=std::max(0.0,r-std::sqrt(dist2));return true;
    }
    if(dd==0)return false;
    bool found=false; double best=1.0; V normal{0,0};
    auto accept=[&](double t,V n){if(t>=0&&t<=1&&(!found||t<best)){found=true;best=t;normal=n;}};
    if(ee>0){
        const double len=std::sqrt(ee); V u=mul(e,1/len),n{-u.y,u.x};
        double h=dot(pa,n), dh=dot(d,n);
        for(double sign : {-1.0,1.0}){
            if(dh*sign>=0)continue; // entering the strip, not leaving
            double t=(sign*r-h)/dh;
            if(t<0||t>1)continue;
            double along=dot(add(pa,mul(d,t)),u);
            if(along>=0&&along<=len)accept(t,mul(n,sign));
        }
    }
    auto endpoint=[&](V c){
        V f=sub(p,c); double halfB=dot(f,d), k=dot(f,f)-r2;
        if(halfB>=0)return;
        // Cross-product form avoids cancellation in b*b - a*c.
        double cross=f.x*d.y-f.y*d.x;
        double disc=dd*r2-cross*cross;
        if(disc<0)return;
        double denom=-halfB+std::sqrt(disc);
        if(denom<=0)return;
        double t=k/denom; // stable smaller root
        if(t>=0&&t<=1)accept(t,unit(add(f,mul(d,t)),unit(mul(d,-1),V{1,0})));
    };
    endpoint(a);if(ee>0)endpoint(b);
    if(!found)return false;
    out.edge=std::numeric_limits<std::size_t>::max();out.fraction=best;out.normal=Vector2(float(normal.x),float(normal.y));out.initialPenetration=0;return true;
}

// Immutable, owning terrain snapshot. Build once per static geometry revision;
// reuse for all queries. Caller owns synchronization and rebuild policy.
// Stable original-edge tie-breaking, no heap allocation in query traversal.
class StaticEdgeIndex {
    struct Node { Detail::Bounds box; std::size_t begin,end,left,right; };
    static constexpr std::size_t none=std::numeric_limits<std::size_t>::max();
    std::vector<Edge> edges_;
    std::vector<std::size_t> order_;
    std::vector<Node> nodes_;
    Detail::Bounds edgeBounds(std::size_t i) const {return Detail::bounds(Detail::v(edges_[i].a),Detail::v(edges_[i].b));}
    std::size_t build(std::size_t begin,std::size_t end){
        auto box=edgeBounds(order_[begin]);for(auto i=begin+1;i<end;++i)box=Detail::merge(box,edgeBounds(order_[i]));
        std::size_t idx=nodes_.size();nodes_.push_back({box,begin,end,none,none});
        if(end-begin>8){
            bool x=box.x1-box.x0>=box.y1-box.y0;auto mid=begin+(end-begin)/2;
            std::nth_element(order_.begin()+begin,order_.begin()+mid,order_.begin()+end,[&](auto a,auto b){auto p=edgeBounds(a),q=edgeBounds(b);double ca=x?p.x0+p.x1:p.y0+p.y1,cb=x?q.x0+q.x1:q.y0+q.y1;return ca==cb?a<b:ca<cb;});
            auto l=build(begin,mid),r=build(mid,end);nodes_[idx].left=l;nodes_[idx].right=r;
        }return idx;
    }
    void query(std::size_t i, const Detail::Bounds& area, const Vector2& start,
               const Vector2& end,float radius,SweepHit& best,bool& found)const{
        using namespace Detail;const auto& node=nodes_[i];
        if(!overlaps(area,node.box))return;
        if(node.left!=none){query(node.left,area,start,end,radius,best,found);query(node.right,area,start,end,radius,best,found);return;}
        for(auto k=node.begin;k<node.end;++k){auto j=order_[k];SweepHit h;
            if(SweepCircleEdge(start,end,radius,edges_[j],h)&&(!found||h.fraction<best.fraction||(h.fraction==best.fraction&&j<best.edge))){h.edge=j;best=h;found=true;}}
    }
public:
    // Reject nonfinite edges transactionally; old index remains valid.
    bool Build(const std::vector<Edge>& edges){
        for(const auto&e:edges)if(!Detail::finite(Detail::v(e.a))||!Detail::finite(Detail::v(e.b)))return false;
        StaticEdgeIndex next;next.edges_=edges;next.order_.resize(edges.size());std::iota(next.order_.begin(),next.order_.end(),std::size_t(0));
        if(!edges.empty())next.build(0,edges.size());
        edges_.swap(next.edges_);order_.swap(next.order_);nodes_.swap(next.nodes_);return true;
    }
    bool Sweep(const Vector2& start,const Vector2& end,float radius,SweepHit& out)const{
        if(nodes_.empty()||!Detail::finite(Detail::v(start))||!Detail::finite(Detail::v(end))||!std::isfinite(radius)||radius<=0)return false;
        auto area=Detail::swept(Detail::v(start),Detail::v(end),radius);
        SweepHit best;bool found=false;query(0,area,start,end,radius,best,found);if(found)out=best;return found;
    }
};
}} // namespace Caver::ModernPhysics2D
#endif // !CAVER_ORIGINAL
