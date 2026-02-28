#pragma once

#include <system/string.h>
#include <cstdint>

namespace Celeste
{
class AreaKey;
} // namespace Celeste

namespace Celeste {

// Token: 0x0200030B RID: 779
class Commands
{
    typedef Commands ThisType;
    
public:

    static void _anonymous_method_0();
    
private:

    static void CmdGlobalStats();
    static void CmdExportDialog();
    static void CmdGiveGolden();
    static void CmdUnlockDoors();
    static void CmdLightning(bool disabled = true);
    static void CmdBounce();
    static void CmdSounds();
    static void CmdLighting();
    static void CmdDetailedLevels(int32_t area = -1, int32_t mode = 0);
    static void CmdHearts(int32_t amount = 24);
    static void CmdLogSession();
    static void CmdPostcard(System::String id, int32_t area = 1);
    static void CmdPostcardCside();
    static void CmdPostcardVariants();
    static void CmdCheckLangauges(bool compareContent = false);
    static bool CmdCheckLangauge(System::String id, bool compareContent = false);
    static void CmdTextCharacters();
    static void CmdBerriesOrder();
    static void CmdOWReflectionFall();
    static void CmdCore(int32_t mode = 0, bool session = false);
    static void CmdAudio();
    static void CmdHeartGem(int32_t area, int32_t mode, bool gem = true);
    static void CmdSummitGem(System::String gem);
    static void CmdScreenPadding(int32_t value);
    static void CmdTextures();
    static void CmdGiveKey();
    static void CmdRefFall();
    static void CmdLines(System::String language);
    static void CmdLeaf();
    static void CmdWipes();
    static void CmdPico(int32_t roomX = 0, int32_t roomY = 0);
    static void CmdColorGrading(bool enabled);
    static void CmdPortraits();
    static void CmdDialog();
    static void CmdTitlescreen();
    static void CmdTime(float rate = 1.f);
    static void CmdLoad(int32_t id = 0, System::String level = nullptr);
    static void CmdHard(int32_t id = 0, System::String level = nullptr);
    static void CmdMusProgress(int32_t progress);
    static void CmdRMX2(int32_t id = 0, System::String level = nullptr);
    static void CmdComplete(int32_t index = 1, int32_t mode = 0, int32_t deaths = 0, int32_t strawberries = 0, bool gem = false);
    static void CmdOWComplete(int32_t index = 1, int32_t mode = 0, int32_t deaths = 0, int32_t strawberries = -1, bool cassette = true, bool heartGem = true, float beatBestTimeBy = 1.7921f, float beatBestFullClearTimeBy = 1.7921f);
    static void CmdMapEdit(int32_t index = -1, int32_t mode = 0);
    static void CmdDFlag(System::String flag, bool setTo = true);
    static void CmdMeet(bool met = true, bool knowsName = true);
    static void CmdFlag(System::String flag, bool setTo = true);
    static void CmdLevelFlag(System::String flag);
    static void CmdE(int32_t index = -1, int32_t mode = 0);
    static void CmdOverworld();
    static void CmdMusic(System::String song);
    static void CmdClearSave();
    static void CmdMusicVol(int32_t num);
    static void CmdSFXVol(int32_t num);
    static void CmdDreamDash(bool set = true);
    static void CmdTwoDashes(bool set = true);
    static void CmdStrawberries(int32_t chapterID = -1);
    static void CmdSay(System::String id);
    static void CmdTotalLevels(int32_t areaID = -1, int32_t mode = 0);
    static void CmdInputGui(System::String prefix);
    static int32_t GetLevelsInArea(AreaKey key);
    static void CmdAssist();
    static void CmdVariants();
    static void CmdCheat();
    static void CmdCapture(System::String filename);
    static void CmdPlayback(System::String filename);
    static void CmdFonts();
    static void CmdRename(System::String current, System::String newName);
    static void CmdBlackHoleStrength(int32_t strength);
    
public:
    Commands() = delete;
};

} // namespace Celeste


