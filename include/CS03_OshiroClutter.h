#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "CutsceneEntity.h"

namespace Celeste
{
class ClutterDoor;
class Level;
class NPC03_Oshiro_Cluttter;
class Player;
} // namespace Celeste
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

// Token: 0x02000283 RID: 643
class CS03_OshiroClutter : public CutsceneEntity
{
    typedef CS03_OshiroClutter ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS03_OshiroClutter(System::SharedPtr<Player> player, System::SharedPtr<NPC03_Oshiro_Cluttter> oshiro, int32_t index);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS03_OshiroClutter();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t index;
    System::SharedPtr<Player> player;
    System::SharedPtr<NPC03_Oshiro_Cluttter> oshiro;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterDoor>>> doors;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> Collapse();
    void SetMusic();
    
};

} // namespace Celeste


