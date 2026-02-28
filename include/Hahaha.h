#pragma once

#include <system/string.h>
#include <system/nullable.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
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
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000361 RID: 865
class Hahaha : public Monocle::Entity
{
    typedef Hahaha ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Ha : public System::Object
    {
        typedef Ha ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Monocle::Sprite> Sprite;
        float Percent;
        float Duration;
        
        Ha();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    bool get_Enabled();
    void set_Enabled(bool value);
    
    Hahaha(Microsoft::Xna::Framework::Vector2 position, System::String ifSet = u"", bool triggerLaughSfx = false, System::Nullable<Microsoft::Xna::Framework::Vector2> triggerLaughSfxOrigin = nullptr);
    Hahaha(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~Hahaha();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool enabled;
    System::String ifSet;
    float timer;
    int32_t counter;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Hahaha::Ha>>> has;
    bool autoTriggerLaughSfx;
    Microsoft::Xna::Framework::Vector2 autoTriggerLaughOrigin;
    
};

} // namespace Celeste


