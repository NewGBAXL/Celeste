#include "MirrorReflection.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(269663731u, ::Celeste::MirrorReflection, ThisTypeBaseTypesInfo);

MirrorReflection::MirrorReflection() : Component(false, true), IgnoreEntityVisible(false), IsRendering(false)
{
}

} // namespace Celeste
