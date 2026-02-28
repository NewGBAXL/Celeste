#include "FireBarrier.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/array.h>
#include <system/action.h>
#include <cstdint>

#include "Tags.h"
#include "SoundSource.h"
#include "Solid.h"
#include "RisingLava.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "LavaRect.h"
#include "EntityData.h"
#include "CoreModeListener.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1167358520u, ::Celeste::FireBarrier, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> FireBarrier::P_Deactivate;

FireBarrier::FireBarrier(Microsoft::Xna::Framework::Vector2 position, float width, float height) : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(width, height, 0.f, 0.f));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&FireBarrier::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(System::MakeObject<CoreModeListener>(static_cast<System::Action<Session::CoreModes>>(System::Delegate<void(Session::CoreModes)>(&FireBarrier::OnChangeMode, this))));
    Monocle::Entity::Add(this->Lava = System::MakeObject<LavaRect>(width, height, 4));
    this->Lava->SurfaceColor = RisingLava::Hot[0];
    this->Lava->EdgeColor = RisingLava::Hot[1];
    this->Lava->CenterColor = RisingLava::Hot[2];
    this->Lava->SmallWaveAmplitude = 2.f;
    this->Lava->BigWaveAmplitude = 1.f;
    this->Lava->CurveAmplitude = 1.f;
    Monocle::Entity::set_Depth(-8500);
    Monocle::Entity::Add(this->idleSfx = System::MakeObject<SoundSource>());
    this->idleSfx->Position = Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_Width(), Monocle::Entity::get_Height()) / 2.f;
}

FireBarrier::FireBarrier(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : FireBarrier(data->Position + offset, (float)data->Width, (float)data->Height)
{
}

void FireBarrier::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    scene->Add(this->solid = System::MakeObject<Solid>(this->Position + Microsoft::Xna::Framework::Vector2(2.f, 3.f), Monocle::Entity::get_Width() - 4.f, Monocle::Entity::get_Height() - 5.f, false));
    this->Collidable = (this->solid->Collidable = (static_cast<Session::CoreModes>(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CoreMode) == Celeste::Session::CoreModes::Hot));
    if (this->Collidable)
    {
        this->idleSfx->Play(u"event:/env/local/09_core/lavagate_idle", nullptr, 0.f);
    }
}

void FireBarrier::OnChangeMode(Session::CoreModes mode)
{
    this->Collidable = (this->solid->Collidable = (mode == Celeste::Session::CoreModes::Hot));
    if (!this->Collidable)
    {
        System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
        Microsoft::Xna::Framework::Vector2 center = Monocle::Entity::get_Center();
        int32_t num = 0;
        while ((float)num < Monocle::Entity::get_Width())
        {
            int32_t num2 = 0;
            while ((float)num2 < Monocle::Entity::get_Height())
            {
                Microsoft::Xna::Framework::Vector2 vector = this->Position + Microsoft::Xna::Framework::Vector2((float)(num + 2), (float)(num2 + 2)) + Calc::Range(Calc::Random, -Microsoft::Xna::Framework::Vector2::get_One() * 2.f, Microsoft::Xna::Framework::Vector2::get_One() * 2.f);
                level->Particles->Emit(FireBarrier::P_Deactivate, vector, Calc::Angle((vector - center)));
                num2 += 4;
            }
            num += 4;
        }
        this->idleSfx->Stop(true);
        return;
    }
    this->idleSfx->Play(u"event:/env/local/09_core/lavagate_idle", nullptr, 0.f);
}

void FireBarrier::OnPlayer(System::SharedPtr<Player> player)
{
    player->Die(Calc::SafeNormalize((player->get_Center() - Monocle::Entity::get_Center())), false, true);
}

void FireBarrier::Update()
{
    if ((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_Transitioning())
    {
        if (this->idleSfx != nullptr)
        {
            this->idleSfx->UpdateSfxPosition();
        }
        return;
    }
    Monocle::Entity::Update();
}

void FireBarrier::Render()
{
    if (this->Collidable)
    {
        Monocle::Entity::Render();
    }
}

FireBarrier::~FireBarrier()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FireBarrier::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FireBarrier::Lava", this->Lava);
    result.Add("Celeste::FireBarrier::solid", this->solid);
    result.Add("Celeste::FireBarrier::idleSfx", this->idleSfx);
}
#endif

} // namespace Celeste
