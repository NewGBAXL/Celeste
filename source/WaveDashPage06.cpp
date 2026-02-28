#include "WaveDashPage06.h"

#include <system/scope_guard.h>

#include "WaveDashPresentation.h"
#include "Monocle/MTexture.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Audio.h"
#include "AreaCompleteTitle.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2705360297u, ::Celeste::WaveDashPage06, ThisTypeBaseTypesInfo);

WaveDashPage06::WaveDashPage06()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Transition = Celeste::WaveDashPage::Transitions::Rotate3D;
    this->ClearColor = Calc::HexToColor(u"d9d2e9");
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPage06::Routine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    Audio::Play(u"event:/new_content/game/10_farewell/ppt_happy_wavedashing");
    this->title = System::MakeObject<AreaCompleteTitle>(Microsoft::Xna::Framework::Vector2((float)Celeste::WaveDashPage::get_Width() / 2.f, 150.f), Dialog::Clean(u"WAVEDASH_PAGE6_TITLE", nullptr), 2.f, true);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void WaveDashPage06::Update()
{
    if (this->title != nullptr)
    {
        this->title->Update();
    }
}

void WaveDashPage06::Render()
{
    this->Presentation->get_Gfx()->idx_get(u"Bird Clip Art")->DrawCentered(Microsoft::Xna::Framework::Vector2((float)Celeste::WaveDashPage::get_Width(), (float)Celeste::WaveDashPage::get_Height()) / 2.f, Microsoft::Xna::Framework::Color::get_White(), 1.5f);
    if (this->title != nullptr)
    {
        this->title->Render();
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPage06::GetSharedMembers(System::Object::shared_members_type& result) const
{
    WaveDashPage::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPage06::title", this->title);
}
#endif

} // namespace Celeste
