#pragma once

#include <system/string.h>

#include "Monocle/Scene.h"

namespace Celeste
{
class AreaCompleteTitle;
class CompleteRenderer;
class HiresSnow;
class Session;
} // namespace Celeste
namespace Monocle
{
class Atlas;
class Scene;
} // namespace Monocle
namespace System
{
namespace Xml
{
class XmlElement;
} // namespace Xml
} // namespace System

namespace Celeste {

// Token: 0x020002F5 RID: 757
class AreaComplete : public Monocle::Scene
{
    typedef AreaComplete ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Celeste::Session> Session;
    
    void _anonymous_method_0(System::SharedPtr<AreaComplete> self);
    void _anonymous_method_1(System::SharedPtr<AreaComplete> self, Microsoft::Xna::Framework::Vector2 v);
    
    AreaComplete(System::SharedPtr<Celeste::Session> session, System::SharedPtr<System::Xml::XmlElement> xml, System::SharedPtr<Monocle::Atlas> atlas, System::SharedPtr<HiresSnow> snow);
    
    void End() override;
    void _anonymous_method_2(System::SharedPtr<AreaComplete> self);
    void Update() override;
    static void Info(float ease, System::String speedrunTimerChapterString, System::String speedrunTimerFileString, System::String chapterSpeedrunText, System::String versionText);
    static void VersionNumberAndVariants(System::String version, float ease, float alpha);
    
protected:

    virtual ~AreaComplete();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool finishedSlide;
    bool canConfirm;
    System::SharedPtr<HiresSnow> snow;
    float speedrunTimerDelay;
    float speedrunTimerEase;
    System::String speedrunTimerChapterString;
    System::String speedrunTimerFileString;
    System::String chapterSpeedrunText;
    System::SharedPtr<AreaCompleteTitle> title;
    System::SharedPtr<CompleteRenderer> complete;
    System::String version;
    
    void RenderUI();
    
};

} // namespace Celeste


