#pragma once

#include <system/details/pointer_collection_helpers.h>

#include "Monocle/Scene.h"
#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Scene;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000135 RID: 309
template<typename T>
class SpecEntity : public Entity
{
    typedef Scene BaseT_Scene;
    assert_is_base_of(BaseT_Scene, T);
    
    typedef SpecEntity<T> ThisType;
    typedef Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_TEMPLATE_CLASS(ThisType, ThisTypeBaseTypesInfo);
    
    template<typename FT0> friend class SpecEntity;
    
public:

    T get_SpecScene()
    {
        return pr_SpecScene;
    }
    
    SpecEntity(Microsoft::Xna::Framework::Vector2 position) : Entity(position), pr_SpecScene(T())
    {
    }
    
    SpecEntity() : pr_SpecScene(T())
    {
    }
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override
    {
        Monocle::Entity::Added(scene);
        if (System::ObjectExt::Is<T>(Monocle::Entity::get_Scene()))
        {
            this->set_SpecScene((System::AsCast<T>(Monocle::Entity::get_Scene())));
        }
    }
    
    void Removed(System::SharedPtr<Monocle::Scene> scene) override
    {
        this->set_SpecScene(System::Default<T>());
        Monocle::Entity::Removed(scene);
    }
    
    void SetTemplateWeakPtr(uint32_t argument) override
    {
        switch (argument)
        {
            case 0:
                break;
                
        }
    }
    
protected:

    virtual ~SpecEntity()
    {
    }
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override
    {
        Entity::GetSharedMembers(result);
        
        result.Add("Monocle::SpecEntity::pr_SpecScene", this->pr_SpecScene);
    }
    #endif
    
    
    
private:

    T pr_SpecScene;
    
    void set_SpecScene(T value)
    {
        pr_SpecScene = value;
    }
    
    
};

} // namespace Monocle


