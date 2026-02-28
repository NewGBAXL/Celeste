#pragma once

#include "NPC.h"

namespace Celeste
{
class EntityData;
class Level;
class Player;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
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
} // namespace System

namespace Celeste {

// Token: 0x02000269 RID: 617
class NPC03_Oshiro_Cluttter : public NPC
{
    typedef NPC03_Oshiro_Cluttter ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 get_ZoomPoint();
    
    static const System::String TalkFlagsA;
    static const System::String TalkFlagsB;
    static const System::String ClearedFlags;
    static const System::String FinishedFlag;
    static const System::String DoorOpenFlag;
    Microsoft::Xna::Framework::Vector2 HomePosition;
    
    NPC03_Oshiro_Cluttter(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    System::SharedPtr<System::Collections::IEnumerator> PaceRight();
    System::SharedPtr<System::Collections::IEnumerator> PaceLeft();
    void Update() override;
    
protected:

    virtual ~NPC03_Oshiro_Cluttter();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t sectionsComplete;
    bool talked;
    bool inRoutine;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> nodes;
    System::SharedPtr<Monocle::Coroutine> paceRoutine;
    System::SharedPtr<Monocle::Coroutine> talkRoutine;
    System::SharedPtr<SoundSource> paceSfx;
    float paceTimer;
    
    void OnTalk(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> TalkRoutine(System::SharedPtr<Player> player);
    void EndTalkRoutine(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> StandUp();
    System::SharedPtr<System::Collections::IEnumerator> Pace();
    
};

} // namespace Celeste


