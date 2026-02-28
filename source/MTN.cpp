#include "MTN.h"

#include <system/io/path.h>
#include <system/diagnostics/stopwatch.h>
#include <system/console.h>

#include "ObjModel.h"
#include "Monocle/VirtualTexture.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Atlas.h"


using namespace Monocle;
namespace Celeste {

bool MTN::pr_Loaded = false;
bool MTN::pr_DataLoaded = false;
System::SharedPtr<Monocle::Atlas> MTN::FileSelect;
System::SharedPtr<Monocle::Atlas> MTN::Journal;
System::SharedPtr<Monocle::Atlas> MTN::Mountain;
System::SharedPtr<Monocle::Atlas> MTN::Checkpoints;
System::SharedPtr<ObjModel> MTN::MountainTerrain;
System::SharedPtr<ObjModel> MTN::MountainBuildings;
System::SharedPtr<ObjModel> MTN::MountainCoreWall;
System::SharedPtr<ObjModel> MTN::MountainMoon;
System::SharedPtr<ObjModel> MTN::MountainBird;
System::ArrayPtr<System::SharedPtr<Monocle::VirtualTexture>> MTN::MountainTerrainTextures;
System::ArrayPtr<System::SharedPtr<Monocle::VirtualTexture>> MTN::MountainBuildingTextures;
System::ArrayPtr<System::SharedPtr<Monocle::VirtualTexture>> MTN::MountainSkyboxTextures;
System::SharedPtr<Monocle::VirtualTexture> MTN::MountainFogTexture;
System::SharedPtr<Monocle::VirtualTexture> MTN::MountainMoonTexture;
System::SharedPtr<Monocle::VirtualTexture> MTN::MountainStarSky;
System::SharedPtr<Monocle::VirtualTexture> MTN::MountainStars;
System::SharedPtr<Monocle::VirtualTexture> MTN::MountainStarStream;

bool MTN::get_Loaded()
{
    return pr_Loaded;
}

void MTN::set_Loaded(bool value)
{
    pr_Loaded = value;
}

bool MTN::get_DataLoaded()
{
    return pr_DataLoaded;
}

void MTN::set_DataLoaded(bool value)
{
    pr_DataLoaded = value;
}

void MTN::Load()
{
    if (!MTN::get_Loaded())
    {
        System::SharedPtr<System::Diagnostics::Stopwatch> stopwatch = System::Diagnostics::Stopwatch::StartNew();
        MTN::FileSelect = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"FileSelect"), Monocle::Atlas::AtlasDataFormat::Packer);
        MTN::Journal = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Journal"), Monocle::Atlas::AtlasDataFormat::Packer);
        MTN::Mountain = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Mountain"), Monocle::Atlas::AtlasDataFormat::PackerNoAtlas);
        MTN::Checkpoints = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Checkpoints"), Monocle::Atlas::AtlasDataFormat::PackerNoAtlas);
        MTN::MountainTerrainTextures = System::MakeArray<System::SharedPtr<Monocle::VirtualTexture>>(3);
        MTN::MountainBuildingTextures = System::MakeArray<System::SharedPtr<Monocle::VirtualTexture>>(3);
        MTN::MountainSkyboxTextures = System::MakeArray<System::SharedPtr<Monocle::VirtualTexture>>(3);
        for (int32_t i = 0; i < 3; i++)
        {
            MTN::MountainSkyboxTextures[i] = MTN::Mountain->idx_get(System::String(u"skybox_") + i)->get_Texture();
            MTN::MountainTerrainTextures[i] = MTN::Mountain->idx_get(System::String(u"mountain_") + i)->get_Texture();
            MTN::MountainBuildingTextures[i] = MTN::Mountain->idx_get(System::String(u"buildings_") + i)->get_Texture();
        }
        MTN::MountainMoonTexture = MTN::Mountain->idx_get(u"moon")->get_Texture();
        MTN::MountainFogTexture = MTN::Mountain->idx_get(u"fog")->get_Texture();
        MTN::MountainStarSky = MTN::Mountain->idx_get(u"space")->get_Texture();
        MTN::MountainStars = MTN::Mountain->idx_get(u"spacestars")->get_Texture();
        MTN::MountainStarStream = MTN::Mountain->idx_get(u"starstream")->get_Texture();
        System::Console::WriteLine(System::String(u" - MTN LOAD: ") + stopwatch->get_ElapsedMilliseconds() + u"ms");
    }
    MTN::set_Loaded(true);
}

void MTN::LoadData()
{
    if (!MTN::get_DataLoaded())
    {
        System::SharedPtr<System::Diagnostics::Stopwatch> stopwatch = System::Diagnostics::Stopwatch::StartNew();
        System::String str = u".obj";
        MTN::MountainTerrain = ObjModel::Create(System::IO::Path::Combine(Engine::get_ContentDirectory(), u"Overworld", System::String(u"mountain") + str));
        MTN::MountainBuildings = ObjModel::Create(System::IO::Path::Combine(Engine::get_ContentDirectory(), u"Overworld", System::String(u"buildings") + str));
        MTN::MountainCoreWall = ObjModel::Create(System::IO::Path::Combine(Engine::get_ContentDirectory(), u"Overworld", System::String(u"mountain_wall") + str));
        MTN::MountainMoon = ObjModel::Create(System::IO::Path::Combine(Engine::get_ContentDirectory(), u"Overworld", System::String(u"moon") + str));
        MTN::MountainBird = ObjModel::Create(System::IO::Path::Combine(Engine::get_ContentDirectory(), u"Overworld", System::String(u"bird") + str));
        System::Console::WriteLine(System::String(u" - MTN DATA LOAD: ") + stopwatch->get_ElapsedMilliseconds() + u"ms");
    }
    MTN::set_DataLoaded(true);
}

void MTN::Unload()
{
    if (MTN::get_Loaded())
    {
        MTN::Journal->Dispose();
        MTN::Journal.reset();
        MTN::Mountain->Dispose();
        MTN::Mountain.reset();
        MTN::Checkpoints->Dispose();
        MTN::Checkpoints.reset();
        MTN::FileSelect->Dispose();
        MTN::FileSelect.reset();
    }
    MTN::set_Loaded(false);
}

void MTN::UnloadData()
{
    if (MTN::get_DataLoaded())
    {
        MTN::MountainTerrain->Dispose();
        MTN::MountainTerrain.reset();
        MTN::MountainBuildings->Dispose();
        MTN::MountainBuildings.reset();
        MTN::MountainCoreWall->Dispose();
        MTN::MountainCoreWall.reset();
        MTN::MountainMoon->Dispose();
        MTN::MountainMoon.reset();
        MTN::MountainBird->Dispose();
        MTN::MountainBird.reset();
    }
    MTN::set_DataLoaded(false);
}

} // namespace Celeste
