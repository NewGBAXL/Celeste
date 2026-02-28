#include "SpeedrunTimerDisplay.h"

#include <system/scope_guard.h>
#include <system/convert.h>

#include "Tags.h"
#include "SpeedrunType.h"
#include "Settings.h"
#include "Session.h"
#include "SaveData.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Scene.h"
#include "Monocle/PixelFontSize.h"
#include "Monocle/PixelFont.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Language.h"
#include "GFX.h"
#include "Dialog.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4252308458u, ::Celeste::SpeedrunTimerDisplay, ThisTypeBaseTypesInfo);

const int32_t SpeedrunTimerDisplay::GuiChapterHeight = 58;
const int32_t SpeedrunTimerDisplay::GuiFileHeight = 78;
float SpeedrunTimerDisplay::numberWidth = 0;
float SpeedrunTimerDisplay::spacerWidth = 0;

SpeedrunTimerDisplay::SpeedrunTimerDisplay() : CompleteTimer(0), DrawLerp(0)
    , bg(GFX::Gui->idx_get(u"strawberryCountBG"))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::Global) | BitTag::to_Int32(Tags::PauseUpdate) | BitTag::to_Int32(Tags::TransitionUpdate)));
    Monocle::Entity::set_Depth(-100);
    Monocle::Entity::set_Y(60.f);
    SpeedrunTimerDisplay::CalculateBaseSizes();
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.5f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
}

void SpeedrunTimerDisplay::CalculateBaseSizes()
{
    System::SharedPtr<PixelFont> font = Dialog::Languages->idx_get(u"english")->get_Font();
    float fontFaceSize = Dialog::Languages->idx_get(u"english")->FontFaceSize;
    System::SharedPtr<PixelFontSize> pixelFontSize = font->Get(fontFaceSize);
    for (int32_t i = 0; i < 10; i++)
    {
        float x = pixelFontSize->Measure(System::Convert::ToString(i)).X;
        if (x > SpeedrunTimerDisplay::numberWidth)
        {
            SpeedrunTimerDisplay::numberWidth = x;
        }
    }
    SpeedrunTimerDisplay::spacerWidth = pixelFontSize->Measure(u'.').X;
}

void SpeedrunTimerDisplay::Update()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level->Completed)
    {
        if (this->CompleteTimer == 0.f)
        {
            this->wiggler->Start();
        }
        this->CompleteTimer += Engine::get_DeltaTime();
    }
    bool flag = false;
    if (level->Session->Area->ID != 8 && !level->TimerHidden)
    {
        if (Settings::Instance->SpeedrunClock == Celeste::SpeedrunType::Chapter)
        {
            if (this->CompleteTimer < 3.f)
            {
                flag = true;
            }
        }
        else if (Settings::Instance->SpeedrunClock == Celeste::SpeedrunType::File)
        {
            flag = true;
        }
    }
    this->DrawLerp = Calc::Approach(this->DrawLerp, (float)(flag ? 1 : 0), Engine::get_DeltaTime() * 4.f);
    Monocle::Entity::Update();
}

void SpeedrunTimerDisplay::Render()
{
    if (this->DrawLerp <= 0.f)
    {
        return;
    }
    float num = -300.f * Ease::CubeIn(1.f - this->DrawLerp);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    System::SharedPtr<Session> session = level->Session;
    if (Settings::Instance->SpeedrunClock == Celeste::SpeedrunType::Chapter)
    {
        System::String timeString = Calc::ShortGameplayFormat(System::TimeSpan::FromTicks(session->Time));
        this->bg->Draw(Microsoft::Xna::Framework::Vector2(num, Monocle::Entity::get_Y()));
        SpeedrunTimerDisplay::DrawTime(Microsoft::Xna::Framework::Vector2(num + 32.f, Monocle::Entity::get_Y() + 44.f), timeString, 1.f + this->wiggler->get_Value() * 0.15f, session->StartedFromBeginning, level->Completed, session->BeatBestTime, 1.f);
        return;
    }
    if (Settings::Instance->SpeedrunClock == Celeste::SpeedrunType::File)
    {
        System::TimeSpan timeSpan = System::TimeSpan::FromTicks(session->Time);
        System::String timeString2;
        if (timeSpan.get_TotalHours() >= 1.0)
        {
            timeString2 = System::Convert::ToString((int32_t)timeSpan.get_TotalHours()) + u":" + timeSpan.ToString(u"mm\\:ss");
        }
        else
        {
            timeString2 = timeSpan.ToString(u"mm\\:ss");
        }
        System::TimeSpan timeSpan2 = System::TimeSpan::FromTicks(SaveData::Instance->Time);
        int32_t num2 = (int32_t)timeSpan2.get_TotalHours();
        System::String timeString3 = System::Convert::ToString(num2) + timeSpan2.ToString(u"\\:mm\\:ss\\.fff");
        int32_t num3 = (num2 < 10) ? 64 : ((num2 < 100) ? 96 : 128);
        Draw::Rect(num, Monocle::Entity::get_Y(), (float)(num3 + 2), 38.f, Microsoft::Xna::Framework::Color::get_Black());
        this->bg->Draw(Microsoft::Xna::Framework::Vector2(num + (float)num3, Monocle::Entity::get_Y()));
        SpeedrunTimerDisplay::DrawTime(Microsoft::Xna::Framework::Vector2(num + 32.f, Monocle::Entity::get_Y() + 44.f), timeString3, 1.f, true, false, false, 1.f);
        this->bg->Draw(Microsoft::Xna::Framework::Vector2(num, Monocle::Entity::get_Y() + 38.f), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White(), 0.6f);
        SpeedrunTimerDisplay::DrawTime(Microsoft::Xna::Framework::Vector2(num + 32.f, Monocle::Entity::get_Y() + 40.f + 26.400002f), timeString2, (1.f + this->wiggler->get_Value() * 0.15f) * 0.6f, session->StartedFromBeginning, level->Completed, session->BeatBestTime, 0.6f);
    }
}

void SpeedrunTimerDisplay::DrawTime(Microsoft::Xna::Framework::Vector2 position, System::String timeString, float scale /* = 1.f*/, bool valid /* = true*/, bool finished /* = false*/, bool bestTime /* = false*/, float alpha /* = 1.f*/)
{
    System::SharedPtr<PixelFont> font = Dialog::Languages->idx_get(u"english")->get_Font();
    float fontFaceSize = Dialog::Languages->idx_get(u"english")->FontFaceSize;
    float num = scale;
    float num2 = position.X;
    float num3 = position.Y;
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White() * alpha;
    Microsoft::Xna::Framework::Color color2 = Microsoft::Xna::Framework::Color::get_LightGray() * alpha;
    if (!valid)
    {
        color = Calc::HexToColor(u"918988") * alpha;
        color2 = Calc::HexToColor(u"7a6f6d") * alpha;
    }
    else if (bestTime)
    {
        color = Calc::HexToColor(u"fad768") * alpha;
        color2 = Calc::HexToColor(u"cfa727") * alpha;
    }
    else if (finished)
    {
        color = Calc::HexToColor(u"6ded87") * alpha;
        color2 = Calc::HexToColor(u"43d14c") * alpha;
    }
    
    {
        const System::String& str_ = timeString;
        for (int i_ = 0; i_ < str_.get_Length(); ++i_)
        {
            char16_t c = str_[i_];
            
            if (c == u'.')
            {
                num = scale * 0.7f;
                num3 -= 5.f * scale;
            }
            Microsoft::Xna::Framework::Color color3 = (c == u':' || c == u'.' || num < scale) ? color2 : color;
            float num4 = (((c == u':' || c == u'.') ? SpeedrunTimerDisplay::spacerWidth : SpeedrunTimerDisplay::numberWidth) + 4.f) * num;
            font->DrawOutline(fontFaceSize, System::Convert::ToString(c), Microsoft::Xna::Framework::Vector2(num2 + num4 / 2.f, num3), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * num, color3, 2.f, Microsoft::Xna::Framework::Color::get_Black());
            num2 += num4;
        }}
}

float SpeedrunTimerDisplay::GetTimeWidth(System::String timeString, float scale /* = 1.f*/)
{
    float num = scale;
    float num2 = 0.f;
    
    {
        const System::String& str_ = timeString;
        for (int i_ = 0; i_ < str_.get_Length(); ++i_)
        {
            char16_t c = str_[i_];
            
            if (c == u'.')
            {
                num = scale * 0.7f;
            }
            float num3 = (((c == u':' || c == u'.') ? SpeedrunTimerDisplay::spacerWidth : SpeedrunTimerDisplay::numberWidth) + 4.f) * num;
            num2 += num3;
        }}
    return num2;
}

SpeedrunTimerDisplay::~SpeedrunTimerDisplay()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SpeedrunTimerDisplay::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SpeedrunTimerDisplay::bg", this->bg);
    result.Add("Celeste::SpeedrunTimerDisplay::wiggler", this->wiggler);
}
#endif

} // namespace Celeste
