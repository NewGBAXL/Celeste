#include "Bonfire.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "VertexLight.h"
#include "Tags.h"
#include "SoundSource.h"
#include "Monocle/Wiggler.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "BloomPoint.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3489908462u, ::Celeste::Bonfire, ThisTypeBaseTypesInfo);

void Bonfire::_anonymous_method_0(System::SharedPtr<Bonfire> self, float f)
{
    this->light->Alpha = (this->bloom->Alpha = System::Math::Min(1.f, this->brightness + f * 0.25f) * this->multiplier);
}

Bonfire::Bonfire(Microsoft::Xna::Framework::Vector2 position, Bonfire::Mode mode) : Activated(false)
    , mode(((Celeste::Bonfire::Mode)0)), brightness(0), multiplier(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Depth(-5);
    Monocle::Entity::Add(this->loopSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"campfire"));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2(0.f, -6.f), Microsoft::Xna::Framework::Color::get_PaleVioletRed(), 1.f, 32, 64));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(Microsoft::Xna::Framework::Vector2(0.f, -6.f), 1.f, 32.f));
    Monocle::Entity::Add(this->wiggle = Wiggler::Create(0.2f, 4.f, static_cast<System::Action<float>>(std::bind(&Bonfire::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    this->Position = position;
    this->mode = mode;
}

Bonfire::Bonfire(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Bonfire(data->Position + offset, data->Enum<Bonfire::Mode>(u"mode", Celeste::Bonfire::Mode::Unlit))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Bonfire::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->SetMode(this->mode);
}

void Bonfire::SetMode(Bonfire::Mode mode)
{
    this->mode = mode;
    switch (mode)
    {
        default: 
            this->sprite->Play(u"idle", false, false);
            this->bloom->Alpha = (this->light->Alpha = (this->brightness = 0.f));
            break;
        
        case Celeste::Bonfire::Mode::Lit:
            if (this->Activated)
            {
                Audio::Play(u"event:/env/local/campfire_start", this->Position);
                this->loopSfx->Play(u"event:/env/local/campfire_loop", nullptr, 0.f);
                this->sprite->Play(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->Dreaming ? System::String(u"startDream") : System::String(u"start"), false, false);
            }
            else
            {
                this->loopSfx->Play(u"event:/env/local/campfire_loop", nullptr, 0.f);
                this->sprite->Play(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->Dreaming ? System::String(u"burnDream") : System::String(u"burn"), false, false);
            }
            break;
        
        case Celeste::Bonfire::Mode::Smoking:
            this->sprite->Play(u"smoking", false, false);
            break;
        
    }
    this->Activated = true;
}

void Bonfire::Update()
{
    if (this->mode == Celeste::Bonfire::Mode::Lit)
    {
        this->multiplier = Calc::Approach(this->multiplier, 1.f, Engine::get_DeltaTime() * 2.f);
        if (Monocle::Entity::get_Scene()->OnInterval(0.25f))
        {
            this->brightness = 0.5f + Calc::NextFloat(Calc::Random, 0.5f);
            this->wiggle->Start();
        }
    }
    Monocle::Entity::Update();
}

Bonfire::~Bonfire()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Bonfire::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Bonfire::mode", this->mode);
    result.Add("Celeste::Bonfire::sprite", this->sprite);
    result.Add("Celeste::Bonfire::light", this->light);
    result.Add("Celeste::Bonfire::bloom", this->bloom);
    result.Add("Celeste::Bonfire::wiggle", this->wiggle);
    result.Add("Celeste::Bonfire::loopSfx", this->loopSfx);
}
#endif

} // namespace Celeste
