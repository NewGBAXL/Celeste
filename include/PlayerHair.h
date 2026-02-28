#pragma once

#include "Monocle/Component.h"

namespace Celeste
{
enum class Facings;
class PlayerSprite;
} // namespace Celeste
namespace Monocle
{
class Component;
class MTexture;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000362 RID: 866
class PlayerHair : public Monocle::Component
{
    typedef PlayerHair ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Hair;
    Microsoft::Xna::Framework::Color Color;
    Microsoft::Xna::Framework::Color Border;
    float Alpha;
    Facings Facing;
    bool DrawPlayerSpriteOutline;
    bool SimulateMotion;
    Microsoft::Xna::Framework::Vector2 StepPerSegment;
    float StepInFacingPerSegment;
    float StepApproach;
    float StepYSinePerSegment;
    System::SharedPtr<PlayerSprite> Sprite;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> Nodes;
    
    PlayerHair(System::SharedPtr<PlayerSprite> sprite);
    
    void Start();
    void AfterUpdate();
    void Update() override;
    void MoveHairBy(Microsoft::Xna::Framework::Vector2 amount);
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> bangs;
    float wave;
    
    Microsoft::Xna::Framework::Vector2 GetHairScale(int32_t index);
    
};

} // namespace Celeste


