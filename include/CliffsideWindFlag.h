#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001B2 RID: 434
class CliffsideWindFlag : public Monocle::Entity
{
    typedef CliffsideWindFlag ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Segment : public System::Object
    {
        typedef Segment ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Monocle::MTexture> Texture;
        Microsoft::Xna::Framework::Vector2 Offset;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    CliffsideWindFlag(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~CliffsideWindFlag();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float get_wind();
    
    System::ArrayPtr<System::SharedPtr<CliffsideWindFlag::Segment>> segments;
    float sine;
    float random;
    int32_t sign;
    
    float Sin(float timer);
    void SetFlagSegmentPosition(int32_t i, bool snap);
    
};

} // namespace Celeste


