#include "ExitBlock.h"

#include <system/scope_guard.h>
#include <system/collections/dictionary.h>
#include <system/action.h>

#include "TransitionListener.h"
#include "TileInterceptor.h"
#include "SurfaceIndex.h"
#include "Player.h"
#include "Monocle/VirtualMap.h"
#include "Monocle/TileGrid.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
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

RTTI_INFO_IMPL_HASH(3311052998u, ::Celeste::ExitBlock, ThisTypeBaseTypesInfo);

ExitBlock::ExitBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, char16_t tileType)
    : Solid(position, width, height, true), startAlpha(0), tileType(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Solid::set_Depth(-13000);
    this->tileType = tileType;
    this->tl = System::MakeObject<TransitionListener>();
    this->tl->OnOutBegin = System::Delegate<void()>(&ExitBlock::OnTransitionOutBegin, this);
    this->tl->OnInBegin = System::Delegate<void()>(&ExitBlock::OnTransitionInBegin, this);
    Monocle::Entity::Add(this->tl);
    Monocle::Entity::Add(this->cutout = System::MakeObject<EffectCutout>());
    this->SurfaceSoundIndex = SurfaceIndex::TileToIndex->idx_get(tileType);
    this->EnableAssistModeChecks = false;
}

ExitBlock::ExitBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : ExitBlock(data->Position + offset, (float)data->Width, (float)data->Height, data->Char(u"tileType", u'3'))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void ExitBlock::OnTransitionOutBegin()
{
    if (Collide::CheckRect(System::MakeSharedPtr(this), Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds()))
    {
        this->tl->OnOut = System::Delegate<void(float)>(&ExitBlock::OnTransitionOut, this);
        this->startAlpha = this->tiles->Alpha;
    }
}

void ExitBlock::OnTransitionOut(float percent)
{
    this->cutout->Alpha = (this->tiles->Alpha = Microsoft::Xna::Framework::MathHelper::Lerp(this->startAlpha, 0.f, percent));
    this->cutout->Update();
}

void ExitBlock::OnTransitionInBegin()
{
    if (Collide::CheckRect(System::MakeSharedPtr(this), Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_PreviousBounds().get_Value()) && !Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        this->cutout->Alpha = 0.f;
        this->tiles->Alpha = 0.f;
        this->tl->OnIn = System::Delegate<void(float)>(&ExitBlock::OnTransitionIn, this);
    }
}

void ExitBlock::OnTransitionIn(float percent)
{
    System::SharedPtr<EffectCutout> effectCutout = this->cutout;
    this->tiles->Alpha = percent;
    effectCutout->Alpha = percent;
    this->cutout->Update();
}

void ExitBlock::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    Microsoft::Xna::Framework::Rectangle tileBounds = level->Session->MapData->TileBounds;
    System::SharedPtr<VirtualMap<char16_t>> solidsData = level->SolidsData;
    int32_t x = (int32_t)(Celeste::Solid::get_X() / 8.f) - tileBounds.get_Left();
    int32_t y = (int32_t)(Celeste::Solid::get_Y() / 8.f) - tileBounds.get_Top();
    int32_t tilesX = (int32_t)Celeste::Solid::get_Width() / 8;
    int32_t tilesY = (int32_t)Celeste::Solid::get_Height() / 8;
    this->tiles = GFX::FGAutotiler->GenerateOverlay(this->tileType, x, y, tilesX, tilesY, solidsData).TileGrid;
    Monocle::Entity::Add(this->tiles);
    Monocle::Entity::Add(System::MakeObject<TileInterceptor>(this->tiles, false));
}

void ExitBlock::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    if (Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        this->cutout->Alpha = (this->tiles->Alpha = 0.f);
        this->Collidable = false;
    }
}

void ExitBlock::Update()
{
    Celeste::Solid::Update();
    if (this->Collidable)
    {
        this->cutout->Alpha = (this->tiles->Alpha = Calc::Approach(this->tiles->Alpha, 1.f, Engine::get_DeltaTime()));
        return;
    }
    if (!Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        this->Collidable = true;
        Audio::Play(u"event:/game/general/passage_closed_behind", Celeste::Solid::get_Center());
    }
}

void ExitBlock::Render()
{
    if (this->tiles->Alpha >= 1.f)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene());
        if (level->get_ShakeVector().X < 0.f && level->Camera->X <= (float)level->get_Bounds().get_Left() && Celeste::Solid::get_X() <= (float)level->get_Bounds().get_Left())
        {
            this->tiles->RenderAt(this->Position + Microsoft::Xna::Framework::Vector2(-3.f, 0.f));
        }
        if (level->get_ShakeVector().X > 0.f && level->Camera->X + 320.f >= (float)level->get_Bounds().get_Right() && Celeste::Solid::get_X() + Celeste::Solid::get_Width() >= (float)level->get_Bounds().get_Right())
        {
            this->tiles->RenderAt(this->Position + Microsoft::Xna::Framework::Vector2(3.f, 0.f));
        }
        if (level->get_ShakeVector().Y < 0.f && level->Camera->Y <= (float)level->get_Bounds().get_Top() && Celeste::Solid::get_Y() <= (float)level->get_Bounds().get_Top())
        {
            this->tiles->RenderAt(this->Position + Microsoft::Xna::Framework::Vector2(0.f, -3.f));
        }
        if (level->get_ShakeVector().Y > 0.f && level->Camera->Y + 180.f >= (float)level->get_Bounds().get_Bottom() && Celeste::Solid::get_Y() + Celeste::Solid::get_Height() >= (float)level->get_Bounds().get_Bottom())
        {
            this->tiles->RenderAt(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 3.f));
        }
    }
    Monocle::Entity::Render();
}

ExitBlock::~ExitBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ExitBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::ExitBlock::tiles", this->tiles);
    result.Add("Celeste::ExitBlock::tl", this->tl);
    result.Add("Celeste::ExitBlock::cutout", this->cutout);
}
#endif

} // namespace Celeste
