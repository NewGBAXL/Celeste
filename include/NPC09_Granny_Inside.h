#pragma once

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

// Token: 0x02000184 RID: 388
class NPC09_Granny_Inside : public NPC
{
    typedef NPC09_Granny_Inside ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String DoorConversationAvailable;
    System::SharedPtr<Celeste::Hahaha> Hahaha;
    System::SharedPtr<GrannyLaughSfx> LaughSfx;
    
    NPC09_Granny_Inside(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~NPC09_Granny_Inside();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool get_HasDoorConversation();
    bool get_talkerEnabled();
    
    static const System::String DoorConversationDone;
    static const System::String CounterFlag;
    int32_t conversation;
    static const int32_t MaxConversation;
    System::SharedPtr<Player> player;
    System::SharedPtr<TalkComponent> talker;
    bool talking;
    System::SharedPtr<Monocle::Coroutine> talkRoutine;
    
    void OnTalk(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> TalkRoutine(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> StartLaughing();
    System::SharedPtr<System::Collections::IEnumerator> StopLaughing();
    void EndTalking(System::SharedPtr<Celeste::Level> level);
    
};

} // namespace Celeste


