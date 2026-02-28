#include "TemplePortalTorch.h"

#include <system/scope_guard.h>

#include "VertexLight.h"
#include "SoundSource.h"
#include "Monocle/Sprite.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "BloomPoint.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1166096218u, ::Celeste::TemplePortalTorch, ThisTypeBaseTypesInfo);

TemplePortalTorch::TemplePortalTorch(Microsoft::Xna::Framework::Vector2 pos) : Entity(pos)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = System::MakeObject<Sprite>(GFX::Game, u"objects/temple/portal/portaltorch"));
    this->sprite->AddLoop(u"idle", u"", 0.f, System::MakeArray<int32_t>(1, 0));
    this->sprite->AddLoop(u"lit", u"", 0.08f, System::MakeArray<int32_t>({1, 2, 3, 4, 5, 6}));
    this->sprite->Play(u"idle", false, false);
    this->sprite->Origin = Microsoft::Xna::Framework::Vector2(32.f, 64.f);
    Monocle::Entity::set_Depth(8999);
}

void TemplePortalTorch::Light(int32_t count /* = 0*/)
{
    this->sprite->Play(u"lit", false, false);
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(1.f, 16.f));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_LightSeaGreen(), 0.f, 32, 128));
    Audio::Play((count == 0) ? System::String(u"event:/game/05_mirror_temple/mainmirror_torch_lit_1") : System::String(u"event:/game/05_mirror_temple/mainmirror_torch_lit_2"), this->Position);
    Monocle::Entity::Add(this->loopSfx = System::MakeObject<SoundSource>());
    this->loopSfx->Play(u"event:/game/05_mirror_temple/mainmirror_torch_loop", nullptr, 0.f);
}

void TemplePortalTorch::Update()
{
    Monocle::Entity::Update();
    if (this->bloom != nullptr && this->bloom->Alpha > 0.5f)
    {
        this->bloom->Alpha -= Engine::get_DeltaTime();
    }
    if (this->light != nullptr && this->light->Alpha < 1.f)
    {
        this->light->Alpha = Calc::Approach(this->light->Alpha, 1.f, Engine::get_DeltaTime());
    }
}

TemplePortalTorch::~TemplePortalTorch()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TemplePortalTorch::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TemplePortalTorch::sprite", this->sprite);
    result.Add("Celeste::TemplePortalTorch::light", this->light);
    result.Add("Celeste::TemplePortalTorch::bloom", this->bloom);
    result.Add("Celeste::TemplePortalTorch::loopSfx", this->loopSfx);
}
#endif

} // namespace Celeste
