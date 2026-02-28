#include "SolidTiles.h"

#include "Tags.h"
#include "SurfaceIndex.h"
#include "Session.h"
#include "Player.h"
#include "Monocle/VirtualMap.h"
#include "Monocle/TileGrid.h"
#include "Monocle/Scene.h"
#include "Monocle/Grid.h"
#include "Monocle/Entity.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "GFX.h"
#include "Autotiler.h"
#include "AnimatedTiles.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3074750499u, ::Celeste::SolidTiles, ThisTypeBaseTypesInfo);

SolidTiles::SolidTiles(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::VirtualMap<char16_t>> data)
    : Solid(position, 0.f, 0.f, true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Solid::set_Tag(BitTag::to_Int32(Tags::Global));
    Celeste::Solid::set_Depth(-10000);
    this->tileTypes = data;
    this->EnableAssistModeChecks = false;
    this->AllowStaticMovers = false;
    Celeste::Solid::set_Collider((this->Grid = System::MakeObject<Monocle::Grid>(data->Columns, data->Rows, 8.f, 8.f)));
    for (int32_t i = 0; i < data->Columns; i += 50)
    {
        for (int32_t j = 0; j < data->Rows; j += 50)
        {
            if (data->AnyInSegmentAtTile(i, j))
            {
                int32_t k = i;
                int32_t num = System::Math::Min(k + 50, data->Columns);
                while (k < num)
                {
                    int32_t l = j;
                    int32_t num2 = System::Math::Min(l + 50, data->Rows);
                    while (l < num2)
                    {
                        if (data->idx_get(k, l) != u'0')
                        {
                            this->Grid->idx_set(k, l, true);
                        }
                        l++;
                    }
                    k++;
                }
            }
        }
    }
    Autotiler::Generated generated = GFX::FGAutotiler->GenerateMap(data, true);
    this->Tiles = generated.TileGrid;
    this->Tiles->VisualExtend = 1;
    Monocle::Entity::Add(this->Tiles);
    Monocle::Entity::Add(this->AnimatedTiles = generated.SpriteOverlay);
}

void SolidTiles::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->Tiles->ClipCamera = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Camera;
    this->AnimatedTiles->ClipCamera = this->Tiles->ClipCamera;
}

int32_t SolidTiles::CoreTileSurfaceIndex()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene());
    if (static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Hot)
    {
        return 37;
    }
    if (static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Cold)
    {
        return 36;
    }
    return 3;
}

int32_t SolidTiles::SurfaceSoundIndexAt(Microsoft::Xna::Framework::Vector2 readPosition)
{
    int32_t num = (int32_t)((readPosition.X - Celeste::Solid::get_X()) / 8.f);
    int32_t num2 = (int32_t)((readPosition.Y - Celeste::Solid::get_Y()) / 8.f);
    if (num >= 0 && num2 >= 0 && num < this->Grid->get_CellsX() && num2 < this->Grid->get_CellsY())
    {
        char16_t c = this->tileTypes->idx_get(num, num2);
        if (c == u'k')
        {
            return this->CoreTileSurfaceIndex();
        }
        if (c != u'0' && SurfaceIndex::TileToIndex->ContainsKey(c))
        {
            return SurfaceIndex::TileToIndex->idx_get(c);
        }
    }
    return -1;
}

int32_t SolidTiles::GetWallSoundIndex(System::SharedPtr<Player> player, int32_t side)
{
    int32_t num = this->SurfaceSoundIndexAt(player->get_Center() + Microsoft::Xna::Framework::Vector2::get_UnitX() * (float)side * 8.f);
    if (num < 0)
    {
        num = this->SurfaceSoundIndexAt(player->get_Center() + Microsoft::Xna::Framework::Vector2((float)(side * 8), -6.f));
    }
    if (num < 0)
    {
        num = this->SurfaceSoundIndexAt(player->get_Center() + Microsoft::Xna::Framework::Vector2((float)(side * 8), 6.f));
    }
    return num;
}

int32_t SolidTiles::GetStepSoundIndex(System::SharedPtr<Monocle::Entity> entity)
{
    int32_t num = this->SurfaceSoundIndexAt(entity->get_BottomCenter() + Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f);
    if (num == -1)
    {
        num = this->SurfaceSoundIndexAt(entity->get_BottomLeft() + Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f);
    }
    if (num == -1)
    {
        num = this->SurfaceSoundIndexAt(entity->get_BottomRight() + Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f);
    }
    return num;
}

int32_t SolidTiles::GetLandSoundIndex(System::SharedPtr<Monocle::Entity> entity)
{
    int32_t num = this->SurfaceSoundIndexAt(entity->get_BottomCenter() + Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f);
    if (num == -1)
    {
        num = this->SurfaceSoundIndexAt(entity->get_BottomLeft() + Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f);
    }
    if (num == -1)
    {
        num = this->SurfaceSoundIndexAt(entity->get_BottomRight() + Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f);
    }
    return num;
}

SolidTiles::~SolidTiles()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SolidTiles::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::SolidTiles::Tiles", this->Tiles);
    result.Add("Celeste::SolidTiles::AnimatedTiles", this->AnimatedTiles);
    result.Add("Celeste::SolidTiles::Grid", this->Grid);
    result.Add("Celeste::SolidTiles::tileTypes", this->tileTypes);
}
#endif

} // namespace Celeste
