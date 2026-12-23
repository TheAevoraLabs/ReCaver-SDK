#ifndef CAVER_RUNTIMEGROUND_H
#define CAVER_RUNTIMEGROUND_H

#include <boost/intrusive_ptr.hpp>
#include <boost/shared_ptr.hpp>
#include <string>
#include <vector>
#include "caver/core/Vector2.h"
#include "caver/core/Vector3.h"
#include "caver/mod/SceneObservation.h"

namespace Caver {
class Scene;
class SceneObject;

#if !defined(CAVER_ORIGINAL)
namespace RuntimeGround {

// Geometry is immutable and shared by spawned instances. The top is y=0;
// x runs from 0 to length, z from -depth/2 to +depth/2. The decorative front
// descends by height. There are no end walls. UV periods are in world units.
struct FlatSpec {
    float length, height, depth;
    float surfacePeriod, frontPeriod;
    std::string surfaceTexture, frontTexture;
};

// Points are a single-valued walking profile: local x starts at zero and
// increases strictly. The local bottom is min(point.y) - height.
struct StripSpec {
    std::vector<Vector2> points;
    float height, depth;
    float surfacePeriod, frontPeriod;
    std::string surfaceTexture, frontTexture;
};

struct DepthPair { float backZ, frontZ; };

// Visual edge depths may vary at each XY point. They must cover the
// independent, constant-depth collision strip. No end caps are generated.
struct RoundedStripSpec {
    StripSpec strip;
    std::vector<DepthPair> edges;
    float lipHeight, lipInset, lipOverhang;
};

// Optional shared derivatives for a continuously generated strip. Values are
// dY/dX and signed world Z derivatives. The base Y is local to the template.
struct StripTangent { float y, backZ, frontZ; };
struct ContinuousStripSpec {
    RoundedStripSpec rounded;
    std::vector<StripTangent> tangents;
    float baseY;
};

class FlatTemplate;
using TemplateRef = boost::shared_ptr<const FlatTemplate>;
#if CAVER_MOD_ENABLED
bool DescribeForObservation(const TemplateRef&,CaverObservedGroundV1*);
#endif

// World thread only. Returns empty for invalid dimensions or missing textures.
// The normal engine texture library owns loading and backend selection.
TemplateRef MakeFlatTemplate(const FlatSpec& spec);
TemplateRef MakeStripTemplate(const StripSpec& spec);
TemplateRef MakeRoundedStripTemplate(const RoundedStripSpec& spec);
TemplateRef MakeContinuousStripTemplate(const ContinuousStripSpec& spec);
// Opt-in visual cross-sections at exposed floor ends. The walking contour
// and collision tread do not change; leave both false at ordinary joins.
TemplateRef MakeContinuousStripTemplateWithEndCaps(
    const ContinuousStripSpec& spec, bool left, bool right);

// Builds the continuous strip reflected across local Y=0. Supply a regular
// floor-style profile and a base below it, then spawn at the desired
// origin. The resulting collision surface faces down into the playable space.
TemplateRef MakeCeilingStripTemplate(const ContinuousStripSpec& spec);
// Same geometry and collision conventions as a ceiling strip, with a bare
// underside meeting the front/back faces at the supplied edge (no grass lip).
TemplateRef MakeBareCeilingStripTemplate(const ContinuousStripSpec& spec);

// Adds a normal, independently owned SceneObject. Release the returned handle
// when done. A detached object handle may remain alive but has no components.
boost::intrusive_ptr<SceneObject> Spawn(
    Scene& scene, const TemplateRef& ground, const Vector3& topLeft);

// Deferred removal through the normal Scene update/teardown path.
// Intended for active objects such as those returned by Spawn.
bool Retire(Scene& scene, SceneObject& object);

} // namespace RuntimeGround
#if CAVER_MOD_ENABLED
namespace Mod { void IndexObservedGround(Scene*,SceneObject*,const RuntimeGround::TemplateRef&); }
#endif
#endif
} // namespace Caver
#endif
