#include "IntroCrusher.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>

#include "SoundSource.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Tracker.h"
#include "Monocle/TileGrid.h"
#include "Monocle/Shaker.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FallingBlock.h"
#include "EntityData.h"
#include "Autotiler.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(211269061u, ::Celeste::IntroCrusher, ThisTypeBaseTypesInfo);

IntroCrusher::IntroCrusher(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height, Microsoft::Xna::Framework::Vector2 node)
    : Solid(position, (float)width, (float)height, true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->start = position;
    this->end = node;
    Celeste::Solid::set_Depth(-10501);
    this->SurfaceSoundIndex = 4;
    Monocle::Entity::Add(this->tilegrid = GFX::FGAutotiler->GenerateBox(u'3', width / 8, height / 8).TileGrid);
    Monocle::Entity::Add(this->shakingSfx = System::MakeObject<SoundSource>());
}

IntroCrusher::IntroCrusher(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : IntroCrusher(data->Position + offset, data->Width, data->Height, data->Nodes[0] + offset)
{
}

void IntroCrusher::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->GetLevelFlag(u"1") || Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->GetLevelFlag(u"0b"))
    {
        this->Position = this->end;
        return;
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Sequence(), true));
}

void IntroCrusher::Update()
{
    this->tilegrid->Position = this->shake;
    Celeste::Solid::Update();
}

void IntroCrusher::_anonymous_method_0(System::SharedPtr<IntroCrusher> self, Microsoft::Xna::Framework::Vector2 v)
{
    this->shake = v;
}

void IntroCrusher::_anonymous_method_1(System::SharedPtr<IntroCrusher> self, Microsoft::Xna::Framework::Vector2 v)
{
    this->shake = v;
}

System::SharedPtr<System::Collections::IEnumerator> IntroCrusher::Sequence()
{
    System::SharedPtr<Player> entity;
    do
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    } while (entity == nullptr || entity->get_X() < Celeste::Solid::get_X() + 30.f || entity->get_X() > Celeste::Solid::get_Right() + 8.f);
    this->shakingSfx->Play(u"event:/game/00_prologue/fallblock_first_shake", nullptr, 0.f);
    float time = 1.2f;
    System::SharedPtr<Shaker> shaker = System::MakeObject<Shaker>(time, true, static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(std::bind(&IntroCrusher::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)));
    Monocle::Entity::Add(shaker);
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    while (time > 0.f)
    {
        System::SharedPtr<Player> entity2 = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity2 != nullptr && (entity2->get_X() >= Celeste::Solid::get_X() + Celeste::Solid::get_Width() - 8.f || entity2->get_X() < Celeste::Solid::get_X() + 28.f))
        {
            shaker->RemoveSelf();
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        time -= Engine::get_DeltaTime();
    }
    shaker.reset();
    int32_t num = 2;
    while ((float)num < Celeste::Solid::get_Width())
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(FallingBlock::P_FallDustA, 2, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)num, Celeste::Solid::get_Y()), Microsoft::Xna::Framework::Vector2::get_One() * 4.f, 1.5707964f);
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(FallingBlock::P_FallDustB, 2, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)num, Celeste::Solid::get_Y()), Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
        num += 4;
    }
    this->shakingSfx->Param(u"release", 1.f);
    time = 0.f;
    do
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        time = Calc::Approach(time, 1.f, 2.f * Engine::get_DeltaTime());
        Celeste::Platform::MoveTo(Microsoft::Xna::Framework::Vector2::Lerp(this->start, this->end, Ease::CubeIn(time)));
    } while (time < 1.f);
    int32_t num2 = 0;
    while ((float)num2 <= Celeste::Solid::get_Width())
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(FallingBlock::P_FallDustA, 1, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)num2, Celeste::Solid::get_Bottom()), Microsoft::Xna::Framework::Vector2::get_One() * 4.f, -1.5707964f);
        float direction;
        if ((float)num2 < Celeste::Solid::get_Width() / 2.f)
        {
            direction = 3.1415927f;
        }
        else
        {
            direction = 0.f;
        }
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(FallingBlock::P_LandDust, 1, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)num2, Celeste::Solid::get_Bottom()), Microsoft::Xna::Framework::Vector2::get_One() * 4.f, direction);
        num2 += 4;
    }
    this->shakingSfx->Stop(true);
    Audio::Play(u"event:/game/00_prologue/fallblock_first_impact", this->Position);
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Shake(0.3f);
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    Monocle::Entity::Add(System::MakeObject<Shaker>(0.25f, true, static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(std::bind(&IntroCrusher::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1))));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

IntroCrusher::~IntroCrusher()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void IntroCrusher::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::IntroCrusher::shake", this->shake);
    result.Add("Celeste::IntroCrusher::start", this->start);
    result.Add("Celeste::IntroCrusher::end", this->end);
    result.Add("Celeste::IntroCrusher::tilegrid", this->tilegrid);
    result.Add("Celeste::IntroCrusher::shakingSfx", this->shakingSfx);
}
#endif

} // namespace Celeste
