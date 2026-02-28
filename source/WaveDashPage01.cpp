#include "WaveDashPage01.h"

#include <system/scope_guard.h>

#include "WaveDashPresentation.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Language.h"
#include "Dialog.h"
#include "Audio.h"
#include "AreaCompleteTitle.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2705360292u, ::Celeste::WaveDashPage01, ThisTypeBaseTypesInfo);

WaveDashPage01::WaveDashPage01() : subtitleEase(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Transition = Celeste::WaveDashPage::Transitions::ScaleIn;
    this->ClearColor = Calc::HexToColor(u"9fc5e8");
}

void WaveDashPage01::Added(System::SharedPtr<WaveDashPresentation> presentation)
{
    Celeste::WaveDashPage::Added(presentation);
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPage01::Routine()
{
    Audio::SetAltMusic(u"event:/new_content/music/lvl10/intermission_powerpoint");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    this->title = System::MakeObject<AreaCompleteTitle>(Microsoft::Xna::Framework::Vector2((float)Celeste::WaveDashPage::get_Width() / 2.f, (float)Celeste::WaveDashPage::get_Height() / 2.f - 100.f), Dialog::Clean(u"WAVEDASH_PAGE1_TITLE", nullptr), 2.f, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    while (this->subtitleEase < 1.f)
    {
        this->subtitleEase = Calc::Approach(this->subtitleEase, 1.f, Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void WaveDashPage01::Update()
{
    if (this->title != nullptr)
    {
        this->title->Update();
    }
}

void WaveDashPage01::Render()
{
    if (this->title != nullptr)
    {
        this->title->Render();
    }
    if (this->subtitleEase > 0.f)
    {
        Microsoft::Xna::Framework::Vector2 position((float)Celeste::WaveDashPage::get_Width() / 2.f, (float)Celeste::WaveDashPage::get_Height() / 2.f + 80.f);
        float x = 1.f + Ease::BigBackIn(1.f - this->subtitleEase) * 2.f;
        float y = 0.25f + Ease::BigBackIn(this->subtitleEase) * 0.75f;
        ActiveFont::Draw(Dialog::Clean(u"WAVEDASH_PAGE1_SUBTITLE", nullptr), position, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2(x, y), Microsoft::Xna::Framework::Color::get_Black() * 0.8f);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPage01::GetSharedMembers(System::Object::shared_members_type& result) const
{
    WaveDashPage::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPage01::title", this->title);
}
#endif

} // namespace Celeste
