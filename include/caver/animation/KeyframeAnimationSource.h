#ifndef CAVER_KEYFRAME_ANIMATION_SOURCE_H
#define CAVER_KEYFRAME_ANIMATION_SOURCE_H

#include "KeyframeAnimation.h"

#include <boost/shared_ptr.hpp>
#include <memory>

namespace Caver {

// Imported clips can evaluate their authored curves at the current time.
// The shared control block owns the source without changing the POD clip ABI.
class KeyframeAnimationSource {
public:
    virtual ~KeyframeAnimationSource() = default;
    virtual void Evaluate(float time, FloatDataBuffer& pose) const = 0;

    struct Owner {
        std::shared_ptr<const KeyframeAnimationSource> source;
        void operator()(KeyframeAnimation* clip) const { delete clip; }
    };

    static const KeyframeAnimationSource* Get(
            const boost::shared_ptr<const KeyframeAnimation>& clip) {
        const auto* owner = boost::get_deleter<Owner>(clip);
        return owner ? owner->source.get() : nullptr;
    }
};

} // namespace Caver

#endif
