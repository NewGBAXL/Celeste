#pragma once

#include <system/string.h>
#include <system/nullable.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Image;
class Scene;
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002B0 RID: 688
class Checkpoint : public Monocle::Entity
{
    typedef Checkpoint ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 SpawnOffset;
    
    Checkpoint(Microsoft::Xna::Framework::Vector2 position, System::String bg = u"", System::Nullable<Microsoft::Xna::Framework::Vector2> spawnTarget = nullptr);
    Checkpoint(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~Checkpoint();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float LightAlpha;
    static const float BloomAlpha;
    static const float TargetFade;
    System::SharedPtr<Monocle::Image> image;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Sprite> flash;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<BloomPoint> bloom;
    bool triggered;
    float sine;
    float fade;
    System::String bg;
    
    void TurnOn(bool animate);
    System::SharedPtr<System::Collections::IEnumerator> EaseLightsOn();
    
};

} // namespace Celeste


