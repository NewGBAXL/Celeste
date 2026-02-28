#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class Scene;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001B8 RID: 440
class TempleEye : public Monocle::Entity
{
    typedef TempleEye ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    TempleEye(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void _anonymous_method_0(System::SharedPtr<TempleEye> self, System::String f);
    void Burst();
    void Render() override;
    
protected:

    virtual ~TempleEye();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::MTexture> eyeTexture;
    System::SharedPtr<Monocle::MTexture> pupilTexture;
    System::SharedPtr<Monocle::Sprite> eyelid;
    Microsoft::Xna::Framework::Vector2 pupilPosition;
    Microsoft::Xna::Framework::Vector2 pupilTarget;
    float blinkTimer;
    bool bursting;
    bool isBG;
    
    void SetBlinkTimer();
    
};

} // namespace Celeste


