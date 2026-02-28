#pragma once

#include "Monocle/Scene.h"
#include "HiresRenderer.h"

namespace Celeste
{
class Language;
} // namespace Celeste
namespace Monocle
{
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
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000390 RID: 912
class PreviewDialog : public Monocle::Scene
{
    typedef PreviewDialog ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Renderer : public HiresRenderer
    {
        typedef Renderer ThisType;
        typedef HiresRenderer BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<PreviewDialog> previewer;
        
        Renderer(System::SharedPtr<PreviewDialog> previewer);
        
        void RenderContent(System::SharedPtr<Monocle::Scene> scene) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    Microsoft::Xna::Framework::Vector2 get_Mouse();
    
    PreviewDialog(System::SharedPtr<Language> language = nullptr, float listScroll = 64.f, float textboxScroll = 0.f, System::String dialog = nullptr);
    
    void End() override;
    void Update() override;
    
protected:

    virtual ~PreviewDialog();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Language> language;
    System::SharedPtr<System::Collections::Generic::List<System::String>> list;
    Microsoft::Xna::Framework::Vector2 listScroll;
    static const float scale;
    System::String current;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Object>>> elements;
    Microsoft::Xna::Framework::Vector2 textboxScroll;
    float delay;
    
    void ClearTextboxes();
    void SetCurrent(System::String id);
    void SetLanguage(System::SharedPtr<Language> lan);
    void UnsetLanguage();
    void RenderContent();
    bool MouseOverOption(int32_t i);
    
};

} // namespace Celeste


