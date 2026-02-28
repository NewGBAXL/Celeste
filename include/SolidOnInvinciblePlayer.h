#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"
#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200015D RID: 349
class SolidOnInvinciblePlayer : public Monocle::Component
{
    typedef SolidOnInvinciblePlayer ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Outline : public Monocle::Entity
    {
        typedef Outline ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<SolidOnInvinciblePlayer> Parent;
        
        Outline(System::SharedPtr<SolidOnInvinciblePlayer> parent);
        
        void Render() override;
        
    protected:
    
        virtual ~Outline();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    SolidOnInvinciblePlayer();
    
    void Added(System::SharedPtr<Monocle::Entity> entity) override;
    void Update() override;
    void Removed(System::SharedPtr<Monocle::Entity> entity) override;
    
protected:

    virtual ~SolidOnInvinciblePlayer();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool wasCollidable;
    bool wasVisible;
    System::SharedPtr<SolidOnInvinciblePlayer::Outline> outline;
    
};

} // namespace Celeste


