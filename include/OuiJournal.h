#pragma once

#include <system/shared_ptr.h>

#include "Oui.h"
#include "MountainCamera.h"

namespace Celeste
{
class Oui;
class OuiJournalPage;
} // namespace Celeste
namespace Monocle
{
class MTexture;
class VirtualRenderTarget;
} // namespace Monocle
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

// Token: 0x02000299 RID: 665
class OuiJournal : public Oui
{
    typedef OuiJournal ThisType;
    typedef Oui BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<OuiJournalPage> get_Page();
    System::SharedPtr<OuiJournalPage> get_NextPage();
    System::SharedPtr<OuiJournalPage> get_PrevPage();
    
    bool PageTurningLocked;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiJournalPage>>> Pages;
    int32_t PageIndex;
    System::SharedPtr<Monocle::VirtualRenderTarget> CurrentPageBuffer;
    System::SharedPtr<Monocle::VirtualRenderTarget> NextPageBuffer;
    
    System::SharedPtr<System::Collections::IEnumerator> Enter(System::SharedPtr<Oui> from) override;
    void HandleGraphicsReset() override;
    System::SharedPtr<System::Collections::IEnumerator> TurnPage(int32_t direction);
    System::SharedPtr<System::Collections::IEnumerator> Leave(System::SharedPtr<Oui> next) override;
    void Update() override;
    void Render() override;
    
    OuiJournal();
    
protected:

    virtual ~OuiJournal();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float onScreenX;
    static const float offScreenX;
    bool turningPage;
    float turningScale;
    Microsoft::Xna::Framework::Color backColor;
    bool fromAreaInspect;
    float rotation;
    MountainCamera cameraStart;
    MountainCamera cameraEnd;
    System::SharedPtr<Monocle::MTexture> arrow;
    float dot;
    float dotTarget;
    float dotEase;
    float leftArrowEase;
    float rightArrowEase;
    
    System::SharedPtr<System::Collections::IEnumerator> EaseOut(float duration);
    void Close();
    
};

} // namespace Celeste


