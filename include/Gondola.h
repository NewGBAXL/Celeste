#pragma once

#include <system/shared_ptr.h>

#include "Solid.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace Monocle
{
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

// Token: 0x02000275 RID: 629
class Gondola : public Solid
{
    typedef Gondola ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Rope : public Monocle::Entity
    {
        typedef Rope ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Celeste::Gondola> Gondola;
        
        Rope();
        
        void Render() override;
        
    protected:
    
        virtual ~Rope();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    Microsoft::Xna::Framework::Vector2 get_Start();
    Microsoft::Xna::Framework::Vector2 get_Destination();
    Microsoft::Xna::Framework::Vector2 get_Halfway();
    
    float Rotation;
    float RotationSpeed;
    System::SharedPtr<Monocle::Entity> LeftCliffside;
    System::SharedPtr<Monocle::Entity> RightCliffside;
    System::SharedPtr<Monocle::Sprite> Lever;
    
    Gondola(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    Microsoft::Xna::Framework::Vector2 GetRotatedFloorPositionAt(float x, float y = 52.f);
    void BreakLever();
    void PullSides();
    void CancelPullSides();
    
protected:

    virtual ~Gondola();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 pr_Start;
    
    void set_Start(Microsoft::Xna::Framework::Vector2 value);
    
    Microsoft::Xna::Framework::Vector2 pr_Destination;
    
    void set_Destination(Microsoft::Xna::Framework::Vector2 value);
    
    Microsoft::Xna::Framework::Vector2 pr_Halfway;
    
    void set_Halfway(Microsoft::Xna::Framework::Vector2 value);
    
    System::SharedPtr<Monocle::Entity> back;
    System::SharedPtr<Monocle::Image> backImg;
    System::SharedPtr<Monocle::Sprite> front;
    System::SharedPtr<Monocle::Image> top;
    bool brokenLever;
    bool inCliffside;
    
    void UpdatePositions();
    System::SharedPtr<System::Collections::IEnumerator> BreakLeverRoutine();
    
};

} // namespace Celeste


