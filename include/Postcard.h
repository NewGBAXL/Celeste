#pragma once

#include "Monocle/Entity.h"
#include "FancyText.h"

namespace Monocle
{
class Coroutine;
class Entity;
class MTexture;
class Scene;
class VirtualRenderTarget;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000235 RID: 565
class Postcard : public Monocle::Entity
{
    typedef Postcard ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Postcard(System::String msg, int32_t area);
    Postcard(System::String msg, System::String sfxEventIn, System::String sfxEventOut);
    
    System::SharedPtr<System::Collections::IEnumerator> DisplayRoutine();
    System::SharedPtr<System::Collections::IEnumerator> EaseIn();
    System::SharedPtr<System::Collections::IEnumerator> EaseOut();
    void BeforeRender();
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~Postcard();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float TextScale;
    System::SharedPtr<Monocle::MTexture> postcard;
    System::SharedPtr<Monocle::VirtualRenderTarget> target;
    System::SharedPtr<FancyText::Text> text;
    float alpha;
    float scale;
    float rotation;
    float buttonEase;
    System::String sfxEventIn;
    System::String sfxEventOut;
    System::SharedPtr<Monocle::Coroutine> easeButtonIn;
    
    System::SharedPtr<System::Collections::IEnumerator> EaseButtinIn();
    void Dispose();
    
};

} // namespace Celeste


