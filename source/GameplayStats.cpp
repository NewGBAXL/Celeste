#include "GameplayStats.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>
#include <system/array.h>
#include <cstdint>

#include "Tags.h"
#include "SaveData.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "ModeProperties.h"
#include "LevelData.h"
#include "Level.h"
#include "GFX.h"
#include "EntityID.h"
#include "EntityData.h"
#include "CheckpointData.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaKey.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2074419664u, ::Celeste::GameplayStats, ThisTypeBaseTypesInfo);

GameplayStats::GameplayStats() : DrawLerp(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-101);
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::Global) | BitTag::to_Int32(Tags::PauseUpdate) | BitTag::to_Int32(Tags::TransitionUpdate)));
}

void GameplayStats::Update()
{
    Monocle::Entity::Update();
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    this->DrawLerp = Calc::Approach(this->DrawLerp, (float)((level->Paused && level->PauseMainMenuOpen && level->Wipe == nullptr) ? 1 : 0), Engine::get_DeltaTime() * 8.f);
}

void GameplayStats::Render()
{
    if (this->DrawLerp <= 0.f)
    {
        return;
    }
    float num = Ease::CubeOut(this->DrawLerp);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    AreaKey area = level->Session->Area;
    System::SharedPtr<AreaModeStats> areaModeStats = SaveData::Instance->Areas->idx_get(area.ID)->Modes[(int32_t)area.Mode];
    if (areaModeStats->Completed || SaveData::Instance->CheatMode || SaveData::Instance->DebugMode)
    {
        System::SharedPtr<ModeProperties> modeProperties = AreaData::Get(area)->Mode[(int32_t)area.Mode];
        int32_t totalStrawberries = modeProperties->TotalStrawberries;
        int32_t num2 = 32;
        int32_t num3 = (totalStrawberries - 1) * num2;
        int32_t num4 = (totalStrawberries > 0 && modeProperties->Checkpoints != nullptr) ? (modeProperties->Checkpoints->get_Length() * num2) : 0;
        Microsoft::Xna::Framework::Vector2 vector((float)((1920 - num3 - num4) / 2), 1016.f + (1.f - num) * 80.f);
        if (totalStrawberries > 0)
        {
            int32_t num5 = (modeProperties->Checkpoints == nullptr) ? 1 : (modeProperties->Checkpoints->get_Length() + 1);
            for (int32_t i = 0; i < num5; i++)
            {
                int32_t num6 = (i == 0) ? modeProperties->StartStrawberries : modeProperties->Checkpoints[i - 1]->Strawberries;
                for (int32_t j = 0; j < num6; j++)
                {
                    System::SharedPtr<EntityData> entityData = modeProperties->StrawberriesByCheckpoint[i][j];
                    if (entityData != nullptr)
                    {
                        bool flag = false;
                        
                        {
                            auto entityID_enumerator = (level->Session->Strawberries)->GetEnumerator();
                            while (entityID_enumerator->MoveNext())
                            {
                                auto&& entityID = entityID_enumerator->get_Current();
                                
                                if (entityData->ID == entityID.ID && entityData->Level->Name == entityID.Level)
                                {
                                    flag = true;
                                }
                            }
                        }
                        System::SharedPtr<MTexture> mtexture = GFX::Gui->idx_get(u"dot");
                        if (flag)
                        {
                            if (area.Mode == Celeste::AreaMode::CSide)
                            {
                                mtexture->DrawOutlineCentered(vector, Calc::HexToColor(u"f2ff30"), 1.5f);
                            }
                            else
                            {
                                mtexture->DrawOutlineCentered(vector, Calc::HexToColor(u"ff3040"), 1.5f);
                            }
                        }
                        else
                        {
                            bool flag2 = false;
                            
                            {
                                auto entityID2_enumerator = (areaModeStats->Strawberries)->GetEnumerator();
                                while (entityID2_enumerator->MoveNext())
                                {
                                    auto&& entityID2 = entityID2_enumerator->get_Current();
                                    
                                    if (entityData->ID == entityID2.ID && entityData->Level->Name == entityID2.Level)
                                    {
                                        flag2 = true;
                                    }
                                }
                            }
                            if (flag2)
                            {
                                mtexture->DrawOutlineCentered(vector, Calc::HexToColor(u"4193ff"), 1.f);
                            }
                            else
                            {
                                Draw::Rect(vector.X - (float)mtexture->get_ClipRect().Width * 0.5f, vector.Y - 4.f, (float)mtexture->get_ClipRect().Width, 8.f, Microsoft::Xna::Framework::Color::get_DarkGray());
                            }
                        }
                        vector.X += (float)num2;
                    }
                }
                if (modeProperties->Checkpoints != nullptr && i < modeProperties->Checkpoints->get_Length())
                {
                    Draw::Rect(vector.X - 3.f, vector.Y - 16.f, 6.f, 32.f, Microsoft::Xna::Framework::Color::get_DarkGray());
                    vector.X += (float)num2;
                }
            }
        }
    }
}

GameplayStats::~GameplayStats()
{
}

} // namespace Celeste
