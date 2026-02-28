#pragma once

#include <system/shared_ptr.h>

#include "OuiJournalPage.h"

namespace Celeste
{
class AreaStats;
class OuiJournal;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class VirtualRenderTarget;
} // namespace Monocle
namespace System
{
class String;
} // namespace System

namespace Celeste {

// Token: 0x0200029E RID: 670
class OuiJournalProgress : public OuiJournalPage
{
    typedef OuiJournalProgress ThisType;
    typedef OuiJournalPage BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    OuiJournalProgress(System::SharedPtr<OuiJournal> journal);
    
    void Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<OuiJournalPage::Table> table;
    
    System::String CompletionIcon(System::SharedPtr<AreaStats> data);
    void DrawIcon(Microsoft::Xna::Framework::Vector2 pos, bool obtained, System::String icon);
    
};

} // namespace Celeste


