#pragma once

#include <system/string.h>
#include <cstdint>

#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
class NPC;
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

// Token: 0x02000221 RID: 545
class CS05_TheoInMirror : public CutsceneEntity
{
    typedef CS05_TheoInMirror ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS05_TheoInMirror(System::SharedPtr<NPC> theo, System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS05_TheoInMirror();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<NPC> theo;
    System::SharedPtr<Player> player;
    int32_t playerFinalX;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    
};

} // namespace Celeste


