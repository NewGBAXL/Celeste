#include "MountainState.h"

#include "Skybox.h"
#include "Monocle/VirtualTexture.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2000597403u, ::Celeste::MountainState, ThisTypeBaseTypesInfo);

MountainState::MountainState(System::SharedPtr<Monocle::VirtualTexture> terrainTexture, System::SharedPtr<Monocle::VirtualTexture> buildingsTexture, System::SharedPtr<Monocle::VirtualTexture> skyboxTexture, Microsoft::Xna::Framework::Color fogColor)
{
    this->TerrainTexture = terrainTexture;
    this->BuildingsTexture = buildingsTexture;
    this->Skybox = System::MakeObject<Celeste::Skybox>(skyboxTexture, 25.f);
    this->FogColor = fogColor;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MountainState::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::MountainState::Skybox", this->Skybox);
    result.Add("Celeste::MountainState::TerrainTexture", this->TerrainTexture);
    result.Add("Celeste::MountainState::BuildingsTexture", this->BuildingsTexture);
    result.Add("Celeste::MountainState::FogColor", this->FogColor);
}
#endif

} // namespace Celeste
