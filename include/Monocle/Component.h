#pragma once

#include <system/object_ext.h>
#include <system/constraints.h>

#include "Monocle/Scene.h"
#include "Monocle/Entity.h"

namespace Monocle
{
class Camera;
class Entity;
class Scene;
} // namespace Monocle

namespace Monocle {

// Token: 0x020000F0 RID: 240
class Component : public System::Object
{
    typedef Component ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::Entity> get_Entity();
    System::SharedPtr<Monocle::Scene> get_Scene();
    
    bool Active;
    bool Visible;
    
    Component(bool active, bool visible);
    
    virtual void Added(System::SharedPtr<Monocle::Entity> entity);
    virtual void Removed(System::SharedPtr<Monocle::Entity> entity);
    virtual void EntityAdded(System::SharedPtr<Monocle::Scene> scene);
    virtual void EntityRemoved(System::SharedPtr<Monocle::Scene> scene);
    virtual void SceneEnd(System::SharedPtr<Monocle::Scene> scene);
    virtual void EntityAwake();
    virtual void Update();
    virtual void Render();
    virtual void DebugRender(System::SharedPtr<Camera> camera);
    virtual void HandleGraphicsReset();
    virtual void HandleGraphicsCreate();
    void RemoveSelf();
    template <typename T>
    T SceneAs()
    {
        typedef Monocle::Scene BaseT_Scene;
        assert_is_base_of(BaseT_Scene, T);
        
        return System::AsCast<T>(this->get_Scene());
    }
    
    template <typename T>
    T EntityAs()
    {
        typedef Monocle::Entity BaseT_Entity;
        assert_is_base_of(BaseT_Entity, T);
        
        return System::AsCast<T>(this->get_Entity());
    }
    
    
protected:

    virtual ~Component();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Entity> pr_Entity;
    
    void set_Entity(System::SharedPtr<Monocle::Entity> value);
    
};

} // namespace Monocle


