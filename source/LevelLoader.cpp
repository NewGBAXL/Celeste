#include "LevelLoader.h"

#include <system/text/regularexpressions/regex.h>
#include <system/scope_guard.h>
#include <system/action.h>

#include "WaterSurface.h"
#include "TotalStrawberriesDisplay.h"
#include "Tags.h"
#include "SpeedrunTimerDisplay.h"
#include "SolidTiles.h"
#include "Session.h"
#include "SeekerBarrierRenderer.h"
#include "SaveData.h"
#include "RunThread.h"
#include "Pathfinder.h"
#include "Monocle/VirtualMap.h"
#include "Monocle/Tileset.h"
#include "Monocle/TileGrid.h"
#include "Monocle/RendererList.h"
#include "Monocle/ParticleSystem.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Component.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "MirrorSurfaces.h"
#include "MirrorReflection.h"
#include "MapData.h"
#include "LightningRenderer.h"
#include "LightingRenderer.h"
#include "LevelData.h"
#include "Level.h"
#include "IceTileOverlay.h"
#include "HudRenderer.h"
#include "GrabbyIcon.h"
#include "GlassBlockBg.h"
#include "GFX.h"
#include "GameplayStats.h"
#include "GameplayRenderer.h"
#include "FormationBackdrop.h"
#include "DustEdges.h"
#include "DisplacementRenderer.h"
#include "BloomRenderer.h"
#include "BinaryPacker.h"
#include "BackgroundTiles.h"
#include "BackdropRenderer.h"
#include "Backdrop.h"
#include "Autotiler.h"
#include "Audio.h"
#include "Assists.h"
#include "AreaMode.h"
#include "AreaKey.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2691504654u, ::Celeste::LevelLoader, ThisTypeBaseTypesInfo);

System::SharedPtr<Celeste::Level> LevelLoader::get_Level()
{
    return pr_Level;
}

void LevelLoader::set_Level(System::SharedPtr<Celeste::Level> value)
{
    pr_Level = value;
}

bool LevelLoader::get_Loaded()
{
    return pr_Loaded;
}

void LevelLoader::set_Loaded(bool value)
{
    pr_Loaded = value;
}

LevelLoader::LevelLoader(System::SharedPtr<Session> session, System::Nullable<Microsoft::Xna::Framework::Vector2> startPosition /* = nullptr*/)
    : pr_Loaded(false), started(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->session = session;
    if (startPosition == nullptr)
    {
        this->startPosition = session->RespawnPoint;
    }
    else
    {
        this->startPosition = startPosition;
    }
    this->set_Level(System::MakeObject<Celeste::Level>());
    RunThread::Start(static_cast<System::Action<>>(System::Delegate<void()>(&LevelLoader::LoadingThread, this)), u"LEVEL_LOADER", false);
}

void LevelLoader::LoadingThread()
{
    System::SharedPtr<MapData> mapData = this->session->get_MapData();
    System::SharedPtr<AreaData> areaData = AreaData::Get(this->session);
    if (this->session->Area.ID == 0)
    {
        SaveData::Instance->Assists.DashMode = Celeste::Assists::DashModes::Normal;
    }
    this->get_Level()->Add(this->get_Level()->GameplayRenderer = System::MakeObject<GameplayRenderer>());
    this->get_Level()->Add(this->get_Level()->Lighting = System::MakeObject<LightingRenderer>());
    this->get_Level()->Add(this->get_Level()->Bloom = System::MakeObject<BloomRenderer>());
    this->get_Level()->Add(this->get_Level()->Displacement = System::MakeObject<DisplacementRenderer>());
    this->get_Level()->Add(this->get_Level()->Background = System::MakeObject<BackdropRenderer>());
    this->get_Level()->Add(this->get_Level()->Foreground = System::MakeObject<BackdropRenderer>());
    this->get_Level()->Add(System::MakeObject<DustEdges>());
    this->get_Level()->Add(System::MakeObject<WaterSurface>());
    this->get_Level()->Add(System::MakeObject<MirrorSurfaces>());
    this->get_Level()->Add(System::MakeObject<GlassBlockBg>());
    this->get_Level()->Add(System::MakeObject<LightningRenderer>());
    this->get_Level()->Add(System::MakeObject<SeekerBarrierRenderer>());
    this->get_Level()->Add(this->get_Level()->HudRenderer = System::MakeObject<HudRenderer>());
    if (this->session->Area.ID == 9)
    {
        this->get_Level()->Add(System::MakeObject<IceTileOverlay>());
    }
    this->get_Level()->BaseLightingAlpha = (this->get_Level()->Lighting->Alpha = areaData->DarknessAlpha);
    this->get_Level()->Bloom->Base = areaData->BloomBase;
    this->get_Level()->Bloom->Strength = areaData->BloomStrength;
    this->get_Level()->BackgroundColor = mapData->BackgroundColor;
    this->get_Level()->Background->Backdrops = mapData->CreateBackdrops(mapData->Background);
    
    {
        auto backdrop_enumerator = (this->get_Level()->Background->Backdrops)->GetEnumerator();
        while (backdrop_enumerator->MoveNext())
        {
            auto&& backdrop = backdrop_enumerator->get_Current();
            
            backdrop->Renderer = this->get_Level()->Background;
        }
    }
    this->get_Level()->Foreground->Backdrops = mapData->CreateBackdrops(mapData->Foreground);
    
    {
        auto backdrop2_enumerator = (this->get_Level()->Foreground->Backdrops)->GetEnumerator();
        while (backdrop2_enumerator->MoveNext())
        {
            auto&& backdrop2 = backdrop2_enumerator->get_Current();
            
            backdrop2->Renderer = this->get_Level()->Foreground;
        }
    }
    this->get_Level()->get_RendererList()->UpdateLists();
    this->get_Level()->Add(this->get_Level()->FormationBackdrop = System::MakeObject<FormationBackdrop>());
    this->get_Level()->Camera = this->get_Level()->GameplayRenderer->Camera;
    Audio::SetCamera(this->get_Level()->Camera);
    this->get_Level()->Session = this->session;
    SaveData::Instance->StartSession(this->get_Level()->Session);
    this->get_Level()->Particles = System::MakeObject<ParticleSystem>(-8000, 400);
    this->get_Level()->Particles->Tag = Tags::Global;
    this->get_Level()->Add(this->get_Level()->Particles);
    this->get_Level()->ParticlesBG = System::MakeObject<ParticleSystem>(8000, 400);
    this->get_Level()->ParticlesBG->Tag = Tags::Global;
    this->get_Level()->Add(this->get_Level()->ParticlesBG);
    this->get_Level()->ParticlesFG = System::MakeObject<ParticleSystem>(-50000, 800);
    this->get_Level()->ParticlesFG->Tag = Tags::Global;
    this->get_Level()->ParticlesFG->Add(System::MakeObject<MirrorReflection>());
    this->get_Level()->Add(this->get_Level()->ParticlesFG);
    this->get_Level()->Add(this->get_Level()->strawberriesDisplay = System::MakeObject<TotalStrawberriesDisplay>());
    this->get_Level()->Add(System::MakeObject<SpeedrunTimerDisplay>());
    this->get_Level()->Add(System::MakeObject<GameplayStats>());
    this->get_Level()->Add(System::MakeObject<GrabbyIcon>());
    Microsoft::Xna::Framework::Rectangle tileBounds = mapData->get_TileBounds();
    GFX::FGAutotiler->LevelBounds->Clear();
    System::SharedPtr<VirtualMap<char16_t>> virtualMap = System::MakeObject<VirtualMap<char16_t>>(tileBounds.Width, tileBounds.Height, u'0');
    System::SharedPtr<VirtualMap<char16_t>> virtualMap2 = System::MakeObject<VirtualMap<char16_t>>(tileBounds.Width, tileBounds.Height, u'0');
    System::SharedPtr<VirtualMap<bool>> virtualMap3 = System::MakeObject<VirtualMap<bool>>(tileBounds.Width, tileBounds.Height, false);
    System::SharedPtr<System::Text::RegularExpressions::Regex> regex = System::MakeObject<System::Text::RegularExpressions::Regex>(u"\\r\\n|\\n\\r|\\n|\\r");
    
    {
        auto levelData_enumerator = (mapData->Levels)->GetEnumerator();
        while (levelData_enumerator->MoveNext())
        {
            auto&& levelData = levelData_enumerator->get_Current();
            
            int32_t left = levelData->get_TileBounds().get_Left();
            int32_t top = levelData->get_TileBounds().get_Top();
            System::ArrayPtr<System::String> array = regex->Split(levelData->Bg);
            for (int32_t i = top; i < top + array->get_Length(); i++)
            {
                for (int32_t j = left; j < left + array[i - top].get_Length(); j++)
                {
                    virtualMap->idx_set(j - tileBounds.X, i - tileBounds.Y, array[i - top][j - left]);
                }
            }
            System::ArrayPtr<System::String> array2 = regex->Split(levelData->Solids);
            for (int32_t k = top; k < top + array2->get_Length(); k++)
            {
                for (int32_t l = left; l < left + array2[k - top].get_Length(); l++)
                {
                    virtualMap2->idx_set(l - tileBounds.X, k - tileBounds.Y, array2[k - top][l - left]);
                }
            }
            for (int32_t m = levelData->get_TileBounds().get_Left(); m < levelData->get_TileBounds().get_Right(); m++)
            {
                for (int32_t n = levelData->get_TileBounds().get_Top(); n < levelData->get_TileBounds().get_Bottom(); n++)
                {
                    virtualMap3->idx_set(m - tileBounds.get_Left(), n - tileBounds.get_Top(), true);
                }
            }
            GFX::FGAutotiler->LevelBounds->Add(Microsoft::Xna::Framework::Rectangle(levelData->get_TileBounds().X - tileBounds.X, levelData->get_TileBounds().Y - tileBounds.Y, levelData->get_TileBounds().Width, levelData->get_TileBounds().Height));
        }
    }
    
    {
        auto rectangle_enumerator = (mapData->Filler)->GetEnumerator();
        while (rectangle_enumerator->MoveNext())
        {
            auto&& rectangle = rectangle_enumerator->get_Current();
            
            for (int32_t num = rectangle.get_Left(); num < rectangle.get_Right(); num++)
            {
                for (int32_t num2 = rectangle.get_Top(); num2 < rectangle.get_Bottom(); num2++)
                {
                    char16_t c = u'0';
                    if (rectangle.get_Top() - tileBounds.Y > 0)
                    {
                        char16_t c2 = virtualMap2->idx_get(num - tileBounds.X, rectangle.get_Top() - tileBounds.Y - 1);
                        if (c2 != u'0')
                        {
                            c = c2;
                        }
                    }
                    if (c == u'0' && rectangle.get_Left() - tileBounds.X > 0)
                    {
                        char16_t c3 = virtualMap2->idx_get(rectangle.get_Left() - tileBounds.X - 1, num2 - tileBounds.Y);
                        if (c3 != u'0')
                        {
                            c = c3;
                        }
                    }
                    if (c == u'0' && rectangle.get_Right() - tileBounds.X < tileBounds.Width - 1)
                    {
                        char16_t c4 = virtualMap2->idx_get(rectangle.get_Right() - tileBounds.X, num2 - tileBounds.Y);
                        if (c4 != u'0')
                        {
                            c = c4;
                        }
                    }
                    if (c == u'0' && rectangle.get_Bottom() - tileBounds.Y < tileBounds.Height - 1)
                    {
                        char16_t c5 = virtualMap2->idx_get(num - tileBounds.X, rectangle.get_Bottom() - tileBounds.Y);
                        if (c5 != u'0')
                        {
                            c = c5;
                        }
                    }
                    if (c == u'0')
                    {
                        c = u'1';
                    }
                    virtualMap2->idx_set(num - tileBounds.X, num2 - tileBounds.Y, c);
                    virtualMap3->idx_set(num - tileBounds.X, num2 - tileBounds.Y, true);
                }
            }
        }
    }
    
    {
        auto levelData2_enumerator = (mapData->Levels)->GetEnumerator();
        while (levelData2_enumerator->MoveNext())
        {
            auto&& levelData2 = levelData2_enumerator->get_Current();
            
            for (int32_t num3 = levelData2->get_TileBounds().get_Left(); num3 < levelData2->get_TileBounds().get_Right(); num3++)
            {
                int32_t num4 = levelData2->get_TileBounds().get_Top();
                char16_t value = virtualMap->idx_get(num3 - tileBounds.X, num4 - tileBounds.Y);
                int32_t num5 = 1;
                while (num5 < 4 && !virtualMap3->idx_get(num3 - tileBounds.X, num4 - tileBounds.Y - num5))
                {
                    virtualMap->idx_set(num3 - tileBounds.X, num4 - tileBounds.Y - num5, value);
                    num5++;
                }
                num4 = levelData2->get_TileBounds().get_Bottom() - 1;
                char16_t value2 = virtualMap->idx_get(num3 - tileBounds.X, num4 - tileBounds.Y);
                int32_t num6 = 1;
                while (num6 < 4 && !virtualMap3->idx_get(num3 - tileBounds.X, num4 - tileBounds.Y + num6))
                {
                    virtualMap->idx_set(num3 - tileBounds.X, num4 - tileBounds.Y + num6, value2);
                    num6++;
                }
            }
            for (int32_t num7 = levelData2->get_TileBounds().get_Top() - 4; num7 < levelData2->get_TileBounds().get_Bottom() + 4; num7++)
            {
                int32_t num8 = levelData2->get_TileBounds().get_Left();
                char16_t value3 = virtualMap->idx_get(num8 - tileBounds.X, num7 - tileBounds.Y);
                int32_t num9 = 1;
                while (num9 < 4 && !virtualMap3->idx_get(num8 - tileBounds.X - num9, num7 - tileBounds.Y))
                {
                    virtualMap->idx_set(num8 - tileBounds.X - num9, num7 - tileBounds.Y, value3);
                    num9++;
                }
                num8 = levelData2->get_TileBounds().get_Right() - 1;
                char16_t value4 = virtualMap->idx_get(num8 - tileBounds.X, num7 - tileBounds.Y);
                int32_t num10 = 1;
                while (num10 < 4 && !virtualMap3->idx_get(num8 - tileBounds.X + num10, num7 - tileBounds.Y))
                {
                    virtualMap->idx_set(num8 - tileBounds.X + num10, num7 - tileBounds.Y, value4);
                    num10++;
                }
            }
        }
    }
    
    {
        auto levelData3_enumerator = (mapData->Levels)->GetEnumerator();
        while (levelData3_enumerator->MoveNext())
        {
            auto&& levelData3 = levelData3_enumerator->get_Current();
            
            for (int32_t num11 = levelData3->get_TileBounds().get_Left(); num11 < levelData3->get_TileBounds().get_Right(); num11++)
            {
                int32_t num12 = levelData3->get_TileBounds().get_Top();
                if (virtualMap2->idx_get(num11 - tileBounds.X, num12 - tileBounds.Y) == u'0')
                {
                    for (int32_t num13 = 1; num13 < 8; num13++)
                    {
                        virtualMap3->idx_set(num11 - tileBounds.X, num12 - tileBounds.Y - num13, true);
                    }
                }
                num12 = levelData3->get_TileBounds().get_Bottom() - 1;
                if (virtualMap2->idx_get(num11 - tileBounds.X, num12 - tileBounds.Y) == u'0')
                {
                    for (int32_t num14 = 1; num14 < 8; num14++)
                    {
                        virtualMap3->idx_set(num11 - tileBounds.X, num12 - tileBounds.Y + num14, true);
                    }
                }
            }
        }
    }
    
    {
        auto levelData4_enumerator = (mapData->Levels)->GetEnumerator();
        while (levelData4_enumerator->MoveNext())
        {
            auto&& levelData4 = levelData4_enumerator->get_Current();
            
            for (int32_t num15 = levelData4->get_TileBounds().get_Left(); num15 < levelData4->get_TileBounds().get_Right(); num15++)
            {
                int32_t num16 = levelData4->get_TileBounds().get_Top();
                char16_t value5 = virtualMap2->idx_get(num15 - tileBounds.X, num16 - tileBounds.Y);
                int32_t num17 = 1;
                while (num17 < 4 && !virtualMap3->idx_get(num15 - tileBounds.X, num16 - tileBounds.Y - num17))
                {
                    virtualMap2->idx_set(num15 - tileBounds.X, num16 - tileBounds.Y - num17, value5);
                    num17++;
                }
                num16 = levelData4->get_TileBounds().get_Bottom() - 1;
                char16_t value6 = virtualMap2->idx_get(num15 - tileBounds.X, num16 - tileBounds.Y);
                int32_t num18 = 1;
                while (num18 < 4 && !virtualMap3->idx_get(num15 - tileBounds.X, num16 - tileBounds.Y + num18))
                {
                    virtualMap2->idx_set(num15 - tileBounds.X, num16 - tileBounds.Y + num18, value6);
                    num18++;
                }
            }
            for (int32_t num19 = levelData4->get_TileBounds().get_Top() - 4; num19 < levelData4->get_TileBounds().get_Bottom() + 4; num19++)
            {
                int32_t num20 = levelData4->get_TileBounds().get_Left();
                char16_t value7 = virtualMap2->idx_get(num20 - tileBounds.X, num19 - tileBounds.Y);
                int32_t num21 = 1;
                while (num21 < 4 && !virtualMap3->idx_get(num20 - tileBounds.X - num21, num19 - tileBounds.Y))
                {
                    virtualMap2->idx_set(num20 - tileBounds.X - num21, num19 - tileBounds.Y, value7);
                    num21++;
                }
                num20 = levelData4->get_TileBounds().get_Right() - 1;
                char16_t value8 = virtualMap2->idx_get(num20 - tileBounds.X, num19 - tileBounds.Y);
                int32_t num22 = 1;
                while (num22 < 4 && !virtualMap3->idx_get(num20 - tileBounds.X + num22, num19 - tileBounds.Y))
                {
                    virtualMap2->idx_set(num20 - tileBounds.X + num22, num19 - tileBounds.Y, value8);
                    num22++;
                }
            }
        }
    }
    Microsoft::Xna::Framework::Vector2 position = Microsoft::Xna::Framework::Vector2((float)tileBounds.X, (float)tileBounds.Y) * 8.f;
    Calc::PushRandom(mapData->get_LoadSeed());
    System::SharedPtr<BackgroundTiles> backgroundTiles;
    this->get_Level()->Add(this->get_Level()->BgTiles = (backgroundTiles = System::MakeObject<BackgroundTiles>(position, virtualMap)));
    System::SharedPtr<SolidTiles> solidTiles;
    this->get_Level()->Add(this->get_Level()->SolidTiles = (solidTiles = System::MakeObject<SolidTiles>(position, virtualMap2)));
    this->get_Level()->BgData = virtualMap;
    this->get_Level()->SolidsData = virtualMap2;
    Calc::PopRandom();
    System::MakeObject<Entity>(position)->Add(this->get_Level()->FgTilesLightMask = System::MakeObject<TileGrid>(8, 8, tileBounds.Width, tileBounds.Height));
    this->get_Level()->FgTilesLightMask->Color = Microsoft::Xna::Framework::Color::get_Black();
    
    {
        auto levelData5_enumerator = (mapData->Levels)->GetEnumerator();
        while (levelData5_enumerator->MoveNext())
        {
            auto&& levelData5 = levelData5_enumerator->get_Current();
            
            int32_t left2 = levelData5->get_TileBounds().get_Left();
            int32_t top2 = levelData5->get_TileBounds().get_Top();
            int32_t width = levelData5->get_TileBounds().Width;
            int32_t height = levelData5->get_TileBounds().Height;
            if (!System::String::IsNullOrEmpty(levelData5->BgTiles))
            {
                System::ArrayPtr<std::vector<int32_t>> tiles = Calc::ReadCSVIntGrid(levelData5->BgTiles, width, height);
                backgroundTiles->Tiles->Overlay(GFX::SceneryTiles, tiles, left2 - tileBounds.X, top2 - tileBounds.Y);
            }
            if (!System::String::IsNullOrEmpty(levelData5->FgTiles))
            {
                System::ArrayPtr<std::vector<int32_t>> tiles2 = Calc::ReadCSVIntGrid(levelData5->FgTiles, width, height);
                solidTiles->Tiles->Overlay(GFX::SceneryTiles, tiles2, left2 - tileBounds.X, top2 - tileBounds.Y);
                this->get_Level()->FgTilesLightMask->Overlay(GFX::SceneryTiles, tiles2, left2 - tileBounds.X, top2 - tileBounds.Y);
            }
        }
    }
    if (areaData->OnLevelBegin != nullptr)
    {
        areaData->OnLevelBegin(this->get_Level());
    }
    this->get_Level()->StartPosition = this->startPosition;
    this->get_Level()->Pathfinder = System::MakeObject<Pathfinder>(this->get_Level());
    this->set_Loaded(true);
}

void LevelLoader::StartLevel()
{
    this->started = true;
    System::SharedPtr<Session> session = this->get_Level()->Session;
    Player::IntroTypes playerIntro;
    if (this->PlayerIntroTypeOverride != nullptr)
    {
        playerIntro = this->PlayerIntroTypeOverride.get_Value();
    }
    else if (session->FirstLevel && session->StartedFromBeginning && session->JustStarted)
    {
        if (session->Area.Mode == Celeste::AreaMode::CSide)
        {
            playerIntro = Celeste::Player::IntroTypes::WalkInRight;
        }
        else
        {
            playerIntro = AreaData::Get(this->get_Level())->IntroType;
        }
    }
    else
    {
        playerIntro = Celeste::Player::IntroTypes::Respawn;
    }
    this->get_Level()->LoadLevel(playerIntro, true);
    this->get_Level()->Session->JustStarted = false;
    if (Engine::get_Scene() == this)
    {
        Engine::set_Scene(this->get_Level());
    }
}

void LevelLoader::Update()
{
    Monocle::Scene::Update();
    if (this->get_Loaded() && !this->started)
    {
        this->StartLevel();
    }
}

LevelLoader::~LevelLoader()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LevelLoader::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::LevelLoader::PlayerIntroTypeOverride", this->PlayerIntroTypeOverride);
    result.Add("Celeste::LevelLoader::pr_Level", this->pr_Level);
    result.Add("Celeste::LevelLoader::session", this->session);
    result.Add("Celeste::LevelLoader::startPosition", this->startPosition);
}
#endif

} // namespace Celeste
