#pragma once

#include <system/object.h>

namespace Celeste
{
class Skybox;
} // namespace Celeste
namespace Monocle
{
class VirtualTexture;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000251 RID: 593
class MountainState : public System::Object
{
    typedef MountainState ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Celeste::Skybox> Skybox;
    System::SharedPtr<Monocle::VirtualTexture> TerrainTexture;
    System::SharedPtr<Monocle::VirtualTexture> BuildingsTexture;
    Microsoft::Xna::Framework::Color FogColor;
    
    MountainState(System::SharedPtr<Monocle::VirtualTexture> terrainTexture, System::SharedPtr<Monocle::VirtualTexture> buildingsTexture, System::SharedPtr<Monocle::VirtualTexture> skyboxTexture, Microsoft::Xna::Framework::Color fogColor);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


