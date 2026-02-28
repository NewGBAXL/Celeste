#pragma once

#include <system/object.h>
#include <cstdint>

namespace Celeste
{
class WaveDashPresentation;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001DC RID: 476
class WaveDashPage : public System::Object
{
    typedef WaveDashPage ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Transitions
    {
        ScaleIn,
        FadeIn,
        Rotate3D,
        Blocky,
        Spiral
    };
    
    
public:

    int32_t get_Width();
    int32_t get_Height();
    
    System::SharedPtr<WaveDashPresentation> Presentation;
    Microsoft::Xna::Framework::Color ClearColor;
    WaveDashPage::Transitions Transition;
    bool AutoProgress;
    bool WaitingForInput;
    
    virtual System::SharedPtr<System::Collections::IEnumerator> Routine() = 0;
    virtual void Added(System::SharedPtr<WaveDashPresentation> presentation);
    virtual void Update();
    virtual void Render();
    
    WaveDashPage();
    
protected:

    System::SharedPtr<System::Collections::IEnumerator> PressButton();
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


