#include "BigWaterfall.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "Water.h"
#include "TransitionListener.h"
#include "Tags.h"
#include "SoundSource.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "EntityData.h"
#include "DisplacementRenderHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(833725499u, ::Celeste::BigWaterfall, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 BigWaterfall::get_RenderPosition()
{
    return this->RenderPositionAtCamera((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position + Microsoft::Xna::Framework::Vector2(160.f, 90.f));
}

void BigWaterfall::_anonymous_method_0(System::SharedPtr<BigWaterfall> self, float f)
{
    this->fade = f;
}

void BigWaterfall::_anonymous_method_1(System::SharedPtr<BigWaterfall> self, float f)
{
    this->fade = 1.f - f;
}

BigWaterfall::BigWaterfall(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), layer(((Celeste::BigWaterfall::Layers)0)), width(0), height(0), parallax(0)
    , lines(System::MakeObject<System::Collections::Generic::List<float>>()), sine(0), fade(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    this->layer = data->Enum<BigWaterfall::Layers>(u"layer", Celeste::BigWaterfall::Layers::BG);
    this->width = (float)data->Width;
    this->height = (float)data->Height;
    if (this->layer == Celeste::BigWaterfall::Layers::FG)
    {
        Monocle::Entity::set_Depth(-49900);
        this->parallax = 0.1f + Calc::NextFloat(Calc::Random) * 0.2f;
        this->surfaceColor = Water::SurfaceColor;
        this->fillColor = Water::FillColor;
        Monocle::Entity::Add(System::MakeObject<DisplacementRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&BigWaterfall::RenderDisplacement, this))));
        this->lines->Add(3.f);
        this->lines->Add(this->width - 4.f);
        Monocle::Entity::Add(this->loopingSfx = System::MakeObject<SoundSource>());
        this->loopingSfx->Play(u"event:/env/local/waterfall_big_main", nullptr, 0.f);
    }
    else
    {
        Monocle::Entity::set_Depth(10010);
        this->parallax = -(0.7f + Calc::NextFloat(Calc::Random) * 0.2f);
        this->surfaceColor = Calc::HexToColor(u"89dbf0") * 0.5f;
        this->fillColor = Calc::HexToColor(u"29a7ea") * 0.3f;
        this->lines->Add(6.f);
        this->lines->Add(this->width - 7.f);
    }
    this->fade = 1.f;
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<TransitionListener>(); tmp_0->OnIn = std::bind(&BigWaterfall::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1); tmp_0->OnOut = std::bind(&BigWaterfall::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1); return tmp_0; }());
    if (this->width > 16.f)
    {
        int32_t num = Calc::Random->Next((int32_t)(this->width / 16.f));
        for (int32_t i = 0; i < num; i++)
        {
            this->lines->Add(8.f + Calc::NextFloat(Calc::Random, this->width - 16.f));
        }
    }
}

void BigWaterfall::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if ((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_Transitioning())
    {
        this->fade = 0.f;
    }
}

Microsoft::Xna::Framework::Vector2 BigWaterfall::RenderPositionAtCamera(Microsoft::Xna::Framework::Vector2 camera)
{
    Microsoft::Xna::Framework::Vector2 value = this->Position + Microsoft::Xna::Framework::Vector2(this->width, this->height) / 2.f - camera;
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::get_Zero();
    if (this->layer == Celeste::BigWaterfall::Layers::BG)
    {
        vector -= value * 0.6f;
    }
    else if (this->layer == Celeste::BigWaterfall::Layers::FG)
    {
        vector += value * 0.2f;
    }
    return this->Position + vector;
}

void BigWaterfall::RenderDisplacement()
{
    Draw::Rect(this->get_RenderPosition().X, Monocle::Entity::get_Y(), this->width, this->height, Microsoft::Xna::Framework::Color(0.5f, 0.5f, 1.f, 1.f));
}

void BigWaterfall::Update()
{
    this->sine += Engine::get_DeltaTime();
    if (this->loopingSfx != nullptr)
    {
        Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
        this->loopingSfx->Position = Microsoft::Xna::Framework::Vector2(this->get_RenderPosition().X - Monocle::Entity::get_X(), Calc::Clamp(position.Y + 90.f, Monocle::Entity::get_Y(), this->height) - Monocle::Entity::get_Y());
    }
    Monocle::Entity::Update();
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
void BigWaterfall::Render()
{
    float x = this->get_RenderPosition().X;
    Microsoft::Xna::Framework::Color color = this->fillColor * this->fade;
    Microsoft::Xna::Framework::Color color2 = this->surfaceColor * this->fade;
    Draw::Rect(x, Monocle::Entity::get_Y(), this->width, this->height, color);
    if (this->layer == Celeste::BigWaterfall::Layers::FG)
    {
        Draw::Rect(x - 1.f, Monocle::Entity::get_Y(), 3.f, this->height, color2);
        Draw::Rect(x + this->width - 2.f, Monocle::Entity::get_Y(), 3.f, this->height, color2);
        {
            System::SharedPtr<System::Collections::Generic::List<float>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<float>::Enumerator>(this->lines->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    float num = enumerator->get_Current();
                    Draw::Rect(x + num, Monocle::Entity::get_Y(), 1.f, this->height, color2);
                }
                return;
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
    }
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
    int32_t num2 = 3;
    float num3 = System::Math::Max(Monocle::Entity::get_Y(), (float)System::Math::Floor((double)(position.Y / (float)num2)) * (float)num2);
    float num4 = System::Math::Min(Monocle::Entity::get_Y() + this->height, position.Y + 180.f);
    for (float num5 = num3; num5 < num4; num5 += (float)num2)
    {
        int32_t num6 = (int32_t)(System::Math::Sin((double)(num5 / 6.f - this->sine * 8.f)) * 2.0);
        Draw::Rect(x, num5, (float)(4 + num6), (float)num2, color2);
        Draw::Rect(x + this->width - 4.f + (float)num6, num5, (float)(4 - num6), (float)num2, color2);
        
        {
            auto num7_enumerator = (this->lines)->GetEnumerator();
            while (num7_enumerator->MoveNext())
            {
                auto&& num7 = num7_enumerator->get_Current();
                
                Draw::Rect(x + (float)num6 + num7, num5, 1.f, (float)num2, color2);
            }
        }
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

BigWaterfall::~BigWaterfall()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BigWaterfall::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::BigWaterfall::layer", this->layer);
    result.Add("Celeste::BigWaterfall::lines", this->lines);
    result.Add("Celeste::BigWaterfall::surfaceColor", this->surfaceColor);
    result.Add("Celeste::BigWaterfall::fillColor", this->fillColor);
    result.Add("Celeste::BigWaterfall::loopingSfx", this->loopingSfx);
}
#endif

} // namespace Celeste
