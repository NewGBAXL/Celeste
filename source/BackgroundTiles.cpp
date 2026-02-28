#include "BackgroundTiles.h"

#include <system/scope_guard.h>
#include <system/object.h>
#include <cstdint>

#include "Tags.h"
#include "Monocle/VirtualMap.h"
#include "Monocle/TileGrid.h"
#include "Monocle/Scene.h"
#include "Monocle/Camera.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "GFX.h"
#include "Autotiler.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2796687342u, ::Celeste::BackgroundTiles, ThisTypeBaseTypesInfo);

BackgroundTiles::BackgroundTiles(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::VirtualMap<char16_t>> data)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Global));
    this->Tiles = GFX::BGAutotiler->GenerateMap(data, false).TileGrid;
    this->Tiles->VisualExtend = 1;
    Monocle::Entity::Add(this->Tiles);
    Monocle::Entity::set_Depth(10000);
}

void BackgroundTiles::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->Tiles->ClipCamera = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Camera;
}

BackgroundTiles::~BackgroundTiles()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BackgroundTiles::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::BackgroundTiles::Tiles", this->Tiles);
}
#endif

} // namespace Celeste
