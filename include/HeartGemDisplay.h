#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Tween.h"
#include "Monocle/Component.h"

namespace Celeste
{
enum class AreaMode;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Component;
class Coroutine;
class Image;
class Sprite;
class Tween;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002EE RID: 750
class HeartGemDisplay : public Monocle::Component
{
    typedef HeartGemDisplay ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 Position;
    System::ArrayPtr<System::SharedPtr<Monocle::Sprite>> Sprites;
    Microsoft::Xna::Framework::Vector2 TargetPosition;
    
    void _anonymous_method_0(System::SharedPtr<HeartGemDisplay> self, System::SharedPtr<Monocle::Tween> t);
    
    HeartGemDisplay(int32_t heartgem, bool hasGem);
    
    void Wiggle();
    void Appear(AreaMode mode);
    void SetCurrentMode(AreaMode mode, bool has);
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Color get_SpriteColor();
    void set_SpriteColor(Microsoft::Xna::Framework::Color value);
    
    System::SharedPtr<Monocle::Image> bg;
    System::SharedPtr<Monocle::Wiggler> rotateWiggler;
    System::SharedPtr<Monocle::Coroutine> routine;
    Microsoft::Xna::Framework::Vector2 bounce;
    System::SharedPtr<Monocle::Tween> tween;
    
    System::SharedPtr<System::Collections::IEnumerator> AppearSequence(System::SharedPtr<Monocle::Sprite> sprite);
    
};

} // namespace Celeste


