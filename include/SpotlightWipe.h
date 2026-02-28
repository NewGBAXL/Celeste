#pragma once

#include "ScreenWipe.h"

namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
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
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002F4 RID: 756
class SpotlightWipe : public ScreenWipe
{
    typedef SpotlightWipe ThisType;
    typedef ScreenWipe BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static Microsoft::Xna::Framework::Vector2 FocusPoint;
    static float Modifier;
    bool Linear;
    
    SpotlightWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete = nullptr);
    
    void Cancel() override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    static void DrawSpotlight(Microsoft::Xna::Framework::Vector2 position, float radius, Microsoft::Xna::Framework::Color color);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float SmallCircleRadius;
    static const float EaseDuration;
    static const float EaseOpenPercent;
    static const float EaseClosePercent;
    static System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> vertexBuffer;
    System::SharedPtr<FMOD::Studio::EventInstance> sfx;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


