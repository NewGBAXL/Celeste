#pragma once

#include <system/shared_ptr.h>

#include "WaveDashPage.h"
#include "FancyText.h"

namespace Celeste
{
class WaveDashPlaybackTutorial;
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

// Token: 0x020001D7 RID: 471
class WaveDashPage04 : public WaveDashPage
{
    typedef WaveDashPage04 ThisType;
    typedef WaveDashPage BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    WaveDashPage04();
    
    void Added(System::SharedPtr<WaveDashPresentation> presentation) override;
    System::SharedPtr<System::Collections::IEnumerator> Routine() override;
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<WaveDashPlaybackTutorial> tutorial;
    System::SharedPtr<FancyText::Text> list;
    int32_t listIndex;
    float time;
    
};

} // namespace Celeste


