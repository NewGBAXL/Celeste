#pragma once

#include <system/string.h>

#include "Monocle/Scene.h"

namespace Celeste
{
class HiresSnow;
class OverworldLoader;
class Session;
} // namespace Celeste
namespace Monocle
{
class Atlas;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
namespace Xml
{
class XmlElement;
} // namespace Xml
} // namespace System

namespace Celeste {

// Token: 0x02000259 RID: 601
class LevelExit : public Monocle::Scene
{
    typedef LevelExit ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Mode
    {
        SaveAndQuit,
        GiveUp,
        Restart,
        GoldenBerryRestart,
        Completed,
        CompletedInterlude
    };
    
    
public:

    System::String GoldenStrawberryEntryLevel;
    
    LevelExit(LevelExit::Mode mode, System::SharedPtr<Session> session, System::SharedPtr<HiresSnow> snow = nullptr);
    
    void Begin() override;
    void Update() override;
    
protected:

    virtual ~LevelExit();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    LevelExit::Mode mode;
    System::SharedPtr<Session> session;
    float timer;
    System::SharedPtr<System::Xml::XmlElement> completeXml;
    System::SharedPtr<Monocle::Atlas> completeAtlas;
    bool completeLoaded;
    System::SharedPtr<HiresSnow> snow;
    System::SharedPtr<OverworldLoader> overworldLoader;
    static const float MinTimeForCompleteScreen;
    
    void LoadCompleteThread();
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    
};

} // namespace Celeste


