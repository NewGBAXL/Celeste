#include "IceBlock.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <cstdint>

#include "Solid.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "LavaRect.h"
#include "EntityData.h"
#include "CoreModeListener.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2560630539u, ::Celeste::IceBlock, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> IceBlock::P_Deactivate;

IceBlock::IceBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height) : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(width, height, 0.f, 0.f));
    Monocle::Entity::Add(System::MakeObject<CoreModeListener>(static_cast<System::Action<Session::CoreModes>>(System::Delegate<void(Session::CoreModes)>(&IceBlock::OnChangeMode, this))));
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&IceBlock::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(this->lava = System::MakeObject<LavaRect>(width, height, 2));
    this->lava->UpdateMultiplier = 0.f;
    this->lava->SurfaceColor = Calc::HexToColor(u"a6fff4");
    this->lava->EdgeColor = Calc::HexToColor(u"6cd6eb");
    this->lava->CenterColor = Calc::HexToColor(u"4ca8d6");
    this->lava->SmallWaveAmplitude = 1.f;
    this->lava->BigWaveAmplitude = 1.f;
    this->lava->CurveAmplitude = 1.f;
    this->lava->Spikey = 3.f;
    Monocle::Entity::set_Depth(-8500);
}

IceBlock::IceBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : IceBlock(data->Position + offset, (float)data->Width, (float)data->Height)
{
}

void IceBlock::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    scene->Add(this->solid = System::MakeObject<Solid>(this->Position + Microsoft::Xna::Framework::Vector2(2.f, 3.f), Monocle::Entity::get_Width() - 4.f, Monocle::Entity::get_Height() - 5.f, false));
    this->Collidable = (this->solid->Collidable = (static_cast<Session::CoreModes>(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CoreMode) == Celeste::Session::CoreModes::Cold));
}

void IceBlock::OnChangeMode(Session::CoreModes mode)
{
    this->Collidable = (this->solid->Collidable = (mode == Celeste::Session::CoreModes::Cold));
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
                level->Particles->Emit(IceBlock::P_Deactivate, vector, Calc::Angle((vector - center)));
                num2 += 4;
            }
            num += 4;
        }
    }
}

void IceBlock::OnPlayer(System::SharedPtr<Player> player)
{
    player->Die(Calc::SafeNormalize((player->get_Center() - Monocle::Entity::get_Center())), false, true);
}

void IceBlock::Render()
{
    if (this->Collidable)
    {
        Monocle::Entity::Render();
    }
}

IceBlock::~IceBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void IceBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::IceBlock::lava", this->lava);
    result.Add("Celeste::IceBlock::solid", this->solid);
}
#endif

} // namespace Celeste
