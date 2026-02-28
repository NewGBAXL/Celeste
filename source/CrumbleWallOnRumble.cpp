#include "CrumbleWallOnRumble.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/collections/dictionary.h>
#include <cstdint>

#include "TileInterceptor.h"
#include "SurfaceIndex.h"
#include "Player.h"
#include "Monocle/VirtualMap.h"
#include "Monocle/TileGrid.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "LightOcclude.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Debris.h"
#include "Autotiler.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2402386661u, ::Celeste::CrumbleWallOnRumble, ThisTypeBaseTypesInfo);

CrumbleWallOnRumble::CrumbleWallOnRumble(Microsoft::Xna::Framework::Vector2 position, char16_t tileType, float width, float height, bool blendIn, bool persistent, EntityID id)
    : Solid(position, width, height, true), permanent(false), tileType(0), blendIn(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Solid::set_Depth(-12999);
    this->id = id;
    this->tileType = tileType;
    this->blendIn = blendIn;
    this->permanent = persistent;
    this->SurfaceSoundIndex = SurfaceIndex::TileToIndex->idx_get(this->tileType);
}

CrumbleWallOnRumble::CrumbleWallOnRumble(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id)
    : CrumbleWallOnRumble(data->Position + offset, data->Char(u"tiletype", u'm'), (float)data->Width, (float)data->Height, data->Bool(u"blendin", false), data->Bool(u"persistent", false), id)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void CrumbleWallOnRumble::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    System::SharedPtr<TileGrid> tileGrid;
    if (!this->blendIn)
    {
        tileGrid = GFX::FGAutotiler->GenerateBox(this->tileType, (int32_t)Celeste::Solid::get_Width() / 8, (int32_t)Celeste::Solid::get_Height() / 8).TileGrid;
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
        Celeste::Solid::set_Depth(-10501);
    }
    Monocle::Entity::Add(tileGrid);
    Monocle::Entity::Add(System::MakeObject<TileInterceptor>(tileGrid, true));
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(1.f));
    if (Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        Monocle::Entity::RemoveSelf();
    }
}

void CrumbleWallOnRumble::Break()
{
    if (this->Collidable && Celeste::Solid::get_Scene() != nullptr)
    {
        Audio::Play(u"event:/new_content/game/10_farewell/quake_rockbreak", this->Position);
        this->Collidable = false;
        int32_t num = 0;
        while ((float)num < Celeste::Solid::get_Width() / 8.f)
        {
            int32_t num2 = 0;
            while ((float)num2 < Celeste::Solid::get_Height() / 8.f)
            {
                if (!Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)Celeste::Solid::get_X() + num * 8, (int32_t)Celeste::Solid::get_Y() + num2 * 8, 8, 8)))
                {
                    Celeste::Solid::get_Scene()->Add(Engine::get_Pooler()->Create<System::SharedPtr<Debris> >()->Init(this->Position + Microsoft::Xna::Framework::Vector2((float)(4 + num * 8), (float)(4 + num2 * 8)), this->tileType, true)->BlastFrom(Celeste::Solid::get_TopCenter()));
                }
                num2++;
            }
            num++;
        }
        if (this->permanent)
        {
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->DoNotLoad->Add(this->id);
        }
        Monocle::Entity::RemoveSelf();
    }
}

CrumbleWallOnRumble::~CrumbleWallOnRumble()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CrumbleWallOnRumble::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::CrumbleWallOnRumble::id", this->id);
}
#endif

} // namespace Celeste
