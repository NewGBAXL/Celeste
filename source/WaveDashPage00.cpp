#include "WaveDashPage00.h"

#include <system/scope_guard.h>
#include <system/globalization/culture_info.h>
#include <system/date_time.h>

#include "WaveDashPresentation.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Audio.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2705360291u, ::Celeste::WaveDashPage00, ThisTypeBaseTypesInfo);

WaveDashPage00::WaveDashPage00() : selected(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->taskbarColor = Calc::HexToColor(u"d9d3b1");
    
    this->AutoProgress = true;
    this->ClearColor = Calc::HexToColor(u"118475");
    this->time = System::DateTime::get_Now().ToString(u"h:mm tt", System::Globalization::CultureInfo::CreateSpecificCulture(u"en-US"));
    this->pptIcon = Microsoft::Xna::Framework::Vector2(600.f, 500.f);
    this->cursor = Microsoft::Xna::Framework::Vector2(1000.f, 700.f);
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPage00::Routine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.MoveCursor (this.cursor + new Vector2 (0f, -80f), 0.3f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.MoveCursor (this.pptIcon, 0.8f);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.7f;
    
    this->selected = true;
    Audio::Play(u"event:/new_content/game/10_farewell/ppt_doubleclick");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->selected = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->selected = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.08f;
    
    this->selected = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->Presentation->ScaleInPoint = this->pptIcon;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPage00::MoveCursor(Microsoft::Xna::Framework::Vector2 to, float time)
{
    Microsoft::Xna::Framework::Vector2 from = this->cursor;
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() / time)
    {
        this->cursor = from + (to - from) * Ease::SineOut(t);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void WaveDashPage00::Update()
{
}

void WaveDashPage00::Render()
{
    this->DrawIcon(Microsoft::Xna::Framework::Vector2(160.f, 120.f), u"desktop/mymountain_icon", Dialog::Clean(u"WAVEDASH_DESKTOP_MYPC", nullptr));
    this->DrawIcon(Microsoft::Xna::Framework::Vector2(160.f, 320.f), u"desktop/recyclebin_icon", Dialog::Clean(u"WAVEDASH_DESKTOP_RECYCLEBIN", nullptr));
    this->DrawIcon(this->pptIcon, u"desktop/wavedashing_icon", Dialog::Clean(u"WAVEDASH_DESKTOP_POWERPOINT", nullptr));
    this->DrawTaskbar();
    this->Presentation->get_Gfx()->idx_get(u"desktop/cursor")->DrawCentered(this->cursor);
}

void WaveDashPage00::DrawTaskbar()
{
    Draw::Rect(0.f, (float)Celeste::WaveDashPage::get_Height() - 80.f, (float)Celeste::WaveDashPage::get_Width(), 80.f, this->taskbarColor);
    Draw::Rect(0.f, (float)Celeste::WaveDashPage::get_Height() - 80.f, (float)Celeste::WaveDashPage::get_Width(), 4.f, Microsoft::Xna::Framework::Color::get_White() * 0.5f);
    System::SharedPtr<MTexture> mtexture = this->Presentation->get_Gfx()->idx_get(u"desktop/startberry");
    float num = 64.f;
    float num2 = num / (float)mtexture->get_Height() * 0.7f;
    System::String text = Dialog::Clean(u"WAVEDASH_DESKTOP_STARTBUTTON", nullptr);
    float num3 = 0.6f;
    float width = (float)mtexture->get_Width() * num2 + ActiveFont::Measure(text).X * num3 + 32.f;
    Microsoft::Xna::Framework::Vector2 vector(8.f, (float)Celeste::WaveDashPage::get_Height() - 80.f + 8.f);
    Draw::Rect(vector.X, vector.Y, width, num, Microsoft::Xna::Framework::Color::get_White() * 0.5f);
    mtexture->DrawJustified(vector + Microsoft::Xna::Framework::Vector2(8.f, num / 2.f), Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2::get_One() * num2);
    ActiveFont::Draw(text, vector + Microsoft::Xna::Framework::Vector2((float)mtexture->get_Width() * num2 + 16.f, num / 2.f), Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * num3, Microsoft::Xna::Framework::Color::get_Black() * 0.8f);
    ActiveFont::Draw(this->time, Microsoft::Xna::Framework::Vector2((float)Celeste::WaveDashPage::get_Width() - 24.f, (float)Celeste::WaveDashPage::get_Height() - 40.f), Microsoft::Xna::Framework::Vector2(1.f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.6f, Microsoft::Xna::Framework::Color::get_Black() * 0.8f);
}

void WaveDashPage00::DrawIcon(Microsoft::Xna::Framework::Vector2 position, System::String icon, System::String text)
{
    bool flag = this->cursor.X > position.X - 64.f && this->cursor.Y > position.Y - 64.f && this->cursor.X < position.X + 64.f && this->cursor.Y < position.Y + 80.f;
    if (this->selected && flag)
    {
        Draw::Rect(position.X - 80.f, position.Y - 80.f, 160.f, 200.f, Microsoft::Xna::Framework::Color::get_White() * 0.25f);
    }
    if (flag)
    {
        this->DrawDottedRect(position.X - 80.f, position.Y - 80.f, 160.f, 200.f);
    }
    System::SharedPtr<MTexture> mtexture = this->Presentation->get_Gfx()->idx_get(icon);
    float scale = 128.f / (float)mtexture->get_Height();
    mtexture->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White(), scale);
    ActiveFont::Draw(text, position + Microsoft::Xna::Framework::Vector2(0.f, 80.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.6f, (this->selected && flag) ? Microsoft::Xna::Framework::Color::get_Black() : Microsoft::Xna::Framework::Color::get_White());
}

void WaveDashPage00::DrawDottedRect(float x, float y, float w, float h)
{
    float num = 4.f;
    Draw::Rect(x, y, w, num, Microsoft::Xna::Framework::Color::get_White());
    Draw::Rect(x + w - num, y, num, h, Microsoft::Xna::Framework::Color::get_White());
    Draw::Rect(x, y, num, h, Microsoft::Xna::Framework::Color::get_White());
    Draw::Rect(x, y + h - num, w, num, Microsoft::Xna::Framework::Color::get_White());
    if (!this->selected)
    {
        for (float num2 = 4.f; num2 < w; num2 += num * 2.f)
        {
            Draw::Rect(x + num2, y, num, num, this->ClearColor);
            Draw::Rect(x + w - num2, y + h - num, num, num, this->ClearColor);
        }
        for (float num3 = 4.f; num3 < h; num3 += num * 2.f)
        {
            Draw::Rect(x, y + num3, num, num, this->ClearColor);
            Draw::Rect(x + w - num, y + h - num3, num, num, this->ClearColor);
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPage00::GetSharedMembers(System::Object::shared_members_type& result) const
{
    WaveDashPage::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPage00::taskbarColor", this->taskbarColor);
    result.Add("Celeste::WaveDashPage00::pptIcon", this->pptIcon);
    result.Add("Celeste::WaveDashPage00::cursor", this->cursor);
}
#endif

} // namespace Celeste
