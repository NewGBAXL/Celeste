#include "WaterFall.h"

#include <system/scope_guard.h>

#include "Water.h"
#include "Tags.h"
#include "SoundSource.h"
#include "Solid.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "EntityData.h"
#include "DisplacementRenderHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2873398921u, ::Celeste::WaterFall, ThisTypeBaseTypesInfo);

WaterFall::WaterFall(Microsoft::Xna::Framework::Vector2 position) : Entity(position), height(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-9999);
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
}

WaterFall::WaterFall(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : WaterFall(data->Position + offset)
{
}

void WaterFall::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    bool flag = false;
    this->height = 8.f;
    while (Monocle::Entity::get_Y() + this->height < (float)level->get_Bounds().get_Bottom() && (this->water = Monocle::Entity::get_Scene()->CollideFirst<System::SharedPtr<Water> >(Microsoft::Xna::Framework::Rectangle((int32_t)Monocle::Entity::get_X(), (int32_t)(Monocle::Entity::get_Y() + this->height), 8, 8))) == nullptr && ((this->solid = Monocle::Entity::get_Scene()->CollideFirst<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)Monocle::Entity::get_X(), (int32_t)(Monocle::Entity::get_Y() + this->height), 8, 8))) == nullptr || !this->solid->BlockWaterfalls))
    {
        this->height += 8.f;
        this->solid.reset();
    }
    if (this->water != nullptr && !Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)Monocle::Entity::get_X(), (int32_t)(Monocle::Entity::get_Y() + this->height), 8, 16)))
    {
        flag = true;
    }
    Monocle::Entity::Add(this->loopingSfx = System::MakeObject<SoundSource>());
    this->loopingSfx->Play(u"event:/env/local/waterfall_small_main", nullptr, 0.f);
    Monocle::Entity::Add(this->enteringSfx = System::MakeObject<SoundSource>());
    this->enteringSfx->Play(flag ? System::String(u"event:/env/local/waterfall_small_in_deep") : System::String(u"event:/env/local/waterfall_small_in_shallow"), nullptr, 0.f);
    this->enteringSfx->Position.Y = this->height;
    Monocle::Entity::Add(System::MakeObject<DisplacementRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&WaterFall::RenderDisplacement, this))));
}

void WaterFall::Update()
{
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
    this->loopingSfx->Position.Y = Calc::Clamp(position.Y + 90.f, Monocle::Entity::get_Y(), this->height);
    if (this->water != nullptr && Monocle::Entity::get_Scene()->OnInterval(0.3f))
    {
        this->water->TopSurface->DoRipple(Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_X() + 4.f, this->water->get_Y()), 0.75f);
    }
    if (this->water != nullptr || this->solid != nullptr)
    {
        Microsoft::Xna::Framework::Vector2 position2(Monocle::Entity::get_X() + 4.f, Monocle::Entity::get_Y() + this->height + 2.f);
        (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->ParticlesFG->Emit(Water::P_Splash, 1, position2, Microsoft::Xna::Framework::Vector2(8.f, 2.f), Calc::Angle(Microsoft::Xna::Framework::Vector2(0.f, -1.f)));
    }
    Monocle::Entity::Update();
}

void WaterFall::RenderDisplacement()
{
    Draw::Rect(Monocle::Entity::get_X(), Monocle::Entity::get_Y(), 8.f, this->height, Microsoft::Xna::Framework::Color(0.5f, 0.5f, 0.8f, 1.f));
}

void WaterFall::Render()
{
    if (this->water == nullptr || this->water->TopSurface == nullptr)
    {
        Draw::Rect(Monocle::Entity::get_X() + 1.f, Monocle::Entity::get_Y(), 6.f, this->height, Water::FillColor);
        Draw::Rect(Monocle::Entity::get_X() - 1.f, Monocle::Entity::get_Y(), 2.f, this->height, Water::SurfaceColor);
        Draw::Rect(Monocle::Entity::get_X() + 7.f, Monocle::Entity::get_Y(), 2.f, this->height, Water::SurfaceColor);
        return;
    }
    System::SharedPtr<Water::Surface> topSurface = this->water->TopSurface;
    float num = this->height + this->water->TopSurface->Position.Y - this->water->get_Y();
    for (int32_t i = 0; i < 6; i++)
    {
        Draw::Rect(Monocle::Entity::get_X() + (float)i + 1.f, Monocle::Entity::get_Y(), 1.f, num - topSurface->GetSurfaceHeight(Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_X() + 1.f + (float)i, this->water->get_Y())), Water::FillColor);
    }
    Draw::Rect(Monocle::Entity::get_X() - 1.f, Monocle::Entity::get_Y(), 2.f, num - topSurface->GetSurfaceHeight(Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_X(), this->water->get_Y())), Water::SurfaceColor);
    Draw::Rect(Monocle::Entity::get_X() + 7.f, Monocle::Entity::get_Y(), 2.f, num - topSurface->GetSurfaceHeight(Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_X() + 8.f, this->water->get_Y())), Water::SurfaceColor);
}

WaterFall::~WaterFall()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaterFall::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::WaterFall::water", this->water);
    result.Add("Celeste::WaterFall::solid", this->solid);
    result.Add("Celeste::WaterFall::loopingSfx", this->loopingSfx);
    result.Add("Celeste::WaterFall::enteringSfx", this->enteringSfx);
}
#endif

} // namespace Celeste
