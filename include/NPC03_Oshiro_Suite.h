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

// Token: 0x0200026E RID: 622
class NPC03_Oshiro_Suite : public NPC
{
    typedef NPC03_Oshiro_Suite ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    NPC03_Oshiro_Suite(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~NPC03_Oshiro_Suite();
    
private:

    static const System::String ConversationCounter;
    bool finishedTalking;
    
    void OnTalk(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> Talk(System::SharedPtr<Player> player);
    void EndTalking(System::SharedPtr<Celeste::Level> level);
    
};

} // namespace Celeste


