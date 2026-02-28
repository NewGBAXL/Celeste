#include "SinkingPlatform.h"

#include <system/scope_guard.h>

#include "SoundSource.h"
#include "SinkingPlatformLine.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Shaker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LightOcclude.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1139568057u, ::Celeste::SinkingPlatform, ThisTypeBaseTypesInfo);

SinkingPlatform::SinkingPlatform(Microsoft::Xna::Framework::Vector2 position, int32_t width)
    : JumpThru(position, width, false), speed(0), startY(0), riseTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->startY = Celeste::JumpThru::get_Y();
    Celeste::JumpThru::set_Depth(1);
    this->SurfaceSoundIndex = 15;
    Monocle::Entity::Add(this->shaker = System::MakeObject<Shaker>(false, static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(nullptr)));
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(0.2f));
    Monocle::Entity::Add(this->downSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add(this->upSfx = System::MakeObject<SoundSource>());
}

SinkingPlatform::SinkingPlatform(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : SinkingPlatform(data->Position + offset, data->Width)
{
}

void SinkingPlatform::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(System::String(u"objects/woodPlatform/") + AreaData::Get(scene)->WoodPlatform);
    this->textures = System::MakeArray<System::SharedPtr<Monocle::MTexture>>(mtexture->get_Width() / 8);
    for (int32_t i = 0; i < this->textures->get_Length(); i++)
    {
        this->textures[i] = mtexture->GetSubtexture(i * 8, 0, 8, 8, nullptr);
    }
    scene->Add(System::MakeObject<SinkingPlatformLine>(this->Position + Microsoft::Xna::Framework::Vector2(Celeste::JumpThru::get_Width() / 2.f, Celeste::JumpThru::get_Height() / 2.f)));
}

void SinkingPlatform::Render()
{
    Microsoft::Xna::Framework::Vector2 value = this->shaker->Value;
    this->textures[0]->Draw(this->Position + value);
    int32_t num = 8;
    while ((float)num < Celeste::JumpThru::get_Width() - 8.f)
    {
        this->textures[1]->Draw(this->Position + value + Microsoft::Xna::Framework::Vector2((float)num, 0.f));
        num += 8;
    }
    this->textures[3]->Draw(this->Position + value + Microsoft::Xna::Framework::Vector2(Celeste::JumpThru::get_Width() - 8.f, 0.f));
    this->textures[2]->Draw(this->Position + value + Microsoft::Xna::Framework::Vector2(Celeste::JumpThru::get_Width() / 2.f - 4.f, 0.f));
}

void SinkingPlatform::Update()
{
    Celeste::Platform::Update();
    System::SharedPtr<Player> playerRider = Celeste::JumpThru::GetPlayerRider();
    if (playerRider != nullptr)
    {
        if (this->riseTimer <= 0.f)
        {
            if (Celeste::JumpThru::get_ExactPosition().Y <= this->startY)
            {
                Audio::Play(u"event:/game/03_resort/platform_vert_start", this->Position);
            }
            this->shaker->ShakeFor(0.15f, false);
        }
        this->riseTimer = 0.1f;
        this->speed = Calc::Approach(this->speed, playerRider->get_Ducking() ? 60.f : 30.f, 400.f * Engine::get_DeltaTime());
    }
    else if (this->riseTimer > 0.f)
    {
        this->riseTimer -= Engine::get_DeltaTime();
        this->speed = Calc::Approach(this->speed, 45.f, 600.f * Engine::get_DeltaTime());
    }
    else
    {
        this->speed = Calc::Approach(this->speed, -50.f, 400.f * Engine::get_DeltaTime());
    }
    if (this->speed > 0.f)
    {
        if (!this->downSfx->get_Playing())
        {
            this->downSfx->Play(u"event:/game/03_resort/platform_vert_down_loop", nullptr, 0.f);
        }
        this->downSfx->Param(u"ducking", (float)((playerRider != nullptr && playerRider->get_Ducking()) ? 1 : 0));
        if (this->upSfx->get_Playing())
        {
            this->upSfx->Stop(true);
        }
        Celeste::Platform::MoveV(this->speed * Engine::get_DeltaTime());
        return;
    }
    if (this->speed < 0.f && Celeste::JumpThru::get_ExactPosition().Y > this->startY)
    {
        if (!this->upSfx->get_Playing())
        {
            this->upSfx->Play(u"event:/game/03_resort/platform_vert_up_loop", nullptr, 0.f);
        }
        if (this->downSfx->get_Playing())
        {
            this->downSfx->Stop(true);
        }
        Celeste::Platform::MoveTowardsY(this->startY, -this->speed * Engine::get_DeltaTime());
        if (Celeste::JumpThru::get_ExactPosition().Y <= this->startY)
        {
            this->upSfx->Stop(true);
            Audio::Play(u"event:/game/03_resort/platform_vert_end", this->Position);
            this->shaker->ShakeFor(0.1f, false);
        }
    }
}

SinkingPlatform::~SinkingPlatform()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SinkingPlatform::GetSharedMembers(System::Object::shared_members_type& result) const
{
    JumpThru::GetSharedMembers(result);
    
    result.Add("Celeste::SinkingPlatform::textures", this->textures);
    result.Add("Celeste::SinkingPlatform::shaker", this->shaker);
    result.Add("Celeste::SinkingPlatform::downSfx", this->downSfx);
    result.Add("Celeste::SinkingPlatform::upSfx", this->upSfx);
}
#endif

} // namespace Celeste
