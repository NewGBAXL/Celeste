#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
class NPC03_Theo_Escaping;
class Player;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000289 RID: 649
class CS03_TheoEscape : public CutsceneEntity
{
    typedef CS03_TheoEscape ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS03_TheoEscape(System::SharedPtr<NPC03_Theo_Escaping> theo, System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS03_TheoEscape();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<NPC03_Theo_Escaping> theo;
    System::SharedPtr<Player> player;
    Microsoft::Xna::Framework::Vector2 theoStart;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> StartRemoveVent();
    System::SharedPtr<System::Collections::IEnumerator> StopRemovingVent();
    System::SharedPtr<System::Collections::IEnumerator> RemoveVent();
    System::SharedPtr<System::Collections::IEnumerator> GivePhone();
    
};

} // namespace Celeste


