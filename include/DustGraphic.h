#pragma once

#include <system/object.h>
#include <system/action.h>
#include <cstdint>

#include "Monocle/Entity.h"
#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Coroutine;
class Entity;
class MTexture;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002B9 RID: 697
class DustGraphic : public Monocle::Component
{
    typedef DustGraphic ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Node : public System::Object
    {
        typedef Node ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Monocle::MTexture> Base;
        System::SharedPtr<Monocle::MTexture> Overlay;
        float Rotation;
        Microsoft::Xna::Framework::Vector2 Angle;
        bool Enabled;
        
        Node();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
private:

    class Eyeballs : public Monocle::Entity
    {
        typedef Eyeballs ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<DustGraphic> Dust;
        Microsoft::Xna::Framework::Color Color;
        
        Eyeballs(System::SharedPtr<DustGraphic> dust);
        
        void Added(System::SharedPtr<Monocle::Scene> scene) override;
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~Eyeballs();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    bool get_Estableshed();
    Microsoft::Xna::Framework::Vector2 get_RenderPosition();
    
    Microsoft::Xna::Framework::Vector2 Position;
    float Scale;
    System::Action<> OnEstablish;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>> LeftNodes;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>> RightNodes;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>> TopNodes;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>> BottomNodes;
    Microsoft::Xna::Framework::Vector2 EyeTargetDirection;
    Microsoft::Xna::Framework::Vector2 EyeDirection;
    int32_t EyeFlip;
    
    DustGraphic(bool ignoreSolids, bool autoControlEyes = false, bool autoExpandDust = false);
    
    void _anonymous_method_0(System::SharedPtr<DustGraphic> self, float f);
    void Added(System::SharedPtr<Monocle::Entity> entity) override;
    void Update() override;
    void OnHitPlayer();
    void AddDustNodesIfInCamera();
    void Render() override;
    
protected:

    virtual ~DustGraphic();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Estableshed;
    
    void set_Estableshed(bool value);
    bool get_InView();
    
    System::SharedPtr<Monocle::MTexture> center;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>> nodes;
    bool eyesExist;
    int32_t eyeTextureIndex;
    System::SharedPtr<Monocle::MTexture> eyeTexture;
    Microsoft::Xna::Framework::Vector2 eyeLookRange;
    bool eyesMoveByRotation;
    bool autoControlEyes;
    bool eyesFollowPlayer;
    System::SharedPtr<Monocle::Coroutine> blink;
    bool leftEyeVisible;
    bool rightEyeVisible;
    System::SharedPtr<DustGraphic::Eyeballs> eyes;
    float timer;
    float offset;
    bool ignoreSolids;
    bool autoExpandDust;
    float shakeTimer;
    Microsoft::Xna::Framework::Vector2 shakeValue;
    int32_t randomSeed;
    
    void AddNode(Microsoft::Xna::Framework::Vector2 angle, bool enabled);
    System::SharedPtr<System::Collections::IEnumerator> BlinkRoutine();
    
};

} // namespace Celeste


