#pragma once

#include <system/shared_ptr.h>

#include "WaveDashPage.h"

namespace Celeste
{
class AreaCompleteTitle;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001D8 RID: 472
class WaveDashPage06 : public WaveDashPage
{
    typedef WaveDashPage06 ThisType;
    typedef WaveDashPage BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    WaveDashPage06();
    
    System::SharedPtr<System::Collections::IEnumerator> Routine() override;
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<AreaCompleteTitle> title;
    
};

} // namespace Celeste


