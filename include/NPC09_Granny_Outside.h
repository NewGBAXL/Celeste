#pragma once

#include "NPC.h"

namespace Celeste
{
class EntityData;
class GrannyLaughSfx;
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

// Token: 0x02000186 RID: 390
class NPC09_Granny_Outside : public NPC
{
    typedef NPC09_Granny_Outside ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    System::SharedPtr<Celeste::Hahaha> Hahaha;
    System::SharedPtr<GrannyLaughSfx> LaughSfx;
    
    NPC09_Granny_Outside(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~NPC09_Granny_Outside();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool talking;
    System::SharedPtr<Player> player;
    bool leaving;
    
    System::SharedPtr<System::Collections::IEnumerator> TalkRoutine(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> MoveRight();
    System::SharedPtr<System::Collections::IEnumerator> ExitRight();
    void EndTalking(System::SharedPtr<Celeste::Level> level);
    
};

} // namespace Celeste


