#pragma once

#include "WaveDashPage.h"
#include "FancyText.h"

namespace Celeste
{
class WaveDashPresentation;
} // namespace Celeste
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
} // namespace System

namespace Celeste {

// Token: 0x020001D9 RID: 473
class WaveDashPage02 : public WaveDashPage
{
    typedef WaveDashPage02 ThisType;
    typedef WaveDashPage BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class TitleText : public System::Object
    {
        typedef TitleText ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        static const float Scale;
        System::String Text;
        Microsoft::Xna::Framework::Vector2 Position;
        float Width;
        
        TitleText(Microsoft::Xna::Framework::Vector2 pos, System::String text);
        
        System::SharedPtr<System::Collections::IEnumerator> Stamp();
        void Render();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        float ease;
        
    };
    
    
public:

    WaveDashPage02();
    
    void Added(System::SharedPtr<WaveDashPresentation> presentation) override;
    System::SharedPtr<System::Collections::IEnumerator> Routine() override;
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<WaveDashPage02::TitleText>>> title;
    System::SharedPtr<FancyText::Text> list;
    int32_t listIndex;
    float impossibleEase;
    
};

} // namespace Celeste


