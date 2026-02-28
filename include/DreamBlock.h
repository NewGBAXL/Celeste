#pragma once

#include <system/nullable.h>
#include <system/array.h>
#include <cstdint>

#include "Solid.h"

namespace Celeste
{
class EntityData;
class LightOcclude;
class Player;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class Scene;
class Shaker;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200033E RID: 830
class DreamBlock : public Solid
{
    typedef DreamBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class DreamParticle : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef DreamParticle ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        int32_t Layer;
        Microsoft::Xna::Framework::Color Color;
        float TimeOffset;
        
        DreamParticle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    DreamBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, System::Nullable<Microsoft::Xna::Framework::Vector2> node, bool fastMoving, bool oneUse, bool below);
    DreamBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Setup();
    void OnPlayerExit(System::SharedPtr<Player> player);
    void Update() override;
    bool BlockedCheck();
    void Render() override;
    void _anonymous_method_0(System::SharedPtr<DreamBlock> self, Microsoft::Xna::Framework::Vector2 t);
    System::SharedPtr<System::Collections::IEnumerator> Activate();
    void ActivateNoRoutine();
    void FootstepRipple(Microsoft::Xna::Framework::Vector2 position);
    
protected:

    virtual ~DreamBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static Microsoft::Xna::Framework::Color activeBackColor;
    static Microsoft::Xna::Framework::Color disabledBackColor;
    static Microsoft::Xna::Framework::Color activeLineColor;
    static Microsoft::Xna::Framework::Color disabledLineColor;
    bool playerHasDreamDash;
    System::Nullable<Microsoft::Xna::Framework::Vector2> node;
    System::SharedPtr<LightOcclude> occlude;
    System::ArrayPtr<System::SharedPtr<Monocle::MTexture>> particleTextures;
    System::ArrayPtr<DreamBlock::DreamParticle> particles;
    float whiteFill;
    float whiteHeight;
    Microsoft::Xna::Framework::Vector2 shake;
    float animTimer;
    System::SharedPtr<Monocle::Shaker> shaker;
    bool fastMoving;
    bool oneUse;
    float wobbleFrom;
    float wobbleTo;
    float wobbleEase;
    
    void OneUseDestroy();
    bool TryActorWiggleUp(System::SharedPtr<Monocle::Entity> actor);
    Microsoft::Xna::Framework::Vector2 PutInside(Microsoft::Xna::Framework::Vector2 pos);
    void WobbleLine(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, float offset);
    float LineAmplitude(float seed, float index);
    float Lerp(float a, float b, float percent);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


