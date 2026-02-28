#include "AreaData.h"

#include <xml/xml_element.h>
#include <xml/xml_document.h>
#include <system/type_info.h>
#include <system/string_comparison.h>
#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/io/path.h>
#include <system/enum.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>

#include "WindWipe.h"
#include "TempleEndingMusicHandler.h"
#include "StarfieldWipe.h"
#include "SeekerEffectsController.h"
#include "PlayerInventory.h"
#include "OldSiteChaseMusicHandler.h"
#include "MountainWipe.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "ModeProperties.h"
#include "MapData.h"
#include "Language.h"
#include "KeyDoorWipe.h"
#include "HeartWipe.h"
#include "GFX.h"
#include "FallWipe.h"
#include "DropWipe.h"
#include "DreamWipe.h"
#include "Dialog.h"
#include "CurtainWipe.h"
#include "CheckpointData.h"
#include "AudioTrackState.h"
#include "AudioState.h"
#include "AreaKey.h"
#include "AngledWipe.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4199651584u, ::Celeste::AreaData, ThisTypeBaseTypesInfo);

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> AreaData::Areas;

System::SharedPtr<System::Xml::XmlElement> AreaData::get_CompleteScreenXml()
{
    return GFX::CompleteScreensXml->idx_get(u"Screens")->idx_get(this->CompleteScreenName);
}

System::SharedPtr<ModeProperties> AreaData::GetMode(AreaKey area)
{
    return AreaData::GetMode(area.ID, area.Mode);
}

System::SharedPtr<ModeProperties> AreaData::GetMode(int32_t id, AreaMode mode /* = Celeste::AreaMode::Normal*/)
{
    return AreaData::Areas->idx_get(id)->Mode[(int32_t)mode];
}

void AreaData::_anonymous_method_0(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete)
{
    System::MakeObject<CurtainWipe>(scene, wipeIn, onComplete);
}

void AreaData::_anonymous_method_1(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete)
{
    System::MakeObject<AngledWipe>(scene, wipeIn, onComplete);
}

void AreaData::_anonymous_method_2(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete)
{
    System::MakeObject<DreamWipe>(scene, wipeIn, onComplete);
}

void AreaData::_anonymous_method_3(System::SharedPtr<Level> level)
{
    if (static_cast<AreaMode>(level->Session->Area->Mode) == Celeste::AreaMode::Normal)
    {
        level->Add(System::MakeObject<OldSiteChaseMusicHandler>());
    }
}

void AreaData::_anonymous_method_4(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete)
{
    System::MakeObject<KeyDoorWipe>(scene, wipeIn, onComplete);
}

void AreaData::_anonymous_method_5(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete)
{
    System::MakeObject<WindWipe>(scene, wipeIn, onComplete);
}

void AreaData::_anonymous_method_6(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete)
{
    System::MakeObject<DropWipe>(scene, wipeIn, onComplete);
}

void AreaData::_anonymous_method_7(System::SharedPtr<Level> level)
{
    level->Add(System::MakeObject<SeekerEffectsController>());
    if (static_cast<AreaMode>(level->Session->Area->Mode) == Celeste::AreaMode::Normal)
    {
        level->Add(System::MakeObject<TempleEndingMusicHandler>());
    }
}

void AreaData::_anonymous_method_8(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete)
{
    System::MakeObject<FallWipe>(scene, wipeIn, onComplete);
}

void AreaData::_anonymous_method_9(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete)
{
    System::MakeObject<MountainWipe>(scene, wipeIn, onComplete);
}

void AreaData::_anonymous_method_10(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete)
{
    System::MakeObject<CurtainWipe>(scene, wipeIn, onComplete);
}

void AreaData::_anonymous_method_11(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete)
{
    System::MakeObject<HeartWipe>(scene, wipeIn, onComplete);
}

void AreaData::_anonymous_method_12(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete)
{
    System::MakeObject<StarfieldWipe>(scene, wipeIn, onComplete);
}

void AreaData::Load()
{
    AreaData::Areas = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<AreaData>>>();
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> areas = AreaData::Areas;
    System::SharedPtr<AreaData> areaData = System::MakeObject<AreaData>();
    areaData->Name = u"area_0";
    areaData->Icon = u"areas/intro";
    areaData->Interlude = true;
    areaData->CompleteScreenName.reset();
    System::SharedPtr<AreaData> areaData2 = areaData;
    System::ArrayPtr<System::SharedPtr<ModeProperties>> array = System::MakeArray<System::SharedPtr<Celeste::ModeProperties>>(3);
    array[0] = [&]{ auto tmp_0 = System::MakeObject<ModeProperties>(); tmp_0->PoemID = nullptr; tmp_0->Path = u"0-Intro"; tmp_0->Checkpoints = nullptr; tmp_0->Inventory = PlayerInventory::Prologue; tmp_0->AudioState = System::MakeObject<AudioState>(u"event:/music/lvl0/intro", u"event:/env/amb/00_prologue"); return tmp_0; }();
    areaData2->Mode = array;
    areaData->TitleBaseColor = Calc::HexToColor(u"383838");
    areaData->TitleAccentColor = Calc::HexToColor(u"50AFAE");
    areaData->TitleTextColor = Microsoft::Xna::Framework::Color::get_White();
    areaData->IntroType = Celeste::Player::IntroTypes::WalkInRight;
    areaData->Dreaming = false;
    areaData->ColorGrade.reset();
    areaData->Wipe = &AreaData::_anonymous_method_0;
    areaData->DarknessAlpha = 0.05f;
    areaData->BloomBase = 0.f;
    areaData->BloomStrength = 1.f;
    areaData->OnLevelBegin = nullptr;
    areaData->Jumpthru = u"wood";
    areas->Add(areaData);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> areas2 = AreaData::Areas;
    areaData = System::MakeObject<AreaData>();
    areaData->Name = u"area_1";
    areaData->Icon = u"areas/city";
    areaData->Interlude = false;
    areaData->CanFullClear = true;
    areaData->CompleteScreenName = u"ForsakenCity";
    areaData->CassetteCheckpointIndex = 2;
    areaData->Mode = System::MakeArray<System::SharedPtr<Celeste::ModeProperties>>({[&]{ auto tmp_1 = System::MakeObject<ModeProperties>(); tmp_1->PoemID = u"fc"; tmp_1->Path = u"1-ForsakenCity"; tmp_1->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"6", u"checkpoint_1_0", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"9b", u"checkpoint_1_1", nullptr, false, nullptr)}); tmp_1->Inventory = PlayerInventory::Default; tmp_1->AudioState = System::MakeObject<AudioState>(u"event:/music/lvl1/main", u"event:/env/amb/01_main"); return tmp_1; }(), [&]{ auto tmp_2 = System::MakeObject<ModeProperties>(); tmp_2->PoemID = u"fcr"; tmp_2->Path = u"1H-ForsakenCity"; tmp_2->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"04", u"checkpoint_1h_0", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"08", u"checkpoint_1h_1", nullptr, false, nullptr)}); tmp_2->Inventory = PlayerInventory::Default; tmp_2->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/01_forsaken_city", u"event:/env/amb/01_main"); return tmp_2; }(), [&]{ auto tmp_3 = System::MakeObject<ModeProperties>(); tmp_3->Path = u"1X-ForsakenCity"; tmp_3->Checkpoints = nullptr; tmp_3->Inventory = PlayerInventory::Default; tmp_3->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/01_forsaken_city", u"event:/env/amb/01_main"); return tmp_3; }()});
    areaData->TitleBaseColor = Calc::HexToColor(u"6c7c81");
    areaData->TitleAccentColor = Calc::HexToColor(u"2f344b");
    areaData->TitleTextColor = Microsoft::Xna::Framework::Color::get_White();
    areaData->IntroType = Celeste::Player::IntroTypes::Jump;
    areaData->Dreaming = false;
    areaData->ColorGrade.reset();
    areaData->Wipe = &AreaData::_anonymous_method_1;
    areaData->DarknessAlpha = 0.05f;
    areaData->BloomBase = 0.f;
    areaData->BloomStrength = 1.f;
    areaData->OnLevelBegin = nullptr;
    areaData->Jumpthru = u"wood";
    areaData->CassseteNoteColor = Calc::HexToColor(u"33a9ee");
    areaData->CassetteSong = u"event:/music/cassette/01_forsaken_city";
    areas2->Add(areaData);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> areas3 = AreaData::Areas;
    areaData = System::MakeObject<AreaData>();
    areaData->Name = u"area_2";
    areaData->Icon = u"areas/oldsite";
    areaData->Interlude = false;
    areaData->CanFullClear = true;
    areaData->CompleteScreenName = u"OldSite";
    areaData->CassetteCheckpointIndex = 0;
    areaData->Mode = System::MakeArray<System::SharedPtr<Celeste::ModeProperties>>({[&]{ auto tmp_4 = System::MakeObject<ModeProperties>(); tmp_4->PoemID = u"os"; tmp_4->Path = u"2-OldSite"; tmp_4->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"3", u"checkpoint_2_0", System::Nullable<PlayerInventory>(PlayerInventory::Default), true, nullptr), System::MakeObject<CheckpointData>(u"end_3", u"checkpoint_2_1", nullptr, false, nullptr)}); tmp_4->Inventory = PlayerInventory::OldSite; tmp_4->AudioState = System::MakeObject<AudioState>(u"event:/music/lvl2/beginning", u"event:/env/amb/02_dream"); return tmp_4; }(), [&]{ auto tmp_5 = System::MakeObject<ModeProperties>(); tmp_5->PoemID = u"osr"; tmp_5->Path = u"2H-OldSite"; tmp_5->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"03", u"checkpoint_2h_0", nullptr, true, nullptr), System::MakeObject<CheckpointData>(u"08b", u"checkpoint_2h_1", nullptr, true, nullptr)}); tmp_5->Inventory = PlayerInventory::Default; tmp_5->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/02_old_site", u"event:/env/amb/02_dream"); return tmp_5; }(), [&]{ auto tmp_6 = System::MakeObject<ModeProperties>(); tmp_6->Path = u"2X-OldSite"; tmp_6->Checkpoints = nullptr; tmp_6->Inventory = PlayerInventory::Default; tmp_6->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/02_old_site", u"event:/env/amb/02_dream"); return tmp_6; }()});
    areaData->TitleBaseColor = Calc::HexToColor(u"247F35");
    areaData->TitleAccentColor = Calc::HexToColor(u"E4EF69");
    areaData->TitleTextColor = Microsoft::Xna::Framework::Color::get_White();
    areaData->IntroType = Celeste::Player::IntroTypes::WakeUp;
    areaData->Dreaming = true;
    areaData->ColorGrade = u"oldsite";
    areaData->Wipe = &AreaData::_anonymous_method_2;
    areaData->DarknessAlpha = 0.15f;
    areaData->BloomBase = 0.5f;
    areaData->BloomStrength = 1.f;
    areaData->OnLevelBegin = &AreaData::_anonymous_method_3;
    areaData->Jumpthru = u"wood";
    areaData->CassseteNoteColor = Calc::HexToColor(u"33eea2");
    areaData->CassetteSong = u"event:/music/cassette/02_old_site";
    areas3->Add(areaData);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> areas4 = AreaData::Areas;
    areaData = System::MakeObject<AreaData>();
    areaData->Name = u"area_3";
    areaData->Icon = u"areas/resort";
    areaData->Interlude = false;
    areaData->CanFullClear = true;
    areaData->CompleteScreenName = u"CelestialResort";
    areaData->CassetteCheckpointIndex = 2;
    areaData->Mode = System::MakeArray<System::SharedPtr<Celeste::ModeProperties>>({[&]{ auto tmp_7 = System::MakeObject<ModeProperties>(); tmp_7->PoemID = u"cr"; tmp_7->Path = u"3-CelestialResort"; tmp_7->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({[&]{ auto tmp_8 = System::MakeObject<CheckpointData>(u"08-a", u"checkpoint_3_0", nullptr, false, nullptr); tmp_8->AudioState = System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/music/lvl3/explore")->SetProgress(3), System::MakeObject<AudioTrackState>(u"event:/env/amb/03_interior")); return tmp_8; }(), [&]{ auto tmp_9 = System::MakeObject<CheckpointData>(u"09-d", u"checkpoint_3_1", nullptr, false, nullptr); tmp_9->AudioState = System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/music/lvl3/clean")->SetProgress(3), System::MakeObject<AudioTrackState>(u"event:/env/amb/03_interior")); return tmp_9; }(), System::MakeObject<CheckpointData>(u"00-d", u"checkpoint_3_2", nullptr, false, nullptr)}); tmp_7->Inventory = PlayerInventory::Default; tmp_7->AudioState = System::MakeObject<AudioState>(u"event:/music/lvl3/intro", u"event:/env/amb/03_exterior"); return tmp_7; }(), [&]{ auto tmp_10 = System::MakeObject<ModeProperties>(); tmp_10->PoemID = u"crr"; tmp_10->Path = u"3H-CelestialResort"; tmp_10->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"06", u"checkpoint_3h_0", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"11", u"checkpoint_3h_1", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"16", u"checkpoint_3h_2", nullptr, false, nullptr)}); tmp_10->Inventory = PlayerInventory::Default; tmp_10->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/03_resort", u"event:/env/amb/03_exterior"); return tmp_10; }(), [&]{ auto tmp_11 = System::MakeObject<ModeProperties>(); tmp_11->Path = u"3X-CelestialResort"; tmp_11->Checkpoints = nullptr; tmp_11->Inventory = PlayerInventory::Default; tmp_11->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/03_resort", u"event:/env/amb/03_exterior"); return tmp_11; }()});
    areaData->TitleBaseColor = Calc::HexToColor(u"b93c27");
    areaData->TitleAccentColor = Calc::HexToColor(u"ffdd42");
    areaData->TitleTextColor = Microsoft::Xna::Framework::Color::get_White();
    areaData->IntroType = Celeste::Player::IntroTypes::WalkInRight;
    areaData->Dreaming = false;
    areaData->ColorGrade.reset();
    areaData->Wipe = &AreaData::_anonymous_method_4;
    areaData->DarknessAlpha = 0.15f;
    areaData->BloomBase = 0.f;
    areaData->BloomStrength = 1.f;
    areaData->OnLevelBegin = nullptr;
    areaData->Jumpthru = u"wood";
    areaData->CassseteNoteColor = Calc::HexToColor(u"eed933");
    areaData->CassetteSong = u"event:/music/cassette/03_resort";
    areas4->Add(areaData);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> areas5 = AreaData::Areas;
    areaData = System::MakeObject<AreaData>();
    areaData->Name = u"area_4";
    areaData->Icon = u"areas/cliffside";
    areaData->Interlude = false;
    areaData->CanFullClear = true;
    areaData->CompleteScreenName = u"Cliffside";
    areaData->CassetteCheckpointIndex = 0;
    areaData->TitleBaseColor = Calc::HexToColor(u"FF7F83");
    areaData->TitleAccentColor = Calc::HexToColor(u"6D54B7");
    areaData->TitleTextColor = Microsoft::Xna::Framework::Color::get_White();
    areaData->Mode = System::MakeArray<System::SharedPtr<Celeste::ModeProperties>>({[&]{ auto tmp_12 = System::MakeObject<ModeProperties>(); tmp_12->PoemID = u"cs"; tmp_12->Path = u"4-GoldenRidge"; tmp_12->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"b-00", u"checkpoint_4_0", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"c-00", u"checkpoint_4_1", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"d-00", u"checkpoint_4_2", nullptr, false, nullptr)}); tmp_12->Inventory = PlayerInventory::Default; tmp_12->AudioState = System::MakeObject<AudioState>(u"event:/music/lvl4/main", u"event:/env/amb/04_main"); return tmp_12; }(), [&]{ auto tmp_13 = System::MakeObject<ModeProperties>(); tmp_13->PoemID = u"csr"; tmp_13->Path = u"4H-GoldenRidge"; tmp_13->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"b-00", u"checkpoint_4h_0", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"c-00", u"checkpoint_4h_1", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"d-00", u"checkpoint_4h_2", nullptr, false, nullptr)}); tmp_13->Inventory = PlayerInventory::Default; tmp_13->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/04_cliffside", u"event:/env/amb/04_main"); return tmp_13; }(), [&]{ auto tmp_14 = System::MakeObject<ModeProperties>(); tmp_14->Path = u"4X-GoldenRidge"; tmp_14->Checkpoints = nullptr; tmp_14->Inventory = PlayerInventory::Default; tmp_14->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/04_cliffside", u"event:/env/amb/04_main"); return tmp_14; }()});
    areaData->IntroType = Celeste::Player::IntroTypes::WalkInRight;
    areaData->Dreaming = false;
    areaData->ColorGrade.reset();
    areaData->Wipe = &AreaData::_anonymous_method_5;
    areaData->DarknessAlpha = 0.1f;
    areaData->BloomBase = 0.25f;
    areaData->BloomStrength = 1.f;
    areaData->OnLevelBegin = nullptr;
    areaData->Jumpthru = u"cliffside";
    areaData->Spike = u"cliffside";
    areaData->CrumbleBlock = u"cliffside";
    areaData->WoodPlatform = u"cliffside";
    areaData->CassseteNoteColor = Calc::HexToColor(u"eb4bd9");
    areaData->CassetteSong = u"event:/music/cassette/04_cliffside";
    areas5->Add(areaData);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> areas6 = AreaData::Areas;
    areaData = System::MakeObject<AreaData>();
    areaData->Name = u"area_5";
    areaData->Icon = u"areas/temple";
    areaData->Interlude = false;
    areaData->CanFullClear = true;
    areaData->CompleteScreenName = u"MirrorTemple";
    areaData->CassetteCheckpointIndex = 1;
    areaData->Mode = System::MakeArray<System::SharedPtr<Celeste::ModeProperties>>({[&]{ auto tmp_15 = System::MakeObject<ModeProperties>(); tmp_15->PoemID = u"t"; tmp_15->Path = u"5-MirrorTemple"; tmp_15->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"b-00", u"checkpoint_5_0", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"c-00", u"checkpoint_5_1", nullptr, true, System::MakeObject<AudioState>(u"event:/music/lvl5/middle_temple", u"event:/env/amb/05_interior_dark")), System::MakeObject<CheckpointData>(u"d-00", u"checkpoint_5_2", nullptr, true, System::MakeObject<AudioState>(u"event:/music/lvl5/middle_temple", u"event:/env/amb/05_interior_dark")), System::MakeObject<CheckpointData>(u"e-00", u"checkpoint_5_3", nullptr, true, System::MakeObject<AudioState>(u"event:/music/lvl5/mirror", u"event:/env/amb/05_interior_dark"))}); tmp_15->Inventory = PlayerInventory::Default; tmp_15->AudioState = System::MakeObject<AudioState>(u"event:/music/lvl5/normal", u"event:/env/amb/05_interior_main"); return tmp_15; }(), [&]{ auto tmp_16 = System::MakeObject<ModeProperties>(); tmp_16->PoemID = u"tr"; tmp_16->Path = u"5H-MirrorTemple"; tmp_16->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"b-00", u"checkpoint_5h_0", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"c-00", u"checkpoint_5h_1", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"d-00", u"checkpoint_5h_2", nullptr, false, nullptr)}); tmp_16->Inventory = PlayerInventory::Default; tmp_16->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/05_mirror_temple", u"event:/env/amb/05_interior_main"); return tmp_16; }(), [&]{ auto tmp_17 = System::MakeObject<ModeProperties>(); tmp_17->Path = u"5X-MirrorTemple"; tmp_17->Checkpoints = nullptr; tmp_17->Inventory = PlayerInventory::Default; tmp_17->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/05_mirror_temple", u"event:/env/amb/05_interior_main"); return tmp_17; }()});
    areaData->TitleBaseColor = Calc::HexToColor(u"8314bc");
    areaData->TitleAccentColor = Calc::HexToColor(u"df72f9");
    areaData->TitleTextColor = Microsoft::Xna::Framework::Color::get_White();
    areaData->IntroType = Celeste::Player::IntroTypes::WakeUp;
    areaData->Dreaming = false;
    areaData->ColorGrade.reset();
    areaData->Wipe = &AreaData::_anonymous_method_6;
    areaData->DarknessAlpha = 0.15f;
    areaData->BloomBase = 0.f;
    areaData->BloomStrength = 1.f;
    areaData->OnLevelBegin = &AreaData::_anonymous_method_7;
    areaData->Jumpthru = u"temple";
    areaData->CassseteNoteColor = Calc::HexToColor(u"5a56e6");
    areaData->CobwebColor = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"9f2166")});
    areaData->CassetteSong = u"event:/music/cassette/05_mirror_temple";
    areas6->Add(areaData);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> areas7 = AreaData::Areas;
    areaData = System::MakeObject<AreaData>();
    areaData->Name = u"area_6";
    areaData->Icon = u"areas/reflection";
    areaData->Interlude = false;
    areaData->CanFullClear = true;
    areaData->CompleteScreenName = u"Fall";
    areaData->CassetteCheckpointIndex = 2;
    areaData->Mode = System::MakeArray<System::SharedPtr<Celeste::ModeProperties>>({[&]{ auto tmp_18 = System::MakeObject<ModeProperties>(); tmp_18->PoemID = u"tf"; tmp_18->Path = u"6-Reflection"; tmp_18->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"00", u"checkpoint_6_0", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"04", u"checkpoint_6_1", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"b-00", u"checkpoint_6_2", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"boss-00", u"checkpoint_6_3", nullptr, false, nullptr), [&]{ auto tmp_19 = System::MakeObject<CheckpointData>(u"after-00", u"checkpoint_6_4", System::Nullable<PlayerInventory>(PlayerInventory::CH6End), false, nullptr); tmp_19->Flags = [&]
    {
        auto collection_20 = System::MakeObject<System::Collections::Generic::HashSet<System::String>>();
        collection_20->Add(u"badeline_connection");
        return collection_20;
    }(); tmp_19->AudioState = System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/music/lvl6/badeline_acoustic")->Param(u"levelup", 2.f), System::MakeObject<AudioTrackState>(u"event:/env/amb/06_main")); return tmp_19; }()}); tmp_18->Inventory = PlayerInventory::Default; tmp_18->AudioState = System::MakeObject<AudioState>(u"event:/music/lvl6/main", u"event:/env/amb/06_main"); return tmp_18; }(), [&]{ auto tmp_21 = System::MakeObject<ModeProperties>(); tmp_21->PoemID = u"tfr"; tmp_21->Path = u"6H-Reflection"; tmp_21->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"b-00", u"checkpoint_6h_0", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"c-00", u"checkpoint_6h_1", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"d-00", u"checkpoint_6h_2", nullptr, false, nullptr)}); tmp_21->Inventory = PlayerInventory::Default; tmp_21->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/06_reflection", u"event:/env/amb/06_main"); return tmp_21; }(), [&]{ auto tmp_22 = System::MakeObject<ModeProperties>(); tmp_22->Path = u"6X-Reflection"; tmp_22->Checkpoints = nullptr; tmp_22->Inventory = PlayerInventory::Default; tmp_22->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/06_reflection", u"event:/env/amb/06_main"); return tmp_22; }()});
    areaData->TitleBaseColor = Calc::HexToColor(u"359FE0");
    areaData->TitleAccentColor = Calc::HexToColor(u"3C5CBC");
    areaData->TitleTextColor = Microsoft::Xna::Framework::Color::get_White();
    areaData->IntroType = Celeste::Player::IntroTypes::None;
    areaData->Dreaming = false;
    areaData->ColorGrade = u"reflection";
    areaData->Wipe = &AreaData::_anonymous_method_8;
    areaData->DarknessAlpha = 0.2f;
    areaData->BloomBase = 0.2f;
    areaData->BloomStrength = 1.f;
    areaData->OnLevelBegin = nullptr;
    areaData->Jumpthru = u"reflection";
    areaData->Spike = u"reflection";
    areaData->CassseteNoteColor = Calc::HexToColor(u"56e6dd");
    areaData->CassetteSong = u"event:/music/cassette/06_reflection";
    areas7->Add(areaData);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> areas8 = AreaData::Areas;
    areaData = System::MakeObject<AreaData>();
    areaData->Name = u"area_7";
    areaData->Icon = u"areas/summit";
    areaData->Interlude = false;
    areaData->CanFullClear = true;
    areaData->CompleteScreenName = u"Summit";
    areaData->CassetteCheckpointIndex = 3;
    areaData->Mode = System::MakeArray<System::SharedPtr<Celeste::ModeProperties>>({[&]{ auto tmp_23 = System::MakeObject<ModeProperties>(); tmp_23->PoemID = u"ts"; tmp_23->Path = u"7-Summit"; tmp_23->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"b-00", u"checkpoint_7_0", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/music/lvl7/main")->SetProgress(1), nullptr)), System::MakeObject<CheckpointData>(u"c-00", u"checkpoint_7_1", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/music/lvl7/main")->SetProgress(2), nullptr)), System::MakeObject<CheckpointData>(u"d-00", u"checkpoint_7_2", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/music/lvl7/main")->SetProgress(3), nullptr)), System::MakeObject<CheckpointData>(u"e-00b", u"checkpoint_7_3", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/music/lvl7/main")->SetProgress(4), nullptr)), System::MakeObject<CheckpointData>(u"f-00", u"checkpoint_7_4", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/music/lvl7/main")->SetProgress(5), nullptr)), System::MakeObject<CheckpointData>(u"g-00", u"checkpoint_7_5", nullptr, false, System::MakeObject<AudioState>(u"event:/music/lvl7/final_ascent", nullptr))}); tmp_23->Inventory = PlayerInventory::TheSummit; tmp_23->AudioState = System::MakeObject<AudioState>(u"event:/music/lvl7/main", nullptr); return tmp_23; }(), [&]{ auto tmp_24 = System::MakeObject<ModeProperties>(); tmp_24->PoemID = u"tsr"; tmp_24->Path = u"7H-Summit"; tmp_24->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"b-00", u"checkpoint_7H_0", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"c-01", u"checkpoint_7H_1", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"d-00", u"checkpoint_7H_2", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"e-00", u"checkpoint_7H_3", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"f-00", u"checkpoint_7H_4", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"g-00", u"checkpoint_7H_5", nullptr, false, nullptr)}); tmp_24->Inventory = PlayerInventory::TheSummit; tmp_24->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/07_summit", nullptr); return tmp_24; }(), [&]{ auto tmp_25 = System::MakeObject<ModeProperties>(); tmp_25->Path = u"7X-Summit"; tmp_25->Checkpoints = nullptr; tmp_25->Inventory = PlayerInventory::TheSummit; tmp_25->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/07_summit", nullptr); return tmp_25; }()});
    areaData->TitleBaseColor = Calc::HexToColor(u"FFD819");
    areaData->TitleAccentColor = Calc::HexToColor(u"197DB7");
    areaData->TitleTextColor = Microsoft::Xna::Framework::Color::get_Black();
    areaData->IntroType = Celeste::Player::IntroTypes::None;
    areaData->Dreaming = false;
    areaData->ColorGrade.reset();
    areaData->Wipe = &AreaData::_anonymous_method_9;
    areaData->DarknessAlpha = 0.05f;
    areaData->BloomBase = 0.2f;
    areaData->BloomStrength = 1.f;
    areaData->OnLevelBegin = nullptr;
    areaData->Jumpthru = u"temple";
    areaData->Spike = u"outline";
    areaData->CassseteNoteColor = Calc::HexToColor(u"e69156");
    areaData->CassetteSong = u"event:/music/cassette/07_summit";
    areas8->Add(areaData);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> areas9 = AreaData::Areas;
    areaData = System::MakeObject<AreaData>();
    areaData->Name = u"area_8";
    areaData->Icon = u"areas/intro";
    areaData->Interlude = true;
    areaData->CompleteScreenName.reset();
    areaData->CassetteCheckpointIndex = 1;
    System::SharedPtr<AreaData> areaData3 = areaData;
    System::ArrayPtr<System::SharedPtr<ModeProperties>> array2 = System::MakeArray<System::SharedPtr<Celeste::ModeProperties>>(3);
    array2[0] = [&]{ auto tmp_26 = System::MakeObject<ModeProperties>(); tmp_26->PoemID = nullptr; tmp_26->Path = u"8-Epilogue"; tmp_26->Checkpoints = nullptr; tmp_26->Inventory = PlayerInventory::TheSummit; tmp_26->AudioState = System::MakeObject<AudioState>(u"event:/music/lvl8/main", u"event:/env/amb/00_prologue"); return tmp_26; }();
    areaData3->Mode = array2;
    areaData->TitleBaseColor = Calc::HexToColor(u"383838");
    areaData->TitleAccentColor = Calc::HexToColor(u"50AFAE");
    areaData->TitleTextColor = Microsoft::Xna::Framework::Color::get_White();
    areaData->IntroType = Celeste::Player::IntroTypes::WalkInLeft;
    areaData->Dreaming = false;
    areaData->ColorGrade.reset();
    areaData->Wipe = &AreaData::_anonymous_method_10;
    areaData->DarknessAlpha = 0.05f;
    areaData->BloomBase = 0.f;
    areaData->BloomStrength = 1.f;
    areaData->OnLevelBegin = nullptr;
    areaData->Jumpthru = u"wood";
    areas9->Add(areaData);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> areas10 = AreaData::Areas;
    areaData = System::MakeObject<AreaData>();
    areaData->Name = u"area_9";
    areaData->Icon = u"areas/core";
    areaData->Interlude = false;
    areaData->CanFullClear = true;
    areaData->CompleteScreenName = u"Core";
    areaData->CassetteCheckpointIndex = 3;
    areaData->Mode = System::MakeArray<System::SharedPtr<Celeste::ModeProperties>>({[&]{ auto tmp_27 = System::MakeObject<ModeProperties>(); tmp_27->PoemID = u"mc"; tmp_27->Path = u"9-Core"; tmp_27->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"a-00", u"checkpoint_8_0", nullptr, false, nullptr), [&]{ auto tmp_28 = System::MakeObject<CheckpointData>(u"c-00", u"checkpoint_8_1", nullptr, false, nullptr); tmp_28->CoreMode = System::Nullable<Session::CoreModes>(Celeste::Session::CoreModes::Cold); return tmp_28; }(), System::MakeObject<CheckpointData>(u"d-00", u"checkpoint_8_2", nullptr, false, nullptr)}); tmp_27->Inventory = PlayerInventory::Core; tmp_27->AudioState = System::MakeObject<AudioState>(u"event:/music/lvl9/main", u"event:/env/amb/09_main"); tmp_27->IgnoreLevelAudioLayerData = true; return tmp_27; }(), [&]{ auto tmp_29 = System::MakeObject<ModeProperties>(); tmp_29->PoemID = u"mcr"; tmp_29->Path = u"9H-Core"; tmp_29->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"a-00", u"checkpoint_8H_0", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"b-00", u"checkpoint_8H_1", nullptr, false, nullptr), System::MakeObject<CheckpointData>(u"c-01", u"checkpoint_8H_2", nullptr, false, nullptr)}); tmp_29->Inventory = PlayerInventory::Core; tmp_29->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/09_core", u"event:/env/amb/09_main"); return tmp_29; }(), [&]{ auto tmp_30 = System::MakeObject<ModeProperties>(); tmp_30->Path = u"9X-Core"; tmp_30->Checkpoints = nullptr; tmp_30->Inventory = PlayerInventory::Core; tmp_30->AudioState = System::MakeObject<AudioState>(u"event:/music/remix/09_core", u"event:/env/amb/09_main"); return tmp_30; }()});
    areaData->TitleBaseColor = Calc::HexToColor(u"761008");
    areaData->TitleAccentColor = Calc::HexToColor(u"E0201D");
    areaData->TitleTextColor = Microsoft::Xna::Framework::Color::get_White();
    areaData->IntroType = Celeste::Player::IntroTypes::WalkInRight;
    areaData->Dreaming = false;
    areaData->ColorGrade.reset();
    areaData->Wipe = &AreaData::_anonymous_method_11;
    areaData->DarknessAlpha = 0.05f;
    areaData->BloomBase = 0.f;
    areaData->BloomStrength = 1.f;
    areaData->OnLevelBegin = nullptr;
    areaData->Jumpthru = u"core";
    areaData->CassseteNoteColor = Calc::HexToColor(u"e6566a");
    areaData->CassetteSong = u"event:/music/cassette/09_core";
    areaData->CoreMode = Celeste::Session::CoreModes::Hot;
    areas10->Add(areaData);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaData>>> areas11 = AreaData::Areas;
    areaData = System::MakeObject<AreaData>();
    areaData->Name = u"area_10";
    areaData->Icon = u"areas/farewell";
    areaData->Interlude = false;
    areaData->CanFullClear = false;
    areaData->IsFinal = true;
    areaData->CompleteScreenName = u"Core";
    areaData->CassetteCheckpointIndex = -1;
    areaData->Mode = System::MakeArray<System::SharedPtr<Celeste::ModeProperties>>({[&]{ auto tmp_31 = System::MakeObject<ModeProperties>(); tmp_31->PoemID = u"fw"; tmp_31->Path = u"LostLevels"; tmp_31->Checkpoints = System::MakeArray<System::SharedPtr<Celeste::CheckpointData>>({System::MakeObject<CheckpointData>(u"a-00", u"checkpoint_9_0", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/new_content/music/lvl10/part01")->SetProgress(1), nullptr)), System::MakeObject<CheckpointData>(u"c-00", u"checkpoint_9_1", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/new_content/music/lvl10/part01")->SetProgress(1), nullptr)), System::MakeObject<CheckpointData>(u"e-00z", u"checkpoint_9_2", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/new_content/music/lvl10/part02"), nullptr)), System::MakeObject<CheckpointData>(u"f-door", u"checkpoint_9_3", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/new_content/music/lvl10/intermission_heartgroove"), nullptr)), System::MakeObject<CheckpointData>(u"h-00b", u"checkpoint_9_4", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/new_content/music/lvl10/part03"), nullptr)), [&]{ auto tmp_32 = System::MakeObject<CheckpointData>(u"i-00", u"checkpoint_9_5", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/new_content/music/lvl10/cassette_rooms")->Param(u"sixteenth_note", 7.f), nullptr)); tmp_32->ColorGrade = u"feelingdown"; return tmp_32; }(), [&]{ auto tmp_33 = System::MakeObject<CheckpointData>(u"j-00", u"checkpoint_9_6", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/new_content/music/lvl10/cassette_rooms")->Param(u"sixteenth_note", 7.f)->SetProgress(3), nullptr)); tmp_33->ColorGrade = u"feelingdown"; return tmp_33; }(), System::MakeObject<CheckpointData>(u"j-16", u"checkpoint_9_7", nullptr, false, System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/new_content/music/lvl10/final_run")->SetProgress(3), nullptr))}); tmp_31->Inventory = PlayerInventory::Farewell; tmp_31->AudioState = System::MakeObject<AudioState>(System::MakeObject<AudioTrackState>(u"event:/new_content/music/lvl10/part01")->SetProgress(1), System::MakeObject<AudioTrackState>(u"event:/env/amb/00_prologue")); return tmp_31; }()});
    areaData->TitleBaseColor = Calc::HexToColor(u"240d7c");
    areaData->TitleAccentColor = Calc::HexToColor(u"FF6AA9");
    areaData->TitleTextColor = Microsoft::Xna::Framework::Color::get_White();
    areaData->IntroType = Celeste::Player::IntroTypes::ThinkForABit;
    areaData->Dreaming = false;
    areaData->ColorGrade.reset();
    areaData->Wipe = &AreaData::_anonymous_method_12;
    areaData->DarknessAlpha = 0.05f;
    areaData->BloomBase = 0.5f;
    areaData->BloomStrength = 1.f;
    areaData->OnLevelBegin = nullptr;
    areaData->Jumpthru = u"wood";
    areaData->CassseteNoteColor = Calc::HexToColor(u"e6566a");
    areaData->CassetteSong.reset();
    areaData->CobwebColor = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"42c192"), Calc::HexToColor(u"af36a8"), Calc::HexToColor(u"3474a6")});
    areas11->Add(areaData);
    int32_t num = System::Enum<AreaMode>::GetNames()->get_Length();
    for (int32_t i = 0; i < AreaData::Areas->get_Count(); i++)
    {
        AreaData::Areas->idx_get(i)->ID = i;
        AreaData::Areas->idx_get(i)->Mode[0]->MapData = System::MakeObject<MapData>(AreaKey(i, Celeste::AreaMode::Normal));
        if (!AreaData::Areas->idx_get(i)->Interlude)
        {
            for (int32_t j = 1; j < num; j++)
            {
                if (AreaData::Areas->idx_get(i)->HasMode((AreaMode)j))
                {
                    AreaData::Areas->idx_get(i)->Mode[j]->MapData = System::MakeObject<MapData>(AreaKey(i, (AreaMode)j));
                }
            }
        }
    }
    AreaData::ReloadMountainViews();
}

void AreaData::ReloadMountainViews()
{
    auto obj_enumerator = (Calc::LoadXML(System::IO::Path::Combine(Engine::get_ContentDirectory(), u"Overworld", u"AreaViews.xml"))->idx_get(u"Views"))->GetEnumerator();
    while (obj_enumerator->MoveNext())
    {
        auto&& obj = obj_enumerator->get_Current();
        
        System::SharedPtr<System::Xml::XmlElement> xmlElement = System::ExplicitCast<System::Xml::XmlElement>(obj);
        int32_t num = Calc::AttrInt(xmlElement, u"id");
        if (num >= 0 && num < AreaData::Areas->get_Count())
        {
            Microsoft::Xna::Framework::Vector3 pos = Calc::AttrVector3(xmlElement->idx_get(u"Idle"), u"position");
            Microsoft::Xna::Framework::Vector3 target = Calc::AttrVector3(xmlElement->idx_get(u"Idle"), u"target");
            AreaData::Areas->idx_get(num)->MountainIdle = MountainCamera(pos, target);
            pos = Calc::AttrVector3(xmlElement->idx_get(u"Select"), u"position");
            target = Calc::AttrVector3(xmlElement->idx_get(u"Select"), u"target");
            AreaData::Areas->idx_get(num)->MountainSelect = MountainCamera(pos, target);
            pos = Calc::AttrVector3(xmlElement->idx_get(u"Zoom"), u"position");
            target = Calc::AttrVector3(xmlElement->idx_get(u"Zoom"), u"target");
            AreaData::Areas->idx_get(num)->MountainZoom = MountainCamera(pos, target);
            if (xmlElement->idx_get(u"Cursor") != nullptr)
            {
                AreaData::Areas->idx_get(num)->MountainCursor = Calc::AttrVector3(xmlElement->idx_get(u"Cursor"), u"position");
            }
            AreaData::Areas->idx_get(num)->MountainState = Calc::AttrInt(xmlElement, u"state", 0);
        }
    }
}

bool AreaData::IsPoemRemix(System::String id)
{
    
    {
        auto areaData_enumerator = (AreaData::Areas)->GetEnumerator();
        while (areaData_enumerator->MoveNext())
        {
            auto&& areaData = areaData_enumerator->get_Current();
            
            if (areaData->Mode->get_Length() > 1 && areaData->Mode[1] != nullptr && !System::String::IsNullOrEmpty(areaData->Mode[1]->PoemID) && areaData->Mode[1]->PoemID.Equals(id, System::StringComparison::OrdinalIgnoreCase))
            {
                return true;
            }
        }
    }
    return false;
}

int32_t AreaData::GetCheckpointID(AreaKey area, System::String level)
{
    System::ArrayPtr<System::SharedPtr<CheckpointData>> checkpoints = AreaData::Areas->idx_get(area.ID)->Mode[(int32_t)area.Mode]->Checkpoints;
    if (checkpoints != nullptr)
    {
        for (int32_t i = 0; i < checkpoints->get_Length(); i++)
        {
            if (System::ObjectExt::Equals(checkpoints[i]->Level, level))
            {
                return i;
            }
        }
    }
    return -1;
}

System::SharedPtr<CheckpointData> AreaData::GetCheckpoint(AreaKey area, System::String level)
{
    System::ArrayPtr<System::SharedPtr<CheckpointData>> checkpoints = AreaData::Areas->idx_get(area.ID)->Mode[(int32_t)area.Mode]->Checkpoints;
    if (level != nullptr && checkpoints != nullptr)
    {
        for (System::SharedPtr<CheckpointData> checkpointData : checkpoints)
        {
            if (System::ObjectExt::Equals(checkpointData->Level, level))
            {
                return checkpointData;
            }
        }
        
    }
    return nullptr;
}

System::String AreaData::GetCheckpointName(AreaKey area, System::String level)
{
    if (System::String::IsNullOrEmpty(level))
    {
        return u"START";
    }
    System::SharedPtr<CheckpointData> checkpoint = AreaData::GetCheckpoint(area, level);
    if (checkpoint != nullptr)
    {
        return Dialog::Clean(checkpoint->Name, nullptr);
    }
    return nullptr;
}

PlayerInventory AreaData::GetCheckpointInventory(AreaKey area, System::String level)
{
    System::SharedPtr<CheckpointData> checkpoint = AreaData::GetCheckpoint(area, level);
    if (checkpoint != nullptr && checkpoint->Inventory != nullptr)
    {
        return checkpoint->Inventory.get_Value();
    }
    return AreaData::Areas->idx_get(area.ID)->Mode[(int32_t)area.Mode]->Inventory;
}

bool AreaData::GetCheckpointDreaming(AreaKey area, System::String level)
{
    System::SharedPtr<CheckpointData> checkpoint = AreaData::GetCheckpoint(area, level);
    if (checkpoint != nullptr)
    {
        return checkpoint->Dreaming;
    }
    return AreaData::Areas->idx_get(area.ID)->Dreaming;
}

Session::CoreModes AreaData::GetCheckpointCoreMode(AreaKey area, System::String level)
{
    System::SharedPtr<CheckpointData> checkpoint = AreaData::GetCheckpoint(area, level);
    if (checkpoint != nullptr && checkpoint->CoreMode != nullptr)
    {
        return checkpoint->CoreMode.get_Value();
    }
    return AreaData::Areas->idx_get(area.ID)->CoreMode;
}

System::SharedPtr<AudioState> AreaData::GetCheckpointAudioState(AreaKey area, System::String level)
{
    System::SharedPtr<CheckpointData> checkpoint = AreaData::GetCheckpoint(area, level);
    if (checkpoint != nullptr)
    {
        return checkpoint->AudioState;
    }
    return nullptr;
}

System::String AreaData::GetCheckpointColorGrading(AreaKey area, System::String level)
{
    System::SharedPtr<CheckpointData> checkpoint = AreaData::GetCheckpoint(area, level);
    if (checkpoint != nullptr)
    {
        return checkpoint->ColorGrade;
    }
    return nullptr;
}

void AreaData::Unload()
{
    AreaData::Areas.reset();
}

System::SharedPtr<AreaData> AreaData::Get(System::SharedPtr<Monocle::Scene> scene)
{
    if (scene != nullptr && System::ObjectExt::Is<Level>(scene))
    {
        return AreaData::Areas->idx_get((System::AsCast<Celeste::Level>(scene))->Session->Area->ID);
    }
    return nullptr;
}

System::SharedPtr<AreaData> AreaData::Get(System::SharedPtr<Session> session)
{
    if (session != nullptr)
    {
        return AreaData::Areas->idx_get(session->Area.ID);
    }
    return nullptr;
}

System::SharedPtr<AreaData> AreaData::Get(AreaKey area)
{
    return AreaData::Areas->idx_get(area.ID);
}

System::SharedPtr<AreaData> AreaData::Get(int32_t id)
{
    return AreaData::Areas->idx_get(id);
}

void AreaData::DoScreenWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
{
    if (this->Wipe == nullptr)
    {
        System::MakeObject<WindWipe>(scene, wipeIn, onComplete);
        return;
    }
    this->Wipe(scene, wipeIn, onComplete);
}

bool AreaData::HasMode(AreaMode mode)
{
    return (AreaMode)this->Mode->get_Length() > mode && this->Mode[(int32_t)mode] != nullptr && this->Mode[(int32_t)mode]->Path != nullptr;
}

AreaData::AreaData() : ID(0), Interlude(false), CanFullClear(false), IsFinal(false), CassetteCheckpointIndex(-1)
    , TitleBaseColor(Microsoft::Xna::Framework::Color::get_White())
    , TitleAccentColor(Microsoft::Xna::Framework::Color::get_Gray())
    , TitleTextColor(Microsoft::Xna::Framework::Color::get_White()), IntroType(((Celeste::Player::IntroTypes)0))
    , Dreaming(false), DarknessAlpha(0.05f), BloomBase(0), BloomStrength(1.f), Jumpthru(u"wood"), Spike(u"default")
    , CrumbleBlock(u"default"), WoodPlatform(u"default")
    , CassseteNoteColor(Microsoft::Xna::Framework::Color::get_White())
    , CassetteSong(u"event:/music/cassette/01_forsaken_city"), CoreMode(((Celeste::Session::CoreModes)0))
    , MountainState(0), MountainCursorScale(0)
{
    this->CobwebColor = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"696a6a")});
    
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AreaData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AreaData::Mode", this->Mode);
    result.Add("Celeste::AreaData::TitleBaseColor", this->TitleBaseColor);
    result.Add("Celeste::AreaData::TitleAccentColor", this->TitleAccentColor);
    result.Add("Celeste::AreaData::TitleTextColor", this->TitleTextColor);
    result.Add("Celeste::AreaData::IntroType", this->IntroType);
    result.Add("Celeste::AreaData::Wipe", this->Wipe);
    result.Add("Celeste::AreaData::OnLevelBegin", this->OnLevelBegin);
    result.Add("Celeste::AreaData::CassseteNoteColor", this->CassseteNoteColor);
    result.Add("Celeste::AreaData::CobwebColor", this->CobwebColor);
    result.Add("Celeste::AreaData::CoreMode", this->CoreMode);
    result.Add("Celeste::AreaData::MountainIdle", this->MountainIdle);
    result.Add("Celeste::AreaData::MountainSelect", this->MountainSelect);
    result.Add("Celeste::AreaData::MountainZoom", this->MountainZoom);
    result.Add("Celeste::AreaData::MountainCursor", this->MountainCursor);
}
#endif

} // namespace Celeste
