#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Scene.h"

namespace Celeste
{
class HiresSnow;
} // namespace Celeste
namespace Monocle
{
class Atlas;
class Entity;
class Image;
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
namespace Threading
{
class Thread;
} // namespace Threading
} // namespace System

namespace Celeste {

// Token: 0x02000244 RID: 580
class GameLoader : public Monocle::Scene
{
    typedef GameLoader ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<HiresSnow> Snow;
    
    GameLoader();
    
    void Begin() override;
    System::SharedPtr<System::Collections::IEnumerator> IntroRoutine();
    void Update() override;
    
protected:

    virtual ~GameLoader();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Atlas> opening;
    bool loaded;
    bool audioLoaded;
    bool audioStarted;
    bool dialogLoaded;
    System::SharedPtr<Monocle::Entity> handler;
    System::SharedPtr<System::Threading::Thread> activeThread;
    bool skipped;
    bool ready;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> loadingTextures;
    float loadingFrame;
    float loadingAlpha;
    
    void LoadThread();
    System::SharedPtr<System::Collections::IEnumerator> FadeInOut(System::SharedPtr<Monocle::Image> img);
    
};

} // namespace Celeste


