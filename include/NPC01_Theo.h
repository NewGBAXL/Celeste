#pragma once

#include "NPC.h"

namespace Celeste
{
class Level;
class Player;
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
class ParticleType;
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

// Token: 0x02000272 RID: 626
class NPC01_Theo : public NPC
{
    typedef NPC01_Theo ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_YOLO;
    
    NPC01_Theo(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~NPC01_Theo();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const System::String DoneTalking;
    int32_t currentConversation;
    System::SharedPtr<Monocle::Coroutine> talkRoutine;
    
    void OnTalk(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> Talk(System::SharedPtr<Player> player);
    void OnTalkEnd(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> Yolo();
    
};

} // namespace Celeste


