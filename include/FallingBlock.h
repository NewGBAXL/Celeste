#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Solid.h"

namespace Celeste
{
class EntityData;
class StaticMover;
} // namespace Celeste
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
class TileGrid;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000340 RID: 832
class FallingBlock : public Solid
{
    typedef FallingBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_HasStartedFalling();
    
    static System::SharedPtr<Monocle::ParticleType> P_FallDustA;
    static System::SharedPtr<Monocle::ParticleType> P_FallDustB;
    static System::SharedPtr<Monocle::ParticleType> P_LandDust;
    bool Triggered;
    float FallDelay;
    
    FallingBlock(Microsoft::Xna::Framework::Vector2 position, char16_t tile, int32_t width, int32_t height, bool finalBoss, bool behind, bool climbFall);
    FallingBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    static System::SharedPtr<FallingBlock> CreateFinalBossBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    void OnShake(Microsoft::Xna::Framework::Vector2 amount) override;
    void OnStaticMoverTrigger(System::SharedPtr<StaticMover> sm) override;
    
protected:

    virtual ~FallingBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_HasStartedFalling;
    
    void set_HasStartedFalling(bool value);
    
    char16_t TileType;
    System::SharedPtr<Monocle::TileGrid> tiles;
    System::SharedPtr<Monocle::TileGrid> highlight;
    bool finalBoss;
    bool climbFall;
    
    bool PlayerFallCheck();
    bool PlayerWaitCheck();
    System::SharedPtr<System::Collections::IEnumerator> Sequence();
    System::SharedPtr<System::Collections::IEnumerator> HighlightFade(float to);
    void LandParticles();
    void ShakeSfx();
    void ImpactSfx();
    
};

} // namespace Celeste


