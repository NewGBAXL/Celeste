#pragma once

#include <system/string.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Player;
class TalkComponent;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class Scene;
class Sprite;
class Tween;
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

// Token: 0x020002D7 RID: 727
class Lookout : public Monocle::Entity
{
    typedef Lookout ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Hud : public Monocle::Entity
    {
        typedef Hud ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        bool TrackMode;
        float TrackPercent;
        bool OnlyY;
        float Easer;
        
        Hud();
        
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~Hud();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        float timerUp;
        float timerDown;
        float timerLeft;
        float timerRight;
        float multUp;
        float multDown;
        float multLeft;
        float multRight;
        float left;
        float right;
        float up;
        float down;
        Microsoft::Xna::Framework::Vector2 aim;
        System::SharedPtr<Monocle::MTexture> halfDot;
        
    };
    
    
public:

    void _anonymous_method_0(System::SharedPtr<Lookout> self, System::String s);
    
    Lookout(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void StopInteracting();
    void Update() override;
    
protected:

    virtual ~Lookout();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<TalkComponent> talk;
    System::SharedPtr<Lookout::Hud> hud;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Tween> lightTween;
    bool interacting;
    bool onlyY;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> nodes;
    int32_t node;
    float nodePercent;
    bool summit;
    System::String animPrefix;
    
    void Interact(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> LookRoutine(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


