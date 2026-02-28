#pragma once

#include <system/string.h>

#include "WaveDashPage.h"
#include "FancyText.h"

namespace Celeste
{
class AreaCompleteTitle;
class WaveDashPresentation;
} // namespace Celeste
namespace Monocle
{
class MTexture;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001D5 RID: 469
class WaveDashPage03 : public WaveDashPage
{
    typedef WaveDashPage03 ThisType;
    typedef WaveDashPage BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    WaveDashPage03();
    
    void Added(System::SharedPtr<WaveDashPresentation> presentation) override;
    System::SharedPtr<System::Collections::IEnumerator> Routine() override;
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::String title;
    System::String titleDisplayed;
    System::SharedPtr<Monocle::MTexture> clipArt;
    float clipArtEase;
    System::SharedPtr<FancyText::Text> infoText;
    System::SharedPtr<AreaCompleteTitle> easyText;
    
};

} // namespace Celeste


