#pragma once

#include <system/shared_ptr.h>

#include "NPC.h"

namespace Celeste
{
class EntityData;
class GrannyLaughSfx;
class Hahaha;
class Level;
class Player;
class TalkComponent;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Coroutine;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000183 RID: 387
class NPC07X_Granny_Ending : public NPC
{
    typedef NPC07X_Granny_Ending ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Celeste::Hahaha> Hahaha;
    System::SharedPtr<GrannyLaughSfx> LaughSfx;
    
    NPC07X_Granny_Ending(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, bool ch9EasterEgg = false);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~NPC07X_Granny_Ending();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<TalkComponent> talker;
    System::SharedPtr<Monocle::Coroutine> talkRoutine;
    int32_t conversation;
    bool ch9EasterEgg;
    
    void OnTalk(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> TalkRoutine(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> StartLaughing();
    System::SharedPtr<System::Collections::IEnumerator> StopLaughing();
    void EndTalking(System::SharedPtr<Celeste::Level> level);
    
};

} // namespace Celeste


