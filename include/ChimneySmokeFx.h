#pragma once

#include <system/object.h>
#include <cstdint>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class ParticleSystem;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200036C RID: 876
class ChimneySmokeFx : public System::Object
{
    typedef ChimneySmokeFx ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static void Burst(Microsoft::Xna::Framework::Vector2 position, float direction, int32_t count, System::SharedPtr<Monocle::ParticleSystem> system = nullptr);
    
};

} // namespace Celeste


