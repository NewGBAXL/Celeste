#pragma once

#include "Overworld.h"
#include "Monocle/Scene.h"

namespace Celeste
{
class HiresSnow;
class Overworld;
class Postcard;
class Session;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
namespace Threading
{
class Thread;
} // namespace Threading
} // namespace System

namespace Celeste {

// Token: 0x02000255 RID: 597
class OverworldLoader : public Monocle::Scene
{
    typedef OverworldLoader ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Celeste::Overworld::StartMode StartMode;
    System::SharedPtr<HiresSnow> Snow;
    
    OverworldLoader(Celeste::Overworld::StartMode startMode, System::SharedPtr<HiresSnow> snow = nullptr);
    
    void Begin() override;
    void BeforeRender() override;
    
protected:

    virtual ~OverworldLoader();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool loaded;
    bool fadeIn;
    System::SharedPtr<Overworld> overworld;
    System::SharedPtr<Postcard> postcard;
    bool showVariantPostcard;
    bool showUnlockCSidePostcard;
    System::SharedPtr<System::Threading::Thread> activeThread;
    
    void LoadThread();
    System::SharedPtr<System::Collections::IEnumerator> Routine(System::SharedPtr<Session> session);
    void CheckVariantsPostcardAtLaunch();
    
};

} // namespace Celeste


