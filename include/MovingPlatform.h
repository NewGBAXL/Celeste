#pragma once

#include <system/array.h>

#include "Monocle/Tween.h"
#include "JumpThru.h"

namespace Celeste
{
class EntityData;
class SoundSource;
class StaticMover;
} // namespace Celeste
namespace Monocle
{
class MTexture;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000324 RID: 804
class MovingPlatform : public JumpThru
{
    typedef MovingPlatform ThisType;
    typedef JumpThru BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void _anonymous_method_0(System::SharedPtr<MovingPlatform> self, System::SharedPtr<Monocle::Tween> t);
    void _anonymous_method_1(System::SharedPtr<MovingPlatform> self, System::SharedPtr<Monocle::Tween> t);
    
    MovingPlatform(Microsoft::Xna::Framework::Vector2 position, int32_t width, Microsoft::Xna::Framework::Vector2 node);
    MovingPlatform(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    void OnStaticMoverTrigger(System::SharedPtr<StaticMover> sm) override;
    void Update() override;
    
protected:

    virtual ~MovingPlatform();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 start;
    Microsoft::Xna::Framework::Vector2 end;
    float addY;
    float sinkTimer;
    System::ArrayPtr<System::SharedPtr<Monocle::MTexture>> textures;
    System::String lastSfx;
    System::SharedPtr<SoundSource> sfx;
    
};

} // namespace Celeste


