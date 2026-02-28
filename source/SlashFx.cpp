#include "SlashFx.h"

#include <system/scope_guard.h>
#include <functional>

#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2944804390u, ::Celeste::SlashFx, ThisTypeBaseTypesInfo);

void SlashFx::_anonymous_method_0(System::SharedPtr<SlashFx> self, System::String anim)
{
    Monocle::Entity::RemoveSelf();
}

SlashFx::SlashFx()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->Sprite = System::MakeObject<Monocle::Sprite>(GFX::Game, u"effects/slash/"));
    this->Sprite->Add(u"play", u"", 0.1f, System::MakeArray<int32_t>({0, 1, 2, 3}));
    this->Sprite->CenterOrigin();
    this->Sprite->OnFinish = std::bind(&SlashFx::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::set_Depth(-100);
}

void SlashFx::Update()
{
    this->Position += this->Direction * 8.f * Engine::get_DeltaTime();
    Monocle::Entity::Update();
}

System::SharedPtr<SlashFx> SlashFx::Burst(Microsoft::Xna::Framework::Vector2 position, float direction)
{
    System::SharedPtr<Monocle::Scene> scene = Engine::get_Scene();
    System::SharedPtr<SlashFx> slashFx = Engine::get_Pooler()->Create<System::SharedPtr<SlashFx> >();
    scene->Add(slashFx);
    slashFx->Position = position;
    slashFx->Direction = Calc::AngleToVector(direction, 1.f);
    slashFx->Sprite->Play(u"play", true, false);
    slashFx->Sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One();
    slashFx->Sprite->Rotation = 0.f;
    if (System::Math::Abs(direction - 3.1415927f) > 0.01f)
    {
        slashFx->Sprite->Rotation = direction;
    }
    slashFx->Visible = (slashFx->Active = true);
    return slashFx;
}

SlashFx::~SlashFx()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SlashFx::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SlashFx::Sprite", this->Sprite);
    result.Add("Celeste::SlashFx::Direction", this->Direction);
}
#endif

} // namespace Celeste
