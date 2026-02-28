#include "DashBlock.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/multicast_delegate.h>
#include <system/collections/dictionary.h>
#include <cstdint>

#include "TileInterceptor.h"
#include "SurfaceIndex.h"
#include "Player.h"
#include "Monocle/VirtualMap.h"
#include "Monocle/TileGrid.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "LightOcclude.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "EffectCutout.h"
#include "Debris.h"
#include "DashCollisionResults.h"
#include "Celeste.h"
#include "Autotiler.h"
#include "Audio.h"

namespace Celeste
{
using DashCollision = System::MulticastDelegate<Celeste::DashCollisionResults(System::SharedPtr<Celeste::Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2671948978u, ::Celeste::DashBlock, ThisTypeBaseTypesInfo);

DashBlock::DashBlock(Microsoft::Xna::Framework::Vector2 position, char16_t tiletype, float width, float height, bool blendIn, bool permanent, bool canDash, EntityID id)
    : Solid(position, width, height, true), permanent(false), tileType(0), width(0), height(0), blendIn(false)
    , canDash(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Solid::set_Depth(-12999);
    this->id = id;
    this->permanent = permanent;
    this->width = width;
    this->height = height;
    this->blendIn = blendIn;
    this->canDash = canDash;
    this->tileType = tiletype;
    this->OnDashCollide = System::Delegate<DashCollisionResults(System::SharedPtr<Player>, Microsoft::Xna::Framework::Vector2)>(&DashBlock::OnDashed, this);
    this->SurfaceSoundIndex = SurfaceIndex::TileToIndex->idx_get(this->tileType);
}

DashBlock::DashBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id)
    : DashBlock(data->Position + offset, data->Char(u"tiletype", u'3'), (float)data->Width, (float)data->Height, data->Bool(u"blendin", false), data->Bool(u"permanent", true), data->Bool(u"canDash", true), id)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void DashBlock::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    System::SharedPtr<TileGrid> tileGrid;
    if (!this->blendIn)
    {
        tileGrid = GFX::FGAutotiler->GenerateBox(this->tileType, (int32_t)this->width / 8, (int32_t)this->height / 8).TileGrid;
        Monocle::Entity::Add(System::MakeObject<LightOcclude>(1.f));
    }
    else
    {
        System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
        Microsoft::Xna::Framework::Rectangle tileBounds = level->Session->MapData->TileBounds;
        System::SharedPtr<VirtualMap<char16_t>> solidsData = level->SolidsData;
        int32_t x = (int32_t)(Celeste::Solid::get_X() / 8.f) - tileBounds.get_Left();
        int32_t y = (int32_t)(Celeste::Solid::get_Y() / 8.f) - tileBounds.get_Top();
        int32_t tilesX = (int32_t)Celeste::Solid::get_Width() / 8;
        int32_t tilesY = (int32_t)Celeste::Solid::get_Height() / 8;
        tileGrid = GFX::FGAutotiler->GenerateOverlay(this->tileType, x, y, tilesX, tilesY, solidsData).TileGrid;
        Monocle::Entity::Add(System::MakeObject<EffectCutout>());
        Celeste::Solid::set_Depth(-10501);
    }
    Monocle::Entity::Add(tileGrid);
    Monocle::Entity::Add(System::MakeObject<TileInterceptor>(tileGrid, true));
    if (Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        Monocle::Entity::RemoveSelf();
    }
}

void DashBlock::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    Celeste::Celeste::Freeze(0.05f);
}

void DashBlock::Break(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 direction, bool playSound /* = true*/, bool playDebrisSound /* = true*/)
{
    if (playSound)
    {
        if (this->tileType == u'1')
        {
            Audio::Play(u"event:/game/general/wall_break_dirt", this->Position);
        }
        else if (this->tileType == u'3')
        {
            Audio::Play(u"event:/game/general/wall_break_ice", this->Position);
        }
        else if (this->tileType == u'9')
        {
            Audio::Play(u"event:/game/general/wall_break_wood", this->Position);
        }
        else
        {
            Audio::Play(u"event:/game/general/wall_break_stone", this->Position);
        }
    }
    int32_t num = 0;
    while ((float)num < Celeste::Solid::get_Width() / 8.f)
    {
        int32_t num2 = 0;
        while ((float)num2 < Celeste::Solid::get_Height() / 8.f)
        {
            Celeste::Solid::get_Scene()->Add(Engine::get_Pooler()->Create<System::SharedPtr<Debris> >()->Init(this->Position + Microsoft::Xna::Framework::Vector2((float)(4 + num * 8), (float)(4 + num2 * 8)), this->tileType, playDebrisSound)->BlastFrom(from));
            num2++;
        }
        num++;
    }
    this->Collidable = false;
    if (this->permanent)
    {
        this->RemoveAndFlagAsGone();
        return;
    }
    Monocle::Entity::RemoveSelf();
}

void DashBlock::RemoveAndFlagAsGone()
{
    Monocle::Entity::RemoveSelf();
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->DoNotLoad->Add(this->id);
}

DashCollisionResults DashBlock::OnDashed(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction)
{
    if (!this->canDash && player->StateMachine->get_State() != 5 && player->StateMachine->get_State() != 10)
    {
        return Celeste::DashCollisionResults::NormalCollision;
    }
    this->Break(player->get_Center(), direction, true, true);
    return Celeste::DashCollisionResults::Rebound;
}

DashBlock::~DashBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DashBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::DashBlock::id", this->id);
}
#endif

} // namespace Celeste
