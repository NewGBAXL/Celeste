#include "WaveDashPage03.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/convert.h>

#include "WaveDashPresentation.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Audio.h"
#include "AreaCompleteTitle.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2705360294u, ::Celeste::WaveDashPage03, ThisTypeBaseTypesInfo);

WaveDashPage03::WaveDashPage03() : clipArtEase(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Transition = Celeste::WaveDashPage::Transitions::Blocky;
    this->ClearColor = Calc::HexToColor(u"d9ead3");
    this->title = Dialog::Clean(u"WAVEDASH_PAGE3_TITLE", nullptr);
    this->titleDisplayed = u"";
}

void WaveDashPage03::Added(System::SharedPtr<WaveDashPresentation> presentation)
{
    Celeste::WaveDashPage::Added(presentation);
    this->clipArt = presentation->get_Gfx()->idx_get(u"moveset");
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPage03::Routine()
{
    while (this->titleDisplayed.get_Length() < this->title.get_Length())
    {
        this->titleDisplayed += System::Convert::ToString(this->title[this->titleDisplayed.get_Length()]);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.05f;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.PressButton ();
    
    Audio::Play(u"event:/new_content/game/10_farewell/ppt_wavedash_whoosh");
    while (this->clipArtEase < 1.f)
    {
        this->clipArtEase = Calc::Approach(this->clipArtEase, 1.f, Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->infoText = FancyText::Parse(Dialog::Get(u"WAVEDASH_PAGE3_INFO", nullptr), Celeste::WaveDashPage::get_Width() - 240, 32, 1.f, System::Nullable<Microsoft::Xna::Framework::Color>(Microsoft::Xna::Framework::Color::get_Black() * 0.7f), nullptr);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.PressButton ();
    
    Audio::Play(u"event:/new_content/game/10_farewell/ppt_its_easy");
    this->easyText = System::MakeObject<AreaCompleteTitle>(Microsoft::Xna::Framework::Vector2((float)Celeste::WaveDashPage::get_Width() / 2.f, (float)(Celeste::WaveDashPage::get_Height() - 150)), Dialog::Clean(u"WAVEDASH_PAGE3_EASY", nullptr), 2.f, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void WaveDashPage03::Update()
{
    if (this->easyText != nullptr)
    {
        this->easyText->Update();
    }
}

void WaveDashPage03::Render()
{
    ActiveFont::DrawOutline(this->titleDisplayed, Microsoft::Xna::Framework::Vector2(128.f, 100.f), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One() * 1.5f, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
    if (this->clipArtEase > 0.f)
    {
        Microsoft::Xna::Framework::Vector2 scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + (1.f - this->clipArtEase) * 3.f) * 0.8f;
        float rotation = (1.f - this->clipArtEase) * 8.f;
        Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White() * this->clipArtEase;
        this->clipArt->DrawCentered(Microsoft::Xna::Framework::Vector2((float)Celeste::WaveDashPage::get_Width() / 2.f, (float)Celeste::WaveDashPage::get_Height() / 2.f - 90.f), color, scale, rotation);
    }
    if (this->infoText != nullptr)
    {
        this->infoText->Draw(Microsoft::Xna::Framework::Vector2((float)Celeste::WaveDashPage::get_Width() / 2.f, (float)(Celeste::WaveDashPage::get_Height() - 350)), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One(), 1.f, 0, std::numeric_limits<int32_t>::max());
    }
    if (this->easyText != nullptr)
    {
        this->easyText->Render();
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPage03::GetSharedMembers(System::Object::shared_members_type& result) const
{
    WaveDashPage::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPage03::clipArt", this->clipArt);
    result.Add("Celeste::WaveDashPage03::infoText", this->infoText);
    result.Add("Celeste::WaveDashPage03::easyText", this->easyText);
}
#endif

} // namespace Celeste
