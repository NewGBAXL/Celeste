#include "DropWipe.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>

#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(873071871u, ::Celeste::DropWipe, ThisTypeBaseTypesInfo);

const int32_t DropWipe::columns = 10;

DropWipe::DropWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->color = ScreenWipe::WipeColor;
    this->meetings = System::MakeArray<float>(10, 0.0f);
    for (int32_t i = 0; i < 10; i++)
    {
        this->meetings[i] = 0.05f + Calc::NextFloat(Calc::Random) * 0.9f;
    }
}

void DropWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    float num = this->WipeIn ? (1.f - this->Percent) : this->Percent;
    float num2 = 192.f;
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, nullptr, nullptr, nullptr, Engine::ScreenMatrix);
    if (num >= 0.995f)
    {
        Draw::Rect(-10.f, -10.f, (float)(Engine::get_Width() + 20), (float)(Engine::get_Height() + 20), this->color);
    }
    else
    {
        for (int32_t i = 0; i < 10; i++)
        {
            float num3 = (float)i / 10.f;
            float num4 = (this->WipeIn ? (1.f - num3) : num3) * 0.3f;
            if (num > num4)
            {
                float num5 = Ease::CubeIn(System::Math::Min(1.f, (num - num4) / 0.7f));
                float num6 = 1080.f * this->meetings[i] * num5;
                float num7 = 1080.f * (1.f - this->meetings[i]) * num5;
                Draw::Rect((float)i * num2 - 1.f, -10.f, num2 + 2.f, num6 + 10.f, this->color);
                Draw::Rect((float)i * num2 - 1.f, 1080.f - num7, num2 + 2.f, num7 + 10.f, this->color);
            }
        }
    }
    Draw::get_SpriteBatch()->End();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DropWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    ScreenWipe::GetSharedMembers(result);
    
    result.Add("Celeste::DropWipe::meetings", this->meetings);
    result.Add("Celeste::DropWipe::color", this->color);
}
#endif

} // namespace Celeste
