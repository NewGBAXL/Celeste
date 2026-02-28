#pragma once

#include <system/nullable.h>

#include "Overworld.h"
#include "Oui.h"
#include "AreaKey.h"

namespace Celeste
{
class AreaCompleteTitle;
class AreaData;
class AreaModeStats;
class AreaStats;
class DeathsCounter;
class HeartGemDisplay;
class Oui;
class Overworld;
class StrawberriesCounter;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Monocle
{
class MTexture;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002FA RID: 762
class OuiChapterPanel : public Oui
{
    typedef OuiChapterPanel ThisType;
    typedef Oui BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Option : public System::Object
    {
        typedef Option ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float get_Scale();
        bool get_OnTopOfUI();
        
        System::String Label;
        System::String ID;
        System::SharedPtr<Monocle::MTexture> Icon;
        System::SharedPtr<Monocle::MTexture> Bg;
        Microsoft::Xna::Framework::Color BgColor;
        float Pop;
        bool Large;
        int32_t Siblings;
        float Slide;
        float Appear;
        float IconEase;
        bool Appeared;
        float Faded;
        float CheckpointSlideOut;
        System::String CheckpointLevelName;
        float CheckpointRotation;
        Microsoft::Xna::Framework::Vector2 CheckpointOffset;
        
        void SlideTowards(int32_t i, int32_t count, bool snap);
        Microsoft::Xna::Framework::Vector2 GetRenderPosition(Microsoft::Xna::Framework::Vector2 center);
        void Render(Microsoft::Xna::Framework::Vector2 center, bool selected, System::SharedPtr<Monocle::Wiggler> wiggler, System::SharedPtr<Monocle::Wiggler> appearWiggler);
        
        Option();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    Microsoft::Xna::Framework::Vector2 get_OpenPosition();
    Microsoft::Xna::Framework::Vector2 get_ClosePosition();
    Microsoft::Xna::Framework::Vector2 get_IconOffset();
    
    AreaKey Area;
    System::SharedPtr<AreaStats> RealStats;
    System::SharedPtr<AreaStats> DisplayedStats;
    System::SharedPtr<AreaData> Data;
    Celeste::Overworld::StartMode OverworldStartMode;
    bool EnteringChapter;
    static const int32_t ContentOffsetX;
    static const int32_t NoStatsHeight;
    static const int32_t StatsHeight;
    static const int32_t CheckpointsHeight;
    
    OuiChapterPanel();
    
    bool IsStart(System::SharedPtr<Celeste::Overworld> overworld, Celeste::Overworld::StartMode start) override;
    System::SharedPtr<System::Collections::IEnumerator> Enter(System::SharedPtr<Oui> from) override;
    System::SharedPtr<System::Collections::IEnumerator> Leave(System::SharedPtr<Oui> next) override;
    System::SharedPtr<System::Collections::IEnumerator> EaseOut(bool removeChildren = true);
    void Start(System::String checkpoint = nullptr);
    void Update() override;
    void Render() override;
    System::SharedPtr<System::Collections::IEnumerator> IncrementStats(bool shouldAdvance);
    static System::String GetCheckpointPreviewName(AreaKey area, System::String level);
    
protected:

    virtual ~OuiChapterPanel();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 get_OptionsRenderPosition();
    int32_t get_option();
    void set_option(int32_t value);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiChapterPanel::Option>>> get_options();
    
    bool initialized;
    System::String chapter;
    bool selectingMode;
    float height;
    bool resizing;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<Monocle::Wiggler> modeAppearWiggler;
    System::SharedPtr<Monocle::MTexture> card;
    Microsoft::Xna::Framework::Vector2 contentOffset;
    float spotlightRadius;
    float spotlightAlpha;
    Microsoft::Xna::Framework::Vector2 spotlightPosition;
    System::SharedPtr<AreaCompleteTitle> remixUnlockText;
    System::SharedPtr<StrawberriesCounter> strawberries;
    Microsoft::Xna::Framework::Vector2 strawberriesOffset;
    System::SharedPtr<DeathsCounter> deaths;
    Microsoft::Xna::Framework::Vector2 deathsOffset;
    System::SharedPtr<HeartGemDisplay> heart;
    Microsoft::Xna::Framework::Vector2 heartOffset;
    int32_t checkpoint;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiChapterPanel::Option>>> modes;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiChapterPanel::Option>>> checkpoints;
    System::SharedPtr<FMOD::Studio::EventInstance> bSideUnlockSfx;
    
    void Reset();
    int32_t GetModeHeight();
    System::SharedPtr<OuiChapterPanel::Option> AddRemixButton();
    System::SharedPtr<System::Collections::IEnumerator> StartRoutine(System::String checkpoint = nullptr);
    void Swap();
    System::SharedPtr<System::Collections::IEnumerator> SwapRoutine();
    void DrawCheckpoint(Microsoft::Xna::Framework::Vector2 center, System::SharedPtr<OuiChapterPanel::Option> option, int32_t checkpointIndex);
    void UpdateStats(bool wiggle = true, System::Nullable<bool> overrideStrawberryWiggle = nullptr, System::Nullable<bool> overrideDeathWiggle = nullptr, System::Nullable<bool> overrideHeartWiggle = nullptr);
    void SetStatsPosition(bool approach);
    Microsoft::Xna::Framework::Vector2 Approach(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, bool snap);
    System::SharedPtr<System::Collections::IEnumerator> IncrementStatsDisplay(System::SharedPtr<AreaModeStats> modeStats, System::SharedPtr<AreaModeStats> newModeStats, bool doHeartGem, bool doStrawberries, bool doDeaths, bool doRemixUnlock);
    float HandleDeathTick(int32_t oldDeaths, int32_t newDeaths, int32_t& add);
    void PlayExpandSfx(float currentHeight, float nextHeight);
    System::SharedPtr<Monocle::MTexture> GetCheckpointPreview(AreaKey area, System::String level);
    
};

} // namespace Celeste


