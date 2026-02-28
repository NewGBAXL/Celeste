#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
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

// Token: 0x02000173 RID: 371
class CS06_Reflection : public CutsceneEntity
{
    typedef CS06_Reflection ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS06_Reflection(System::SharedPtr<Player> player, float targetX);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS06_Reflection();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    float targetX;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    
};

} // namespace Celeste


