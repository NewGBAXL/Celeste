#pragma once

#include <cstdint>

#include "Monocle/Component.h"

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
class Component;
class Entity;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000154 RID: 340
class ClimbBlocker : public Monocle::Component
{
    typedef ClimbBlocker ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool Blocking;
    bool Edge;
    
    ClimbBlocker(bool edge);
    
    static bool Check(System::SharedPtr<Monocle::Scene> scene, System::SharedPtr<Monocle::Entity> entity, Microsoft::Xna::Framework::Vector2 at);
    static bool Check(System::SharedPtr<Monocle::Scene> scene, System::SharedPtr<Monocle::Entity> entity);
    static bool EdgeCheck(System::SharedPtr<Monocle::Scene> scene, System::SharedPtr<Monocle::Entity> entity, int32_t dir);
    
};

} // namespace Celeste


