#pragma once

#include <system/shared_ptr.h>

#include "OuiJournalPage.h"

namespace Celeste
{
class OuiJournal;
class OuiJournalPage;
} // namespace Celeste
namespace Monocle
{
class VirtualRenderTarget;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000249 RID: 585
class OuiJournalGlobal : public OuiJournalPage
{
    typedef OuiJournalGlobal ThisType;
    typedef OuiJournalPage BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    OuiJournalGlobal(System::SharedPtr<OuiJournal> journal);
    
    void Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<OuiJournalPage::Table> table;
    
};

} // namespace Celeste


