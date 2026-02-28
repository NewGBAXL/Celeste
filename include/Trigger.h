#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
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
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200034E RID: 846
class Trigger : public Monocle::Entity
{
    typedef Trigger ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class PositionModes
    {
        NoEffect,
        HorizontalCenter,
        VerticalCenter,
        TopToBottom,
        BottomToTop,
        LeftToRight,
        RightToLeft
    };
    
    
public:

    bool get_PlayerIsInside();
    
    bool Triggered;
    
    Trigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    virtual void OnEnter(System::SharedPtr<Player> player);
    virtual void OnStay(System::SharedPtr<Player> player);
    virtual void OnLeave(System::SharedPtr<Player> player);
    
protected:

    float GetPositionLerp(System::SharedPtr<Player> player, Trigger::PositionModes mode);
    
    virtual ~Trigger();
    
private:

    bool pr_PlayerIsInside;
    
    void set_PlayerIsInside(bool value);
    
};

} // namespace Celeste


