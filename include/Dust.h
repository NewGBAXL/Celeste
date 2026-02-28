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
class ParticleType;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200036D RID: 877
class Dust
{
    typedef Dust ThisType;
    
public:

    static void Burst(Microsoft::Xna::Framework::Vector2 position, float direction, int32_t count = 1, System::SharedPtr<Monocle::ParticleType> particleType = nullptr);
    static void BurstFG(Microsoft::Xna::Framework::Vector2 position, float direction, int32_t count = 1, float range = 4.f, System::SharedPtr<Monocle::ParticleType> particleType = nullptr);
    
public:
    Dust() = delete;
};

} // namespace Celeste


