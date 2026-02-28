#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Holdable;
class Level;
class Player;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Image;
class Sprite;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000204 RID: 516
class TempleBigEyeball : public Monocle::Entity
{
    typedef TempleBigEyeball ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Fader : public Monocle::Entity
    {
        typedef Fader ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Fade;
        
        Fader();
        
        void Render() override;
        
    protected:
    
        virtual ~Fader();
        
    };
    
    
public:

    TempleBigEyeball(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    static void _anonymous_method_0();
    void Update() override;
    void Render() override;
    
protected:

    virtual ~TempleBigEyeball();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Image> pupil;
    bool triggered;
    Microsoft::Xna::Framework::Vector2 pupilTarget;
    float pupilDelay;
    System::SharedPtr<Monocle::Wiggler> bounceWiggler;
    System::SharedPtr<Monocle::Wiggler> pupilWiggler;
    float shockwaveTimer;
    bool shockwaveFlag;
    float pupilSpeed;
    bool bursting;
    
    void OnPlayer(System::SharedPtr<Player> player);
    void OnHoldable(System::SharedPtr<Holdable> h);
    System::SharedPtr<System::Collections::IEnumerator> Burst();
    void OnSkip(System::SharedPtr<Level> level);
    
};

} // namespace Celeste


