#include "Payphone.h"

#include <system/scope_guard.h>

#include "VertexLight.h"
#include "SoundSource.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "BloomPoint.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2544273679u, ::Celeste::Payphone, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Payphone::P_Snow;
System::SharedPtr<Monocle::ParticleType> Payphone::P_SnowB;

Payphone::Payphone(Microsoft::Xna::Framework::Vector2 pos) : Entity(pos), Broken(false), lightFlickerTimer(0)
    , lightFlickerFor(0.1f), lastFrame(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(1);
    Monocle::Entity::Add(this->Sprite = GFX::SpriteBank->Create(u"payphone"));
    this->Sprite->Play(u"idle", false, false);
    Monocle::Entity::Add(this->Blink = System::MakeObject<Image>(GFX::Game->idx_get(u"cutscenes/payphone/blink")));
    this->Blink->Origin = this->Sprite->Origin;
    this->Blink->Visible = false;
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2(-6.f, -45.f), Microsoft::Xna::Framework::Color::get_White(), 1.f, 8, 96));
    this->light->Spotlight = true;
    this->light->SpotlightDirection = Calc::Angle(Microsoft::Xna::Framework::Vector2(0.f, 1.f));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(Microsoft::Xna::Framework::Vector2(-6.f, -45.f), 0.8f, 8.f));
    Monocle::Entity::Add(this->buzzSfx = System::MakeObject<SoundSource>());
    this->buzzSfx->Play(u"event:/env/local/02_old_site/phone_lamp", nullptr, 0.f);
    this->buzzSfx->Param(u"on", 1.f);
}

void Payphone::Update()
{
    Monocle::Entity::Update();
    if (!this->Broken)
    {
        this->lightFlickerTimer -= Engine::get_DeltaTime();
        if (this->lightFlickerTimer <= 0.f)
        {
            if (Monocle::Entity::get_Scene()->OnInterval(0.025f))
            {
                bool flag = Calc::NextFloat(Calc::Random) > 0.5f;
                this->light->Visible = flag;
                this->bloom->Visible = flag;
                this->Blink->Visible = !flag;
                this->buzzSfx->Param(u"on", (float)(flag ? 1 : 0));
            }
            if (this->lightFlickerTimer < -this->lightFlickerFor)
            {
                this->lightFlickerTimer = Calc::Choose(Calc::Random, 0.4f, 0.6f, 0.8f, 1.f);
                this->lightFlickerFor = Calc::Choose(Calc::Random, 0.1f, 0.2f, 0.05f);
                this->light->Visible = true;
                this->bloom->Visible = true;
                this->Blink->Visible = false;
                this->buzzSfx->Param(u"on", 1.f);
            }
        }
    }
    else
    {
        this->Blink->Visible = (this->bloom->Visible = (this->light->Visible = false));
        this->buzzSfx->Param(u"on", 0.f);
    }
    if (this->Sprite->get_CurrentAnimationID() == u"eat" && this->Sprite->get_CurrentAnimationFrame() == 5 && this->lastFrame != this->Sprite->get_CurrentAnimationFrame())
    {
        System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
        level->ParticlesFG->Emit(Payphone::P_Snow, 10, level->Camera->Position + Microsoft::Xna::Framework::Vector2(236.f, 152.f), Microsoft::Xna::Framework::Vector2(10.f, 0.f));
        level->ParticlesFG->Emit(Payphone::P_SnowB, 8, level->Camera->Position + Microsoft::Xna::Framework::Vector2(236.f, 152.f), Microsoft::Xna::Framework::Vector2(6.f, 0.f));
        level->DirectionalShake(Microsoft::Xna::Framework::Vector2::get_UnitY(), 0.3f);
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    }
    if (this->Sprite->get_CurrentAnimationID() == u"eat" && this->Sprite->get_CurrentAnimationFrame() == this->Sprite->get_CurrentAnimationTotalFrames() - 5 && this->lastFrame != this->Sprite->get_CurrentAnimationFrame())
    {
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    }
    this->lastFrame = this->Sprite->get_CurrentAnimationFrame();
}

Payphone::~Payphone()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Payphone::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Payphone::Sprite", this->Sprite);
    result.Add("Celeste::Payphone::Blink", this->Blink);
    result.Add("Celeste::Payphone::light", this->light);
    result.Add("Celeste::Payphone::bloom", this->bloom);
    result.Add("Celeste::Payphone::buzzSfx", this->buzzSfx);
}
#endif

} // namespace Celeste
