#pragma once

#include <system/array.h>

namespace Celeste
{
class ObjModel;
} // namespace Celeste
namespace Monocle
{
class Atlas;
class VirtualTexture;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000306 RID: 774
class MTN
{
    typedef MTN ThisType;
    
public:

    static bool get_Loaded();
    static bool get_DataLoaded();
    
    static System::SharedPtr<Monocle::Atlas> FileSelect;
    static System::SharedPtr<Monocle::Atlas> Journal;
    static System::SharedPtr<Monocle::Atlas> Mountain;
    static System::SharedPtr<Monocle::Atlas> Checkpoints;
    static System::SharedPtr<ObjModel> MountainTerrain;
    static System::SharedPtr<ObjModel> MountainBuildings;
    static System::SharedPtr<ObjModel> MountainCoreWall;
    static System::SharedPtr<ObjModel> MountainMoon;
    static System::SharedPtr<ObjModel> MountainBird;
    static System::ArrayPtr<System::SharedPtr<Monocle::VirtualTexture>> MountainTerrainTextures;
    static System::ArrayPtr<System::SharedPtr<Monocle::VirtualTexture>> MountainBuildingTextures;
    static System::ArrayPtr<System::SharedPtr<Monocle::VirtualTexture>> MountainSkyboxTextures;
    static System::SharedPtr<Monocle::VirtualTexture> MountainFogTexture;
    static System::SharedPtr<Monocle::VirtualTexture> MountainMoonTexture;
    static System::SharedPtr<Monocle::VirtualTexture> MountainStarSky;
    static System::SharedPtr<Monocle::VirtualTexture> MountainStars;
    static System::SharedPtr<Monocle::VirtualTexture> MountainStarStream;
    
    static void Load();
    static void LoadData();
    static void Unload();
    static void UnloadData();
    
private:

    static bool pr_Loaded;
    
    static void set_Loaded(bool value);
    
    static bool pr_DataLoaded;
    
    static void set_DataLoaded(bool value);
    
public:
    MTN() = delete;
};

} // namespace Celeste


