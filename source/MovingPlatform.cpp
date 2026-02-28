#include "MovingPlatform.h"

#include <system/scope_guard.h>
#include <functional>

#include "SoundSource.h"
#include "Session.h"
#include "Platform.h"
#include "MovingPlatformLine.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LightOcclude.h"
#include "Level.h"
#include "GFX.h"
#include "EntityData.h"
#include "AreaKey.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1682967946u, ::Celeste::MovingPlatform, ThisTypeBaseTypesInfo);

void MovingPlatform::_anonymous_method_0(System::SharedPtr<MovingPlatform> self, System::SharedPtr<Monocle::Tween> t)
{
    Celeste::Platform::MoveTo(Microsoft::Xna::Framework::Vector2::Lerp(this->start, this->end, t->get_Eased()) + Microsoft::Xna::Framework::Vector2::get_UnitY() * this->addY);
}

void MovingPlatform::_anonymous_method_1(System::SharedPtr<MovingPlatform> self, System::SharedPtr<Monocle::Tween> t)
{
    if (this->lastSfx == u"event:/game/03_resort/platform_horiz_left")
    {
        this->sfx->Play(this->lastSfx = u"event:/game/03_resort/platform_horiz_right", nullptr, 0.f);
        return;
    }
    this->sfx->Play(this->lastSfx = u"event:/game/03_resort/platform_horiz_left", nullptr, 0.f);
}

MovingPlatform::MovingPlatform(Microsoft::Xna::Framework::Vector2 position, int32_t width, Microsoft::Xna::Framework::Vector2 node)
    : JumpThru(position, width, false), addY(0), sinkTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->start = this->Position;
    this->end = node;
    Monocle::Entity::Add(this->sfx = System::MakeObject<SoundSource>());
    this->SurfaceSoundIndex = 5;
    this->lastSfx = ((System::Math::Sign(this->start.X - this->end.X) > 0 || System::Math::Sign(this->start.Y - this->end.Y) > 0) ? System::String(u"event:/game/03_resort/platform_horiz_left") : System::String(u"event:/game/03_resort/platform_horiz_right"));
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::YoyoLooping, Ease::SineInOut, 2.f, false);
    tween->OnUpdate = std::bind(&MovingPlatform::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    tween->OnStart = std::bind(&MovingPlatform::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(tween);
    tween->Start(false);
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(0.2f));
}

MovingPlatform::MovingPlatform(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : MovingPlatform(data->Position + offset, data->Width, data->Nodes[0] + offset)
{
}

void MovingPlatform::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<Session> session = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session;
    System::SharedPtr<MTexture> mtexture;
    if (session->Area.ID == 7 && session->Level.StartsWith(u"e-"))
    {
        mtexture = GFX::Game->idx_get(System::String(u"objects/woodPlatform/") + AreaData::Get(4)->WoodPlatform);
    }
    else
    {
        mtexture = GFX::Game->idx_get(System::String(u"objects/woodPlatform/") + AreaData::Get(scene)->WoodPlatform);
    }
    this->textures = System::MakeArray<System::SharedPtr<Monocle::MTexture>>(mtexture->get_Width() / 8);
    for (int32_t i = 0; i < this->textures->get_Length(); i++)
    {
        this->textures[i] = mtexture->GetSubtexture(i * 8, 0, 8, 8, nullptr);
    }
    Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2(Celeste::JumpThru::get_Width(), Celeste::JumpThru::get_Height() + 4.f) / 2.f;
    scene->Add(System::MakeObject<MovingPlatformLine>(this->start + value, this->end + value));
}

void MovingPlatform::Render()
{
    this->textures[0]->Draw(this->Position);
    int32_t num = 8;
    while ((float)num < Celeste::JumpThru::get_Width() - 8.f)
    {
        this->textures[1]->Draw(this->Position + Microsoft::Xna::Framework::Vector2((float)num, 0.f));
        num += 8;
    }
    this->textures[3]->Draw(this->Position + Microsoft::Xna::Framework::Vector2(Celeste::JumpThru::get_Width() - 8.f, 0.f));
    this->textures[2]->Draw(this->Position + Microsoft::Xna::Framework::Vector2(Celeste::JumpThru::get_Width() / 2.f - 4.f, 0.f));
}

void MovingPlatform::OnStaticMoverTrigger(System::SharedPtr<StaticMover> sm)
{
    this->sinkTimer = 0.4f;
}

void MovingPlatform::Update()
{
    Celeste::Platform::Update();
    if (Celeste::JumpThru::HasPlayerRider())
    {
        this->sinkTimer = 0.2f;
        this->addY = Calc::Approach(this->addY, 3.f, 50.f * Engine::get_DeltaTime());
        return;
    }
    if (this->sinkTimer > 0.f)
    {
        this->sinkTimer -= Engine::get_DeltaTime();
        this->addY = Calc::Approach(this->addY, 3.f, 50.f * Engine::get_DeltaTime());
        return;
    }
    this->addY = Calc::Approach(this->addY, 0.f, 20.f * Engine::get_DeltaTime());
}

MovingPlatform::~MovingPlatform()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MovingPlatform::GetSharedMembers(System::Object::shared_members_type& result) const
{
    JumpThru::GetSharedMembers(result);
    
    result.Add("Celeste::MovingPlatform::start", this->start);
    result.Add("Celeste::MovingPlatform::end", this->end);
    result.Add("Celeste::MovingPlatform::textures", this->textures);
    result.Add("Celeste::MovingPlatform::sfx", this->sfx);
}
#endif

} // namespace Celeste
