#include "CoverupWall.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <cstdint>

#include "TileInterceptor.h"
#include "Monocle/VirtualMap.h"
#include "Monocle/TileGrid.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "Level.h"
#include "GFX.h"
#include "EntityData.h"
#include "EffectCutout.h"
#include "Autotiler.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4123241427u, ::Celeste::CoverupWall, ThisTypeBaseTypesInfo);

CoverupWall::CoverupWall(Microsoft::Xna::Framework::Vector2 position, char16_t tile, float width, float height)
    : Entity(position), fillTile(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->fillTile = tile;
    Monocle::Entity::set_Depth(-13000);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(width, height, 0.f, 0.f));
    Monocle::Entity::Add(this->cutout = System::MakeObject<EffectCutout>());
}

CoverupWall::CoverupWall(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : CoverupWall(data->Position + offset, data->Char(u"tiletype", u'3'), (float)data->Width, (float)data->Height)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void CoverupWall::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    int32_t tilesX = (int32_t)Monocle::Entity::get_Width() / 8;
    int32_t tilesY = (int32_t)Monocle::Entity::get_Height() / 8;
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    Microsoft::Xna::Framework::Rectangle tileBounds = level->Session->MapData->TileBounds;
    System::SharedPtr<VirtualMap<char16_t>> solidsData = level->SolidsData;
    int32_t x = (int32_t)Monocle::Entity::get_X() / 8 - tileBounds.get_Left();
    int32_t y = (int32_t)Monocle::Entity::get_Y() / 8 - tileBounds.get_Top();
    Monocle::Entity::Add(this->tiles = GFX::FGAutotiler->GenerateOverlay(this->fillTile, x, y, tilesX, tilesY, solidsData).TileGrid);
    Monocle::Entity::Add(System::MakeObject<TileInterceptor>(this->tiles, false));
}

CoverupWall::~CoverupWall()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CoverupWall::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::CoverupWall::tiles", this->tiles);
    result.Add("Celeste::CoverupWall::cutout", this->cutout);
}
#endif

} // namespace Celeste
