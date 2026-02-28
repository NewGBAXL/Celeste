#pragma once

#include "NPC.h"

namespace Celeste
{
class Level;
class Player;
class Selfie;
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

// Token: 0x02000273 RID: 627
class NPC02_Theo : public NPC
{
    typedef NPC02_Theo ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    NPC02_Theo(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~NPC02_Theo();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t get_CurrentConversation();
    void set_CurrentConversation(int32_t value);
    
    static const System::String DoneTalking;
    static const System::String HadntMetAtStart;
    System::SharedPtr<Monocle::Coroutine> talkRoutine;
    System::SharedPtr<Celeste::Selfie> selfie;
    
    void OnTalk(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> Talk(System::SharedPtr<Player> player);
    void OnTalkEnd(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> ShowPhotos();
    System::SharedPtr<System::Collections::IEnumerator> HidePhotos();
    System::SharedPtr<System::Collections::IEnumerator> Selfie();
    System::SharedPtr<System::Collections::IEnumerator> SelfieFiltered();
    
};

} // namespace Celeste


