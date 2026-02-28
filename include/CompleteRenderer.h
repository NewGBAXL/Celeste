#pragma once

#include <system/object.h>
#include <system/idisposable.h>
#include <system/action.h>

#include "HiresRenderer.h"

namespace Monocle
{
class Atlas;
class Coroutine;
class MTexture;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
namespace Xml
{
class XmlElement;
} // namespace Xml
} // namespace System

namespace Celeste {

// Token: 0x02000232 RID: 562
class CompleteRenderer : public HiresRenderer, public System::IDisposable
{
    typedef CompleteRenderer ThisType;
    typedef HiresRenderer BaseType;
    typedef System::IDisposable BaseType1;
    
    typedef ::System::BaseTypesInfo<BaseType, BaseType1> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Layer : public System::Object
    {
        typedef Layer ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        Microsoft::Xna::Framework::Vector2 ScrollFactor;
        
        Layer(System::SharedPtr<System::Xml::XmlElement> xml);
        
        virtual void Update(System::SharedPtr<Monocle::Scene> scene);
        virtual void Render(Microsoft::Xna::Framework::Vector2 scroll) = 0;
        Microsoft::Xna::Framework::Vector2 GetScrollPosition(Microsoft::Xna::Framework::Vector2 scroll);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class UILayer : public CompleteRenderer::Layer
    {
        typedef UILayer ThisType;
        typedef CompleteRenderer::Layer BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        UILayer(System::SharedPtr<CompleteRenderer> renderer, System::SharedPtr<System::Xml::XmlElement> xml);
        
        void Render(Microsoft::Xna::Framework::Vector2 scroll) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<CompleteRenderer> renderer;
        
    };
    
    class ImageLayer : public CompleteRenderer::Layer
    {
        typedef ImageLayer ThisType;
        typedef CompleteRenderer::Layer BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> Images;
        float Frame;
        float FrameRate;
        float Alpha;
        Microsoft::Xna::Framework::Vector2 Offset;
        Microsoft::Xna::Framework::Vector2 Speed;
        float Scale;
        
        ImageLayer(Microsoft::Xna::Framework::Vector2 offset, System::SharedPtr<Monocle::Atlas> atlas, System::SharedPtr<System::Xml::XmlElement> xml);
        
        void Update(System::SharedPtr<Monocle::Scene> scene) override;
        void Render(Microsoft::Xna::Framework::Vector2 scroll) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    bool get_HasUI();
    
    float SlideDuration;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<CompleteRenderer::Layer>>> Layers;
    Microsoft::Xna::Framework::Vector2 Scroll;
    Microsoft::Xna::Framework::Vector2 StartScroll;
    Microsoft::Xna::Framework::Vector2 CenterScroll;
    Microsoft::Xna::Framework::Vector2 Offset;
    float Scale;
    System::Action<Microsoft::Xna::Framework::Vector2> RenderUI;
    System::Action<> RenderPostUI;
    
    CompleteRenderer(System::SharedPtr<System::Xml::XmlElement> xml, System::SharedPtr<Monocle::Atlas> atlas, float delay, System::Action<> onDoneSlide = nullptr);
    
    void Dispose() override;
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void RenderContent(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~CompleteRenderer();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_HasUI;
    
    void set_HasUI(bool value);
    
    static const float ScrollRange;
    static const float ScrollSpeed;
    System::SharedPtr<Monocle::Atlas> atlas;
    System::SharedPtr<System::Xml::XmlElement> xml;
    float fadeAlpha;
    System::SharedPtr<Monocle::Coroutine> routine;
    Microsoft::Xna::Framework::Vector2 controlScroll;
    float controlMult;
    
    System::SharedPtr<System::Collections::IEnumerator> SlideRoutine(float delay, System::Action<> onDoneSlide);
    
};

} // namespace Celeste


