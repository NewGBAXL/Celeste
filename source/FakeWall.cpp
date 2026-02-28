#include "FakeWall.h"

#include <system/scope_guard.h>
#include <system/action.h>

#include "TransitionListener.h"
#include "TileInterceptor.h"
#include "Player.h"
#include "Monocle/VirtualMap.h"
#include "Monocle/TileGrid.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Collide.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "EffectCutout.h"
#include "Autotiler.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4186274536u, ::Celeste::FakeWall, ThisTypeBaseTypesInfo);

FakeWall::FakeWall(EntityID eid, Microsoft::Xna::Framework::Vector2 position, char16_t tile, float width, float height, FakeWall::Modes mode)
    : Entity(position), mode(((Celeste::FakeWall::Modes)0)), fillTile(0), fade(false), transitionStartAlpha(0)
    , transitionFade(false), playRevealWhenTransitionedInto(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->mode = mode;
    this->eid = eid;
    this->fillTile = tile;
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(width, height, 0.f, 0.f));
    Monocle::Entity::set_Depth(-13000);
    Monocle::Entity::Add(this->cutout = System::MakeObject<EffectCutout>());
}

FakeWall::FakeWall(EntityID eid, System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, FakeWall::Modes mode)
    : FakeWall(eid, data->Position + offset, data->Char(u"tiletype", u'3'), (float)data->Width, (float)data->Height, mode)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->playRevealWhenTransitionedInto = data->Bool(u"playTransitionReveal", false);
}

void FakeWall::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    int32_t tilesX = (int32_t)Monocle::Entity::get_Width() / 8;
    int32_t tilesY = (int32_t)Monocle::Entity::get_Height() / 8;
    if (this->mode == Celeste::FakeWall::Modes::Wall)
    {
        System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
        Microsoft::Xna::Framework::Rectangle tileBounds = level->Session->MapData->TileBounds;
        System::SharedPtr<VirtualMap<char16_t>> solidsData = level->SolidsData;
        int32_t x = (int32_t)Monocle::Entity::get_X() / 8 - tileBounds.get_Left();
        int32_t y = (int32_t)Monocle::Entity::get_Y() / 8 - tileBounds.get_Top();
        this->tiles = GFX::FGAutotiler->GenerateOverlay(this->fillTile, x, y, tilesX, tilesY, solidsData).TileGrid;
    }
    else if (this->mode == Celeste::FakeWall::Modes::Block)
    {
        this->tiles = GFX::FGAutotiler->GenerateBox(this->fillTile, tilesX, tilesY).TileGrid;
    }
    Monocle::Entity::Add(this->tiles);
    Monocle::Entity::Add(System::MakeObject<TileInterceptor>(this->tiles, false));
}

void FakeWall::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        this->tiles->Alpha = 0.f;
        this->fade = true;
        this->cutout->Visible = false;
        if (this->playRevealWhenTransitionedInto)
        {
            Audio::Play(u"event:/game/general/secret_revealed", Monocle::Entity::get_Center());
        }
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->DoNotLoad->Add(this->eid);
        return;
    }
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<TransitionListener>(); tmp_0->OnOut = System::Delegate<void(float)>(&FakeWall::OnTransitionOut, this); tmp_0->OnOutBegin = System::Delegate<void()>(&FakeWall::OnTransitionOutBegin, this); tmp_0->OnIn = System::Delegate<void(float)>(&FakeWall::OnTransitionIn, this); tmp_0->OnInBegin = System::Delegate<void()>(&FakeWall::OnTransitionInBegin, this); return tmp_0; }());
}

void FakeWall::OnTransitionOutBegin()
{
    if (Collide::CheckRect(System::MakeSharedPtr(this), Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds()))
    {
        this->transitionFade = true;
        this->transitionStartAlpha = this->tiles->Alpha;
        return;
    }
    this->transitionFade = false;
}

void FakeWall::OnTransitionOut(float percent)
{
    if (this->transitionFade)
    {
        this->tiles->Alpha = this->transitionStartAlpha * (1.f - percent);
    }
}

void FakeWall::OnTransitionInBegin()
{
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    if (level->get_PreviousBounds() != nullptr && Collide::CheckRect(System::MakeSharedPtr(this), level->get_PreviousBounds().get_Value()))
    {
        this->transitionFade = true;
        this->tiles->Alpha = 0.f;
        return;
    }
    this->transitionFade = false;
}

void FakeWall::OnTransitionIn(float percent)
{
    if (this->transitionFade)
    {
        this->tiles->Alpha = percent;
    }
}

void FakeWall::Update()
{
    Monocle::Entity::Update();
    if (this->fade)
    {
        this->tiles->Alpha = Calc::Approach(this->tiles->Alpha, 0.f, 2.f * Engine::get_DeltaTime());
        this->cutout->Alpha = this->tiles->Alpha;
        if (this->tiles->Alpha <= 0.f)
        {
            Monocle::Entity::RemoveSelf();
            return;
        }
    }
    else
    {
        System::SharedPtr<Player> player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >();
        if (player != nullptr && player->StateMachine->get_State() != 9)
        {
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->DoNotLoad->Add(this->eid);
            this->fade = true;
            Audio::Play(u"event:/game/general/secret_revealed", Monocle::Entity::get_Center());
        }
    }
}

void FakeWall::Render()
{
    if (this->mode == Celeste::FakeWall::Modes::Wall)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
        if (level->get_ShakeVector().X < 0.f && level->Camera->X <= (float)level->get_Bounds().get_Left() && Monocle::Entity::get_X() <= (float)level->get_Bounds().get_Left())
        {
            this->tiles->RenderAt(this->Position + Microsoft::Xna::Framework::Vector2(-3.f, 0.f));
        }
        if (level->get_ShakeVector().X > 0.f && level->Camera->X + 320.f >= (float)level->get_Bounds().get_Right() && Monocle::Entity::get_X() + Monocle::Entity::get_Width() >= (float)level->get_Bounds().get_Right())
        {
            this->tiles->RenderAt(this->Position + Microsoft::Xna::Framework::Vector2(3.f, 0.f));
        }
        if (level->get_ShakeVector().Y < 0.f && level->Camera->Y <= (float)level->get_Bounds().get_Top() && Monocle::Entity::get_Y() <= (float)level->get_Bounds().get_Top())
        {
            this->tiles->RenderAt(this->Position + Microsoft::Xna::Framework::Vector2(0.f, -3.f));
        }
        if (level->get_ShakeVector().Y > 0.f && level->Camera->Y + 180.f >= (float)level->get_Bounds().get_Bottom() && Monocle::Entity::get_Y() + Monocle::Entity::get_Height() >= (float)level->get_Bounds().get_Bottom())
        {
            this->tiles->RenderAt(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 3.f));
        }
    }
    Monocle::Entity::Render();
}

FakeWall::~FakeWall()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FakeWall::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FakeWall::mode", this->mode);
    result.Add("Celeste::FakeWall::tiles", this->tiles);
    result.Add("Celeste::FakeWall::cutout", this->cutout);
    result.Add("Celeste::FakeWall::eid", this->eid);
}
#endif

} // namespace Celeste
