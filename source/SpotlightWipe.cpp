#include "SpotlightWipe.h"

#include <system/scope_guard.h>

#include "SaveData.h"
#include "Monocle/Scene.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "FMOD/Studio/STOP_MODE.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/RESULT.h"
#include "Audio.h"
#include "Assists.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3732749522u, ::Celeste::SpotlightWipe, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 SpotlightWipe::FocusPoint;
float SpotlightWipe::Modifier = 0.f;
const float SpotlightWipe::SmallCircleRadius = 288.f;
const float SpotlightWipe::EaseDuration = 1.8f;
const float SpotlightWipe::EaseOpenPercent = 0.2f;
const float SpotlightWipe::EaseClosePercent = 0.2f;
System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> SpotlightWipe::vertexBuffer;

SpotlightWipe::__StaticConstructor__ SpotlightWipe::s_constructor__;

SpotlightWipe::SpotlightWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete), Linear(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Duration = 1.8f;
    SpotlightWipe::Modifier = 0.f;
    if (wipeIn)
    {
        this->sfx = Audio::Play(u"event:/game/general/spotlight_intro");
        return;
    }
    this->sfx = Audio::Play(u"event:/game/general/spotlight_outro");
}

void SpotlightWipe::Cancel()
{
    if (this->sfx != nullptr)
    {
        this->sfx->stop(FMOD::Studio::STOP_MODE::IMMEDIATE);
        this->sfx->release();
        this->sfx.reset();
    }
    Celeste::ScreenWipe::Cancel();
}

void SpotlightWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    float num = this->WipeIn ? this->Percent : (1.f - this->Percent);
    Microsoft::Xna::Framework::Vector2 focusPoint = SpotlightWipe::FocusPoint;
    if (SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode)
    {
        focusPoint.X = 320.f - focusPoint.X;
    }
    focusPoint.X *= 6.f;
    focusPoint.Y *= 6.f;
    float num2 = 288.f + SpotlightWipe::Modifier;
    float radius;
    if (!this->Linear)
    {
        if (num < 0.2f)
        {
            radius = Ease::CubeInOut(num / 0.2f) * num2;
        }
        else if (num < 0.8f)
        {
            radius = num2;
        }
        else
        {
            radius = num2 + (num - 0.8f) / 0.2f * (1920.f - num2);
        }
    }
    else
    {
        radius = Ease::CubeInOut(num) * 1920.f;
    }
    SpotlightWipe::DrawSpotlight(focusPoint, radius, ScreenWipe::WipeColor);
}

void SpotlightWipe::DrawSpotlight(Microsoft::Xna::Framework::Vector2 position, float radius, Microsoft::Xna::Framework::Color color)
{
    Microsoft::Xna::Framework::Vector2 value(1.f, 0.f);
    for (int32_t i = 0; i < SpotlightWipe::vertexBuffer->get_Length(); i += 12)
    {
        Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(((float)i + 12.f) / (float)SpotlightWipe::vertexBuffer->get_Length() * 6.2831855f, 1.f);
        SpotlightWipe::vertexBuffer[i].Position = Microsoft::Xna::Framework::Vector3(position + value * 5000.f, 0.f);
        SpotlightWipe::vertexBuffer[i].Color = color;
        SpotlightWipe::vertexBuffer[i + 1].Position = Microsoft::Xna::Framework::Vector3(position + value * radius, 0.f);
        SpotlightWipe::vertexBuffer[i + 1].Color = color;
        SpotlightWipe::vertexBuffer[i + 2].Position = Microsoft::Xna::Framework::Vector3(position + vector * radius, 0.f);
        SpotlightWipe::vertexBuffer[i + 2].Color = color;
        SpotlightWipe::vertexBuffer[i + 3].Position = Microsoft::Xna::Framework::Vector3(position + value * 5000.f, 0.f);
        SpotlightWipe::vertexBuffer[i + 3].Color = color;
        SpotlightWipe::vertexBuffer[i + 4].Position = Microsoft::Xna::Framework::Vector3(position + vector * 5000.f, 0.f);
        SpotlightWipe::vertexBuffer[i + 4].Color = color;
        SpotlightWipe::vertexBuffer[i + 5].Position = Microsoft::Xna::Framework::Vector3(position + vector * radius, 0.f);
        SpotlightWipe::vertexBuffer[i + 5].Color = color;
        SpotlightWipe::vertexBuffer[i + 6].Position = Microsoft::Xna::Framework::Vector3(position + value * radius, 0.f);
        SpotlightWipe::vertexBuffer[i + 6].Color = color;
        SpotlightWipe::vertexBuffer[i + 7].Position = Microsoft::Xna::Framework::Vector3(position + value * (radius - 2.f), 0.f);
        SpotlightWipe::vertexBuffer[i + 7].Color = Microsoft::Xna::Framework::Color::get_Transparent();
        SpotlightWipe::vertexBuffer[i + 8].Position = Microsoft::Xna::Framework::Vector3(position + vector * (radius - 2.f), 0.f);
        SpotlightWipe::vertexBuffer[i + 8].Color = Microsoft::Xna::Framework::Color::get_Transparent();
        SpotlightWipe::vertexBuffer[i + 9].Position = Microsoft::Xna::Framework::Vector3(position + value * radius, 0.f);
        SpotlightWipe::vertexBuffer[i + 9].Color = color;
        SpotlightWipe::vertexBuffer[i + 10].Position = Microsoft::Xna::Framework::Vector3(position + vector * radius, 0.f);
        SpotlightWipe::vertexBuffer[i + 10].Color = color;
        SpotlightWipe::vertexBuffer[i + 11].Position = Microsoft::Xna::Framework::Vector3(position + vector * (radius - 2.f), 0.f);
        SpotlightWipe::vertexBuffer[i + 11].Color = Microsoft::Xna::Framework::Color::get_Transparent();
        value = vector;
    }
    ScreenWipe::DrawPrimitives(SpotlightWipe::vertexBuffer);
}

SpotlightWipe::__StaticConstructor__::__StaticConstructor__()
{
    vertexBuffer = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(768);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SpotlightWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    ScreenWipe::GetSharedMembers(result);
    
    result.Add("Celeste::SpotlightWipe::sfx", this->sfx);
}
#endif

} // namespace Celeste
