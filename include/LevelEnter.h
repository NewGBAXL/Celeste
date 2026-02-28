#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Scene.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class Postcard;
class Session;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200024F RID: 591
class LevelEnter : public Monocle::Scene
{
    typedef LevelEnter ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class BSideTitle : public Monocle::Entity
    {
        typedef BSideTitle ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        BSideTitle(System::SharedPtr<Session> session);
        
        System::SharedPtr<System::Collections::IEnumerator> EaseIn();
        System::SharedPtr<System::Collections::IEnumerator> EaseOut();
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~BSideTitle();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::String title;
        System::String musicBy;
        System::String artist;
        System::SharedPtr<Monocle::MTexture> artistImage;
        System::String album;
        float musicByWidth;
        System::ArrayPtr<float> fade;
        System::ArrayPtr<float> offsets;
        float offset;
        
        System::SharedPtr<System::Collections::IEnumerator> FadeTo(int32_t index, float target, float duration);
        
    };
    
    
public:

    static void Go(System::SharedPtr<Session> session, bool fromSaveData);
    void BeforeRender() override;
    
protected:

    virtual ~LevelEnter();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Session> session;
    System::SharedPtr<Postcard> postcard;
    bool fromSaveData;
    
    LevelEnter(System::SharedPtr<Session> session, bool fromSaveData);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(LevelEnter, CODEPORTING_ARGS(System::SharedPtr<Session> session, bool fromSaveData));
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    
};

} // namespace Celeste


