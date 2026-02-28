#include "Commands.h"

#include <xml/xml_serializer.h>
#include <system/type_info.h>
#include <system/timespan.h>
#include <system/string_extra.h>
#include <system/random.h>
#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/multi_array.h>
#include <system/math.h>
#include <system/io/string_writer.h>
#include <system/io/path.h>
#include <system/io/file.h>
#include <system/io/directory.h>
#include <system/func.h>
#include <system/enum.h>
#include <system/convert.h>
#include <system/console.h>
#include <system/collections/list.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/collections/ienumerable.h>
#include <system/collections/hashset.h>
#include <system/collections/dictionary.h>
#include <system/array.h>
#include <cstdint>

#include "Textbox.h"
#include "TestWipes.h"
#include "TestBreathingGame.h"
#include "Strawberry.h"
#include "Stats.h"
#include "Stat.h"
#include "SFX.h"
#include "Settings.h"
#include "Session.h"
#include "SaveData.h"
#include "PreviewRecording.h"
#include "PreviewPostcard.h"
#include "PreviewPortrait.h"
#include "PreviewDialog.h"
#include "Postcard.h"
#include "Player.h"
#include "PlaybackData.h"
#include "Pico8/Emulator.h"
#include "OverworldReflectionsFall.h"
#include "OverworldLoader.h"
#include "Overworld.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/PixelFont.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Commands_.h"
#include "Monocle/Calc.h"
#include "ModeProperties.h"
#include "MEP.h"
#include "MapData.h"
#include "LockBlock.h"
#include "LevelLoader.h"
#include "LevelExit.h"
#include "LevelData.h"
#include "Level.h"
#include "Language.h"
#include "Key.h"
#include "Input.h"
#include "HiresSnow.h"
#include "Fonts.h"
#include "FMOD/Studio/EventDescription.h"
#include "FMOD/RESULT.h"
#include "EntityID.h"
#include "EntityData.h"
#include "Editor/MapEditor.h"
#include "Dialog.h"
#include "DecalData.h"
#include "ColorGrade.h"
#include "CheckpointData.h"
#include "BlackholeBG.h"
#include "BackgroundFadeIn.h"
#include "AudioTrackState.h"
#include "AudioState.h"
#include "Audio.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaKey.h"
#include "AreaData.h"


using namespace Celeste::Editor;
using namespace Celeste::Pico8;
using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

void Commands::CmdGlobalStats()
{
    auto obj_enumerator = (System::Enum<Stat>::GetValues())->GetEnumerator();
    while (obj_enumerator->MoveNext())
    {
        auto&& obj = obj_enumerator->get_Current();
        
        Stat stat = System::ExplicitCast<Celeste::Stat>(obj);
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::ObjectExt::ToString(stat) + u": " + Stats::Global(stat)));
    }
}

void Commands::CmdExportDialog()
{
    auto text_enumerator = (System::IO::Directory::EnumerateFiles(System::IO::Path::Combine(u"Content", u"Dialog"), u"*.txt"))->GetEnumerator();
    while (text_enumerator->MoveNext())
    {
        auto&& text = text_enumerator->get_Current();
        
        if (text.EndsWith(u".txt"))
        {
            System::SharedPtr<Language> language = Language::FromTxt(text);
            language->Export(text + u".export");
            language->Dispose();
        }
    }
}

void Commands::CmdGiveGolden()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
    if (level != nullptr)
    {
        System::SharedPtr<Player> entity = level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr)
        {
            System::SharedPtr<EntityData> entityData = System::MakeObject<EntityData>();
            entityData->Position = entity->Position + Microsoft::Xna::Framework::Vector2(0.f, -16.f);
            entityData->ID = Calc::Random->Next();
            entityData->Name = u"goldenBerry";
            EntityID gid(level->Session->Level, entityData->ID);
            System::SharedPtr<Strawberry> entity2 = System::MakeObject<Strawberry>(entityData, Microsoft::Xna::Framework::Vector2::get_Zero(), gid);
            level->Add(entity2);
        }
    }
}

void Commands::CmdUnlockDoors()
{
    auto lockBlock_enumerator = ((System::AsCast<Celeste::Level>(Engine::get_Scene()))->get_Entities()->FindAll<System::SharedPtr<LockBlock> >())->GetEnumerator();
    while (lockBlock_enumerator->MoveNext())
    {
        auto&& lockBlock = lockBlock_enumerator->get_Current();
        
        lockBlock->RemoveSelf();
    }
}

void Commands::CmdLightning(bool disabled /* = true*/)
{
    (System::AsCast<Celeste::Level>(Engine::get_Scene()))->Session->SetFlag(u"disable_lightning", disabled);
}

void Commands::CmdBounce()
{
    System::SharedPtr<Player> entity = Engine::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        entity->Bounce(entity->get_Bottom());
    }
}

void Commands::CmdSounds()
{
    int32_t num = 0;
    
    {
        auto keyValuePair_enumerator = (Audio::cachedEventDescriptions)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            int32_t num2;
            keyValuePair.get_Value()->getInstanceCount(num2);
            if (num2 > 0)
            {
                System::String arg;
                keyValuePair.get_Value()->getPath(arg);
                Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(arg + u": " + num2));
                System::Console::WriteLine(arg + u": " + num2);
            }
            num += num2;
        }
    }
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String(u"total: ") + num));
    System::Console::WriteLine(System::String(u"total: ") + num);
}

void Commands::CmdLighting()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
    if (level != nullptr)
    {
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"base("), level->BaseLightingAlpha, System::ExplicitCast<System::Object>(u"), session add("), level->Session->LightingAlphaAdd, System::ExplicitCast<System::Object>(u"), current ("), level->Lighting->Alpha, System::ExplicitCast<System::Object>(u")")}))));
    }
}

void Commands::CmdDetailedLevels(int32_t area /* = -1*/, int32_t mode /* = 0*/)
{
    if (area == -1)
    {
        int32_t num = 0;
        int32_t num2 = 0;
        
        {
            auto areaData_enumerator = (AreaData::Areas)->GetEnumerator();
            while (areaData_enumerator->MoveNext())
            {
                auto&& areaData = areaData_enumerator->get_Current();
                
                for (int32_t i = 0; i < areaData->Mode->get_Length(); i++)
                {
                    System::SharedPtr<ModeProperties> modeProperties = areaData->Mode[i];
                    if (modeProperties != nullptr)
                    {
                        auto levelData_enumerator = (modeProperties->MapData->Levels)->GetEnumerator();
                        while (levelData_enumerator->MoveNext())
                        {
                            auto&& levelData = levelData_enumerator->get_Current();
                            
                            if (!levelData->Dummy)
                            {
                                num++;
                                if (levelData->BgDecals->get_Count() + levelData->FgDecals->get_Count() >= 2)
                                {
                                    num2++;
                                }
                            }
                        }
                    }
                }
            }
        }
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::Convert::ToString(num2) + u" / " + num));
        return;
    }
    int32_t num3 = 0;
    int32_t num4 = 0;
    System::SharedPtr<System::Collections::Generic::List<System::String>> list = System::MakeObject<System::Collections::Generic::List<System::String>>();
    
    {
        auto levelData2_enumerator = (AreaData::GetMode(area, (AreaMode)mode)->MapData->Levels)->GetEnumerator();
        while (levelData2_enumerator->MoveNext())
        {
            auto&& levelData2 = levelData2_enumerator->get_Current();
            
            if (!levelData2->Dummy)
            {
                num3++;
                if (levelData2->BgDecals->get_Count() + levelData2->FgDecals->get_Count() >= 2)
                {
                    num4++;
                }
                else
                {
                    list->Add(levelData2->Name);
                }
            }
        }
    }
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String::Join(u", ", list)), Microsoft::Xna::Framework::Color::get_Red());
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::Convert::ToString(num4) + u" / " + num3));
}

void Commands::CmdHearts(int32_t amount /* = 24*/)
{
    int32_t num = 0;
    for (int32_t i = 0; i < 3; i++)
    {
        for (int32_t j = 0; j < SaveData::Instance->Areas->get_Count(); j++)
        {
            System::SharedPtr<AreaModeStats> areaModeStats = SaveData::Instance->Areas->idx_get(j)->Modes[i];
            if (areaModeStats != nullptr)
            {
                if (num < amount)
                {
                    num++;
                    areaModeStats->HeartGem = true;
                }
                else
                {
                    areaModeStats->HeartGem = false;
                }
            }
        }
    }
    Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(SaveData::Instance->get_TotalHeartGems())}));
}

void Commands::CmdLogSession()
{
    System::SharedPtr<Session> session = (System::AsCast<Celeste::Level>(Engine::get_Scene()))->Session;
    System::SharedPtr<System::Xml::Serialization::XmlSerializer> xmlSerializer = System::MakeObject<System::Xml::Serialization::XmlSerializer>(System::ObjectExt::GetType<Session>());
    System::SharedPtr<System::IO::StringWriter> stringWriter = System::MakeObject<System::IO::StringWriter>();
    xmlSerializer->Serialize(stringWriter, session);
    System::Console::WriteLine(System::ObjectExt::ToString(stringWriter));
}

void Commands::CmdPostcard(System::String id, int32_t area /* = 1*/)
{
    Engine::set_Scene(System::MakeObject<PreviewPostcard>(System::MakeObject<Postcard>(Dialog::Get(System::String(u"POSTCARD_") + id, nullptr), area)));
}

void Commands::CmdPostcardCside()
{
    Engine::set_Scene(System::MakeObject<PreviewPostcard>(System::MakeObject<Postcard>(Dialog::Get(u"POSTCARD_CSIDES", nullptr), u"event:/ui/main/postcard_csides_in", u"event:/ui/main/postcard_csides_out")));
}

void Commands::CmdPostcardVariants()
{
    Engine::set_Scene(System::MakeObject<PreviewPostcard>(System::MakeObject<Postcard>(Dialog::Get(u"POSTCARD_VARIANTS", nullptr), u"event:/new_content/ui/postcard_variants_in", u"event:/new_content/ui/postcard_variants_out")));
}

void Commands::CmdCheckLangauges(bool compareContent /* = false*/)
{
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(u"---------------------"));
    bool flag = true;
    
    {
        auto keyValuePair_enumerator = (Dialog::Languages)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            flag &= Commands::CmdCheckLangauge(keyValuePair.get_Key(), compareContent);
        }
    }
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(u"---------------------"));
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String(u"REUSLT: ") + System::Convert::ToString(flag)), flag ? Microsoft::Xna::Framework::Color::get_LawnGreen() : Microsoft::Xna::Framework::Color::get_Red());
}

bool Commands::CmdCheckLangauge(System::String id, bool compareContent /* = false*/)
{
    bool flag = true;
    System::SharedPtr<Language> language = Dialog::Languages->idx_get(id);
    System::SharedPtr<Language> language2 = Dialog::Languages->idx_get(u"english");
    bool flag2 = language->FontFace != language2->FontFace && (Settings::Instance == nullptr || language->FontFace != Dialog::Languages->idx_get(Settings::Instance->Language)->FontFace);
    if (flag2)
    {
        Fonts::Load(language->FontFace);
    }
    bool flag3 = Dialog::CheckLanguageFontCharacters(id);
    bool flag4 = Dialog::CompareLanguages(u"english", id, compareContent);
    if (flag2)
    {
        Fonts::Unload(language->FontFace);
    }
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::String>({id, u" [FONT: ", System::Convert::ToString(flag3), u", MATCH: ", System::Convert::ToString(flag4), u"]"}))), (flag3 && flag4) ? Microsoft::Xna::Framework::Color::get_White() : Microsoft::Xna::Framework::Color::get_Red());
    return flag && flag3 && flag4;
}

void Commands::CmdTextCharacters()
{
    Dialog::CheckCharacters();
}

void Commands::CmdBerriesOrder()
{
    auto areaData_enumerator = (AreaData::Areas)->GetEnumerator();
    while (areaData_enumerator->MoveNext())
    {
        auto&& areaData = areaData_enumerator->get_Current();
        
        for (int32_t i = 0; i < areaData->Mode->get_Length(); i++)
        {
            if (areaData->Mode[i] != nullptr)
            {
                System::SharedPtr<System::Collections::Generic::HashSet<System::String>> hashSet = System::MakeObject<System::Collections::Generic::HashSet<System::String>>();
                System::ArrayPtr<std::vector<System::SharedPtr<EntityData>>> array = System::MakeArray<std::vector<System::SharedPtr<EntityData>>>(10);
                RESIZE_MARRAY(i1, array->data(), 25)
                RESIZE_MARRAY_END()
                
                
                {
                    auto entityData_enumerator = (areaData->Mode[i]->MapData->Strawberries)->GetEnumerator();
                    while (entityData_enumerator->MoveNext())
                    {
                        auto&& entityData = entityData_enumerator->get_Current();
                        
                        int32_t num = entityData->Int(u"checkpointID", 0);
                        int32_t num2 = entityData->Int(u"order", 0);
                        System::String item = System::Convert::ToString(num) + u":" + num2;
                        if (hashSet->Contains(item))
                        {
                            Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"Conflicting Berry: Area["), System::ExplicitCast<System::Object>(areaData->ID), System::ExplicitCast<System::Object>(u"] Mode["), System::ExplicitCast<System::Object>(i), System::ExplicitCast<System::Object>(u"] Checkpoint["), System::ExplicitCast<System::Object>(num), System::ExplicitCast<System::Object>(u"] Order["), System::ExplicitCast<System::Object>(num2), System::ExplicitCast<System::Object>(u"]")}))), Microsoft::Xna::Framework::Color::get_Red());
                        }
                        else
                        {
                            hashSet->TryAdd(item);
                        }
                        array[num][num2] = entityData;
                    }
                }
                for (int32_t j = 0; j < array->GetLength(0); j++)
                {
                    for (int32_t k = 1; k < array->GetLength(1); k++)
                    {
                        if (array[j][k] != nullptr && array[j][k - 1] == nullptr)
                        {
                            Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"Missing Berry Order #"), System::ExplicitCast<System::Object>(k - 1), System::ExplicitCast<System::Object>(u": Area["), System::ExplicitCast<System::Object>(areaData->ID), System::ExplicitCast<System::Object>(u"] Mode["), System::ExplicitCast<System::Object>(i), System::ExplicitCast<System::Object>(u"] Checkpoint["), System::ExplicitCast<System::Object>(j), System::ExplicitCast<System::Object>(u"]")}))), Microsoft::Xna::Framework::Color::get_Red());
                        }
                    }
                }
            }
        }
    }
}

void Commands::_anonymous_method_0()
{
    Engine::set_Scene(System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::Titlescreen, nullptr));
}

void Commands::CmdOWReflectionFall()
{
    Engine::set_Scene(System::MakeObject<OverworldReflectionsFall>(nullptr, static_cast<System::Action<>>(&Commands::_anonymous_method_0)));
}

void Commands::CmdCore(int32_t mode /* = 0*/, bool session /* = false*/)
{
    (System::AsCast<Celeste::Level>(Engine::get_Scene()))->CoreMode = (Session::CoreModes)mode;
    if (session)
    {
        (System::AsCast<Celeste::Level>(Engine::get_Scene()))->Session->CoreMode = (Session::CoreModes)mode;
    }
}

void Commands::CmdAudio()
{
    if (System::ObjectExt::Is<Level>(Engine::get_Scene()))
    {
        System::SharedPtr<AudioState> audio = (System::AsCast<Celeste::Level>(Engine::get_Scene()))->Session->Audio;
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String(u"MUSIC: ") + audio->Music->get_Event()), Microsoft::Xna::Framework::Color::get_Green());
        
        {
            auto mep_enumerator = (audio->Music->Parameters)->GetEnumerator();
            while (mep_enumerator->MoveNext())
            {
                auto&& mep = mep_enumerator->get_Current();
                
                Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"    "), System::ExplicitCast<System::Object>(mep->Key), System::ExplicitCast<System::Object>(u" = "), System::ExplicitCast<System::Object>(mep->Value)}))));
            }
        }
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String(u"AMBIENCE: ") + audio->Ambience->get_Event()), Microsoft::Xna::Framework::Color::get_Green());
        
        {
            auto mep2_enumerator = (audio->Ambience->Parameters)->GetEnumerator();
            while (mep2_enumerator->MoveNext())
            {
                auto&& mep2 = mep2_enumerator->get_Current();
                
                Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"    "), System::ExplicitCast<System::Object>(mep2->Key), System::ExplicitCast<System::Object>(u" = "), System::ExplicitCast<System::Object>(mep2->Value)}))));
            }
        }
    }
}

void Commands::CmdHeartGem(int32_t area, int32_t mode, bool gem /* = true*/)
{
    SaveData::Instance->Areas->idx_get(area)->Modes[mode]->HeartGem = gem;
}

void Commands::CmdSummitGem(System::String gem)
{
    if (gem == u"all")
    {
        for (int32_t i = 0; i < 6; i++)
        {
            (System::AsCast<Celeste::Level>(Engine::get_Scene()))->Session->SummitGems->idx_set(i, true);
        }
        return;
    }
    (System::AsCast<Celeste::Level>(Engine::get_Scene()))->Session->SummitGems->idx_set(System::Int32::Parse(gem), true);
}

void Commands::CmdScreenPadding(int32_t value)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
    if (level != nullptr)
    {
        level->ScreenPadding = (float)value;
    }
}

void Commands::CmdTextures()
{
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(VirtualContent::get_Count()));
    VirtualContent::BySize();
}

void Commands::CmdGiveKey()
{
    System::SharedPtr<Player> entity = Engine::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
        System::SharedPtr<Key> key = System::MakeObject<Key>(entity, EntityID(u"unknown", 1073741823 + Calc::Random->Next(10000)));
        level->Add(key);
        level->Session->Keys->Add(key->ID);
    }
}

void Commands::CmdRefFall()
{
    SaveData::InitializeDebugMode(true);
    System::SharedPtr<Session> session = System::MakeObject<Session>(AreaKey(6, Celeste::AreaMode::Normal), nullptr, nullptr);
    session->Level = u"04";
    Engine::set_Scene([&]{ auto tmp_0 = System::MakeObject<LevelLoader>(session, System::Nullable<Microsoft::Xna::Framework::Vector2>(session->GetSpawnPoint(Microsoft::Xna::Framework::Vector2((float)session->get_LevelData()->Bounds.get_Center().X, (float)session->get_LevelData()->Bounds.get_Top())))); tmp_0->PlayerIntroTypeOverride = System::Nullable<Player::IntroTypes>(Celeste::Player::IntroTypes::Fall); tmp_0->set_Level({System::MakeObject<BackgroundFadeIn>(Microsoft::Xna::Framework::Color::get_Black(), 2.f, 30.f)}); return tmp_0; }());
}

void Commands::CmdLines(System::String language)
{
    if (System::String::IsNullOrEmpty(language))
    {
        language = Dialog::Language->Id;
    }
    if (Dialog::Languages->ContainsKey(language))
    {
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(language), System::ExplicitCast<System::Object>(u": "), System::ExplicitCast<System::Object>(Dialog::Languages->idx_get(language)->Lines), System::ExplicitCast<System::Object>(u" lines, "), System::ExplicitCast<System::Object>(Dialog::Languages->idx_get(language)->Words), System::ExplicitCast<System::Object>(u" words")}))));
        return;
    }
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String(u"language '") + language + u"' doesn't exist"));
}

void Commands::CmdLeaf()
{
    Engine::set_Scene(System::MakeObject<TestBreathingGame>());
}

void Commands::CmdWipes()
{
    Engine::set_Scene(System::MakeObject<TestWipes>());
}

void Commands::CmdPico(int32_t roomX /* = 0*/, int32_t roomY /* = 0*/)
{
    Engine::set_Scene(System::MakeObject<Pico8::Emulator>(nullptr, roomX, roomY));
}

void Commands::CmdColorGrading(bool enabled)
{
    ColorGrade::Enabled = enabled;
}

void Commands::CmdPortraits()
{
    Engine::set_Scene(System::MakeObject<PreviewPortrait>(64.f));
}

void Commands::CmdDialog()
{
    Engine::set_Scene(System::MakeObject<PreviewDialog>(nullptr, 64.f, 0.f, nullptr));
}

void Commands::CmdTitlescreen()
{
    Engine::set_Scene(System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::Titlescreen, nullptr));
}

void Commands::CmdTime(float rate /* = 1.f*/)
{
    Engine::TimeRate = rate;
}

void Commands::CmdLoad(int32_t id /* = 0*/, System::String level /* = nullptr*/)
{
    SaveData::InitializeDebugMode(true);
    SaveData::Instance->LastArea = AreaKey(id, Celeste::AreaMode::Normal);
    System::SharedPtr<Session> session = System::MakeObject<Session>(AreaKey(id, Celeste::AreaMode::Normal), nullptr, nullptr);
    if (level != nullptr && session->get_MapData()->Get(level) != nullptr)
    {
        session->Level = level;
        session->FirstLevel = false;
    }
    Engine::set_Scene(System::MakeObject<LevelLoader>(session, nullptr));
}

void Commands::CmdHard(int32_t id /* = 0*/, System::String level /* = nullptr*/)
{
    SaveData::InitializeDebugMode(true);
    SaveData::Instance->LastArea = AreaKey(id, Celeste::AreaMode::BSide);
    System::SharedPtr<Session> session = System::MakeObject<Session>(AreaKey(id, Celeste::AreaMode::BSide), nullptr, nullptr);
    if (level != nullptr)
    {
        session->Level = level;
        session->FirstLevel = false;
    }
    Engine::set_Scene(System::MakeObject<LevelLoader>(session, nullptr));
}

void Commands::CmdMusProgress(int32_t progress)
{
    Audio::SetMusicParam(u"progress", (float)progress);
}

void Commands::CmdRMX2(int32_t id /* = 0*/, System::String level /* = nullptr*/)
{
    SaveData::InitializeDebugMode(true);
    SaveData::Instance->LastArea = AreaKey(id, Celeste::AreaMode::CSide);
    System::SharedPtr<Session> session = System::MakeObject<Session>(AreaKey(id, Celeste::AreaMode::CSide), nullptr, nullptr);
    if (level != nullptr)
    {
        session->Level = level;
        session->FirstLevel = false;
    }
    Engine::set_Scene(System::MakeObject<LevelLoader>(session, nullptr));
}

void Commands::CmdComplete(int32_t index /* = 1*/, int32_t mode /* = 0*/, int32_t deaths /* = 0*/, int32_t strawberries /* = 0*/, bool gem /* = false*/)
{
    if (SaveData::Instance == nullptr)
    {
        SaveData::InitializeDebugMode(true);
        SaveData::Instance->CurrentSession = System::MakeObject<Session>(AreaKey::Default, nullptr, nullptr);
    }
    AreaKey area(index, (AreaMode)mode);
    int32_t num = 0;
    System::SharedPtr<Session> session = System::MakeObject<Session>(area, nullptr, nullptr);
    while (session->Strawberries->get_Count() < strawberries)
    {
        num++;
        session->Strawberries->TryAdd(EntityID(u"null", num));
    }
    session->Deaths = deaths;
    session->Cassette = gem;
    session->Time = INT64_C(100000) + (int64_t)Calc::Random->Next();
    Engine::set_Scene(System::MakeObject<LevelExit>(Celeste::LevelExit::Mode::Completed, session, nullptr));
}

void Commands::CmdOWComplete(int32_t index /* = 1*/, int32_t mode /* = 0*/, int32_t deaths /* = 0*/, int32_t strawberries /* = -1*/, bool cassette /* = true*/, bool heartGem /* = true*/, float beatBestTimeBy /* = 1.7921f*/, float beatBestFullClearTimeBy /* = 1.7921f*/)
{
    if (SaveData::Instance == nullptr)
    {
        SaveData::InitializeDebugMode(true);
        SaveData::Instance->CurrentSession = System::MakeObject<Session>(AreaKey::Default, nullptr, nullptr);
    }
    AreaKey areaKey(index, (AreaMode)mode);
    System::SharedPtr<Session> session = System::MakeObject<Session>(areaKey, nullptr, nullptr);
    System::SharedPtr<AreaStats> areaStats = SaveData::Instance->Areas->idx_get(index);
    System::SharedPtr<AreaModeStats> areaModeStats = areaStats->Modes[mode];
    double totalSeconds = System::TimeSpan::FromTicks(areaModeStats->BestTime).get_TotalSeconds();
    double totalSeconds2 = System::TimeSpan::FromTicks(areaModeStats->BestFullClearTime).get_TotalSeconds();
    SaveData::Instance->RegisterCompletion(session);
    SaveData::Instance->CurrentSession = session;
    SaveData::Instance->CurrentSession->OldStats = System::MakeObject<AreaStats>(index);
    SaveData::Instance->LastArea = areaKey;
    if (mode == 0)
    {
        if (strawberries == -1)
        {
            areaStats->Modes[0]->TotalStrawberries = AreaData::Areas->idx_get(index)->Mode[0]->TotalStrawberries;
        }
        else
        {
            areaStats->Modes[0]->TotalStrawberries = System::Math::Max(areaStats->get_TotalStrawberries(), strawberries);
        }
        if (cassette)
        {
            areaStats->Cassette = true;
        }
    }
    areaModeStats->Deaths = System::Math::Max(deaths, areaModeStats->Deaths);
    if (heartGem)
    {
        areaModeStats->HeartGem = true;
    }
    if (totalSeconds <= 0.0)
    {
        areaModeStats->BestTime = System::TimeSpan::FromMinutes(5.0).get_Ticks();
    }
    else if (beatBestTimeBy > 0.f)
    {
        areaModeStats->BestTime = System::TimeSpan::FromSeconds(totalSeconds - (double)beatBestTimeBy).get_Ticks();
    }
    if (beatBestFullClearTimeBy > 0.f)
    {
        if (totalSeconds2 <= 0.0)
        {
            areaModeStats->BestFullClearTime = System::TimeSpan::FromMinutes(5.0).get_Ticks();
        }
        else
        {
            areaModeStats->BestFullClearTime = System::TimeSpan::FromSeconds(totalSeconds2 - (double)beatBestFullClearTimeBy).get_Ticks();
        }
    }
    Engine::set_Scene(System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::AreaComplete, nullptr));
}

void Commands::CmdMapEdit(int32_t index /* = -1*/, int32_t mode /* = 0*/)
{
    AreaKey area;
    if (index == -1)
    {
        if (System::ObjectExt::Is<Level>(Engine::get_Scene()))
        {
            area = (System::AsCast<Celeste::Level>(Engine::get_Scene()))->Session->Area;
        }
        else
        {
            area = AreaKey::Default;
        }
    }
    else
    {
        area = AreaKey(index, (AreaMode)mode);
    }
    Engine::set_Scene(System::MakeObject<Editor::MapEditor>(area, true));
    Engine::get_Commands()->Open = false;
}

void Commands::CmdDFlag(System::String flag, bool setTo /* = true*/)
{
    if (setTo)
    {
        SaveData::Instance->SetFlag(flag);
        return;
    }
    SaveData::Instance->Flags->Remove(flag);
}

void Commands::CmdMeet(bool met /* = true*/, bool knowsName /* = true*/)
{
    if (met)
    {
        SaveData::Instance->SetFlag(u"MetTheo");
    }
    else
    {
        SaveData::Instance->Flags->Remove(u"MetTheo");
    }
    if (knowsName)
    {
        SaveData::Instance->SetFlag(u"TheoKnowsName");
        return;
    }
    SaveData::Instance->Flags->Remove(u"TheoKnowsName");
}

void Commands::CmdFlag(System::String flag, bool setTo /* = true*/)
{
    SaveData::Instance->CurrentSession->SetFlag(flag, setTo);
}

void Commands::CmdLevelFlag(System::String flag)
{
    SaveData::Instance->CurrentSession->LevelFlags->TryAdd(flag);
}

void Commands::CmdE(int32_t index /* = -1*/, int32_t mode /* = 0*/)
{
    Commands::CmdMapEdit(index, mode);
}

void Commands::CmdOverworld()
{
    if (SaveData::Instance == nullptr)
    {
        SaveData::InitializeDebugMode(true);
        SaveData::Instance->CurrentSession = System::MakeObject<Session>(AreaKey::Default, nullptr, nullptr);
    }
    Engine::set_Scene(System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::Titlescreen, nullptr));
}

void Commands::CmdMusic(System::String song)
{
    Audio::SetMusic(SFX::EventnameByHandle(song), true, true);
}

void Commands::CmdClearSave()
{
    SaveData::Instance->Flags->Clear();
}

void Commands::CmdMusicVol(int32_t num)
{
    Settings::Instance->MusicVolume = num;
    Settings::Instance->ApplyVolumes();
}

void Commands::CmdSFXVol(int32_t num)
{
    Settings::Instance->SFXVolume = num;
    Settings::Instance->ApplyVolumes();
}

void Commands::CmdDreamDash(bool set /* = true*/)
{
    (System::AsCast<Celeste::Level>(Engine::get_Scene()))->Session->Inventory->DreamDash = set;
}

void Commands::CmdTwoDashes(bool set /* = true*/)
{
    (System::AsCast<Celeste::Level>(Engine::get_Scene()))->Session->Inventory->Dashes = (set ? 2 : 1);
}

void Commands::CmdStrawberries(int32_t chapterID /* = -1*/)
{
    Microsoft::Xna::Framework::Color lime = Microsoft::Xna::Framework::Color::get_Lime();
    Microsoft::Xna::Framework::Color red = Microsoft::Xna::Framework::Color::get_Red();
    Microsoft::Xna::Framework::Color yellow = Microsoft::Xna::Framework::Color::get_Yellow();
    Microsoft::Xna::Framework::Color gray = Microsoft::Xna::Framework::Color::get_Gray();
    if (chapterID == -1)
    {
        int32_t num = 0;
        System::ArrayPtr<int32_t> array = System::MakeArray<int32_t>(AreaData::Areas->get_Count(), 0);
        for (int32_t i = 0; i < AreaData::Areas->get_Count(); i++)
        {
            System::MakeObject<MapData>(AreaKey(i, Celeste::AreaMode::Normal))->GetStrawberries(array[i]);
            num += array[i];
        }
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String(u"Grand Total Strawberries: ") + num), yellow);
        for (int32_t j = 0; j < array->get_Length(); j++)
        {
            Microsoft::Xna::Framework::Color color;
            if (array[j] != AreaData::Areas->idx_get(j)->Mode[0]->TotalStrawberries)
            {
                color = red;
            }
            else if (array[j] == 0)
            {
                color = gray;
            }
            else
            {
                color = lime;
            }
            Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"Chapter "), System::ExplicitCast<System::Object>(j), System::ExplicitCast<System::Object>(u": "), System::ExplicitCast<System::Object>(array[j])}))), color);
        }
        return;
    }
    System::SharedPtr<AreaData> areaData = AreaData::Areas->idx_get(chapterID);
    int32_t totalStrawberries = areaData->Mode[0]->TotalStrawberries;
    System::ArrayPtr<int32_t> array2 = System::MakeArray<int32_t>(areaData->Mode[0]->Checkpoints->get_Length() + 1, 0);
    array2[0] = areaData->Mode[0]->StartStrawberries;
    for (int32_t k = 1; k < array2->get_Length(); k++)
    {
        array2[k] = areaData->Mode[0]->Checkpoints[k - 1]->Strawberries;
    }
    int32_t num2;
    System::ArrayPtr<int32_t> strawberries = System::MakeObject<MapData>(AreaKey(chapterID, Celeste::AreaMode::Normal))->GetStrawberries(num2);
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String(u"Chapter ") + chapterID + u" Strawberries"));
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String(u"Total: ") + num2), (totalStrawberries == num2) ? lime : red);
    for (int32_t l = 0; l < array2->get_Length(); l++)
    {
        Microsoft::Xna::Framework::Color color2;
        if (strawberries[l] != array2[l])
        {
            color2 = red;
        }
        else if (strawberries[l] == 0)
        {
            color2 = gray;
        }
        else
        {
            color2 = lime;
        }
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"CP"), System::ExplicitCast<System::Object>(l), System::ExplicitCast<System::Object>(u": "), System::ExplicitCast<System::Object>(strawberries[l])}))), color2);
    }
}

void Commands::CmdSay(System::String id)
{
    Engine::get_Scene()->Add(System::MakeObject<Textbox>(id, System::MakeArray<System::Func<System::SharedPtr<System::Collections::IEnumerator>>>(0)));
}

void Commands::CmdTotalLevels(int32_t areaID /* = -1*/, int32_t mode /* = 0*/)
{
    if (areaID >= 0)
    {
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(Commands::GetLevelsInArea(AreaKey(areaID, (AreaMode)mode))));
        return;
    }
    int32_t num = 0;
    
    {
        auto areaData_enumerator = (AreaData::Areas)->GetEnumerator();
        while (areaData_enumerator->MoveNext())
        {
            auto&& areaData = areaData_enumerator->get_Current();
            
            for (int32_t i = 0; i < areaData->Mode->get_Length(); i++)
            {
                num += Commands::GetLevelsInArea(AreaKey(areaData->ID, (AreaMode)i));
            }
        }
    }
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(num));
}

void Commands::CmdInputGui(System::String prefix)
{
    Input::OverrideInputPrefix = prefix;
}

int32_t Commands::GetLevelsInArea(AreaKey key)
{
    System::SharedPtr<ModeProperties> modeProperties = AreaData::Get(key)->Mode[(int32_t)key.Mode];
    if (modeProperties != nullptr)
    {
        return modeProperties->MapData->get_LevelCount();
    }
    return 0;
}

void Commands::CmdAssist()
{
    SaveData::Instance->AssistMode = !SaveData::Instance->AssistMode;
    SaveData::Instance->VariantMode = false;
}

void Commands::CmdVariants()
{
    SaveData::Instance->VariantMode = !SaveData::Instance->VariantMode;
    SaveData::Instance->AssistMode = false;
}

void Commands::CmdCheat()
{
    SaveData::Instance->CheatMode = !SaveData::Instance->CheatMode;
}

void Commands::CmdCapture(System::String filename)
{
    System::SharedPtr<Player> entity = Engine::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        PlaybackData::Export(entity->ChaserStates, filename + u".bin");
    }
}

void Commands::CmdPlayback(System::String filename)
{
    filename += u".bin";
    if (System::IO::File::Exists(filename))
    {
        Engine::set_Scene(System::MakeObject<PreviewRecording>(filename));
        return;
    }
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(u"FILE NOT FOUND"));
}

void Commands::CmdFonts()
{
    Fonts::Log();
}

void Commands::CmdRename(System::String current, System::String newName)
{
    System::SharedPtr<Editor::MapEditor> mapEditor = System::AsCast<Celeste::Editor::MapEditor>(Engine::get_Scene());
    if (mapEditor == nullptr)
    {
        Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(u"Must be in the Map Editor"));
        return;
    }
    mapEditor->Rename(current, newName);
}

void Commands::CmdBlackHoleStrength(int32_t strength)
{
    strength = Calc::Clamp(strength, 0, 3);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Engine::get_Scene());
    if (level != nullptr)
    {
        System::SharedPtr<BlackholeBG> blackholeBG = level->Background->Get<System::SharedPtr<BlackholeBG> >();
        if (blackholeBG != nullptr)
        {
            blackholeBG->NextStrength(level, (BlackholeBG::Strengths)strength);
        }
    }
}

} // namespace Celeste
