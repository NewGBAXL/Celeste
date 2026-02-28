#pragma once

#include "Monocle/Component.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
enum class SpriteEffects;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Component;
} // namespace Monocle

namespace Monocle {

// Token: 0x020000F1 RID: 241
class GraphicsComponent : public Component
{
    typedef GraphicsComponent ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float get_X();
    void set_X(float value);
    float get_Y();
    void set_Y(float value);
    bool get_FlipX();
    void set_FlipX(bool value);
    bool get_FlipY();
    void set_FlipY(bool value);
    Microsoft::Xna::Framework::Vector2 get_RenderPosition();
    void set_RenderPosition(Microsoft::Xna::Framework::Vector2 value);
    
    Microsoft::Xna::Framework::Vector2 Position;
    Microsoft::Xna::Framework::Vector2 Origin;
    Microsoft::Xna::Framework::Vector2 Scale;
    float Rotation;
    Microsoft::Xna::Framework::Color Color;
    Microsoft::Xna::Framework::Graphics::SpriteEffects Effects;
    
    GraphicsComponent(bool active);
    
    void DrawOutline(int32_t offset = 1);
    void DrawOutline(Microsoft::Xna::Framework::Color color, int32_t offset = 1);
    void DrawSimpleOutline();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Monocle


