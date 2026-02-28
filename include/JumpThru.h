#pragma once

#include <cstdint>

#include "Platform.h"

namespace Celeste
{
class Platform;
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

namespace Celeste {

// Token: 0x02000379 RID: 889
class JumpThru : public Platform
{
    typedef JumpThru ThisType;
    typedef Platform BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    JumpThru(Microsoft::Xna::Framework::Vector2 position, int32_t width, bool safe);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    bool HasRider();
    bool HasPlayerRider();
    System::SharedPtr<Player> GetPlayerRider();
    void MoveHExact(int32_t move) override;
    void MoveVExact(int32_t move) override;
    
protected:

    virtual ~JumpThru();
    
};

} // namespace Celeste


