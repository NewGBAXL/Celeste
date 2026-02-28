#pragma once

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

// Token: 0x0200029A RID: 666
class OuiJournalCover : public OuiJournalPage
{
    typedef OuiJournalCover ThisType;
    typedef OuiJournalPage BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    OuiJournalCover(System::SharedPtr<OuiJournal> journal);
    
    void Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer) override;
    
};

} // namespace Celeste


