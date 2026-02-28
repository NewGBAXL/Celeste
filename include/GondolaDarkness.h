#pragma once

#include <system/object.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class Gondola;
class WindSnowFG;
} // namespace Celeste
namespace Monocle
{
class Entity;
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

// Token: 0x0200022A RID: 554
class GondolaDarkness : public Monocle::Entity
{
    typedef GondolaDarkness ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Blackness : public Monocle::Entity
    {
        typedef Blackness ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Fade;
        
        Blackness();
        
        void Render() override;
        
    protected:
    
        virtual ~Blackness();
        
    };
    
    
public:

    GondolaDarkness();
    
    System::SharedPtr<System::Collections::IEnumerator> Appear(System::SharedPtr<WindSnowFG> windSnowFG = nullptr);
    System::SharedPtr<System::Collections::IEnumerator> Expand();
    System::SharedPtr<System::Collections::IEnumerator> Reach(System::SharedPtr<Gondola> gondola);
    void Update() override;
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~GondolaDarkness();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Sprite> hands;
    System::SharedPtr<GondolaDarkness::Blackness> blackness;
    float anxiety;
    float anxietyStutter;
    System::SharedPtr<WindSnowFG> windSnowFG;
    
};

} // namespace Celeste


