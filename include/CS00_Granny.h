#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
class NPC00_Granny;
class Player;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200027B RID: 635
class CS00_Granny : public CutsceneEntity
{
    typedef CS00_Granny ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS00_Granny(System::SharedPtr<NPC00_Granny> granny, System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS00_Granny();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<NPC00_Granny> granny;
    System::SharedPtr<Player> player;
    Microsoft::Xna::Framework::Vector2 endPlayerPosition;
    System::SharedPtr<Monocle::Coroutine> zoomCoroutine;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene();
    System::SharedPtr<System::Collections::IEnumerator> Meet();
    System::SharedPtr<System::Collections::IEnumerator> RunAlong();
    System::SharedPtr<System::Collections::IEnumerator> LaughAndAirQuotes();
    System::SharedPtr<System::Collections::IEnumerator> Laugh();
    System::SharedPtr<System::Collections::IEnumerator> StopLaughing();
    System::SharedPtr<System::Collections::IEnumerator> OminousZoom();
    System::SharedPtr<System::Collections::IEnumerator> PanToMaddy();
    
};

} // namespace Celeste


