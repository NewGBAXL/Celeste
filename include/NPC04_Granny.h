#pragma once

#include "NPC.h"

namespace Celeste
{
class Hahaha;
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

// Token: 0x02000267 RID: 615
class NPC04_Granny : public NPC
{
    typedef NPC04_Granny ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Celeste::Hahaha> Hahaha;
    
    NPC04_Granny(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~NPC04_Granny();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool cutscene;
    System::SharedPtr<Monocle::Coroutine> talkRoutine;
    static const System::String talkedFlagA;
    static const System::String talkedFlagB;
    
    void OnTalk(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> TalkRoutine(System::SharedPtr<Player> player);
    void TalkEnd(System::SharedPtr<Celeste::Level> level);
    
};

} // namespace Celeste


