#pragma once

#include <system/shared_ptr.h>

#include "WaveDashPage.h"

namespace Celeste
{
class AreaCompleteTitle;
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

// Token: 0x020001DA RID: 474
class WaveDashPage01 : public WaveDashPage
{
    typedef WaveDashPage01 ThisType;
    typedef WaveDashPage BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    WaveDashPage01();
    
    void Added(System::SharedPtr<WaveDashPresentation> presentation) override;
    System::SharedPtr<System::Collections::IEnumerator> Routine() override;
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<AreaCompleteTitle> title;
    float subtitleEase;
    
};

} // namespace Celeste


