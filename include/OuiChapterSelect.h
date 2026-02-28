#pragma once

#include "Overworld.h"
#include "Oui.h"

namespace Celeste
{
class Oui;
class OuiChapterSelectIcon;
class Overworld;
} // namespace Celeste
namespace Monocle
{
class MTexture;
class Scene;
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

// Token: 0x020002FB RID: 763
class OuiChapterSelect : public Oui
{
    typedef OuiChapterSelect ThisType;
    typedef Oui BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool IsStart(System::SharedPtr<Celeste::Overworld> overworld, Celeste::Overworld::StartMode start) override;
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    System::SharedPtr<System::Collections::IEnumerator> Enter(System::SharedPtr<Oui> from) override;
    System::SharedPtr<System::Collections::IEnumerator> Leave(System::SharedPtr<Oui> next) override;
    void AdvanceToNext();
    void _anonymous_method_0();
    void Update() override;
    void Render() override;
    
    OuiChapterSelect();
    
protected:

    virtual ~OuiChapterSelect();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t get_area();
    void set_area(int32_t value);
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiChapterSelectIcon>>> icons;
    int32_t indexToSnap;
    static const int32_t scarfSegmentSize;
    System::SharedPtr<Monocle::MTexture> scarf;
    System::ArrayPtr<System::SharedPtr<Monocle::MTexture>> scarfSegments;
    float ease;
    float journalEase;
    bool journalEnabled;
    bool disableInput;
    bool display;
    float inputDelay;
    bool autoAdvancing;
    
    System::SharedPtr<System::Collections::IEnumerator> EaseOut(System::SharedPtr<Oui> next);
    System::SharedPtr<System::Collections::IEnumerator> AutoAdvanceRoutine();
    void EaseCamera();
    System::SharedPtr<System::Collections::IEnumerator> PerformCh8Unlock();
    System::SharedPtr<System::Collections::IEnumerator> SetupCh9Unlock();
    System::SharedPtr<System::Collections::IEnumerator> PerformCh9Unlock(bool easeCamera = true);
    
};

} // namespace Celeste


