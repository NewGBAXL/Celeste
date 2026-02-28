#pragma once

#include <system/shared_ptr.h>

#include "NPC.h"

namespace Celeste
{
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
class ParticleType;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200026D RID: 621
class NPC03_Oshiro_Lobby : public NPC
{
    typedef NPC03_Oshiro_Lobby ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_AppearSpark;
    
    NPC03_Oshiro_Lobby(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~NPC03_Oshiro_Lobby();
    
private:

    float startX;
    
    void OnTalk(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


