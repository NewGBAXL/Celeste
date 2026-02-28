#include "WaveDashPage.h"

#include "WaveDashPresentation.h"
#include "Monocle/VirtualButton.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(823253795u, ::Celeste::WaveDashPage, ThisTypeBaseTypesInfo);

int32_t WaveDashPage::get_Width()
{
    return this->Presentation->ScreenWidth;
}

int32_t WaveDashPage::get_Height()
{
    return this->Presentation->ScreenHeight;
}

void WaveDashPage::Added(System::SharedPtr<WaveDashPresentation> presentation)
{
    this->Presentation = presentation;
}

void WaveDashPage::Update()
{
}

void WaveDashPage::Render()
{
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPage::PressButton()
{
    this->WaitingForInput = true;
    while (!Input::MenuConfirm->get_Pressed())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->WaitingForInput = false;
    Audio::Play(u"event:/new_content/game/10_farewell/ppt_mouseclick");
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

WaveDashPage::WaveDashPage() : Transition(((Celeste::WaveDashPage::Transitions)0)), AutoProgress(false)
    , WaitingForInput(false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPage::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPage::Presentation", this->Presentation);
    result.Add("Celeste::WaveDashPage::ClearColor", this->ClearColor);
    result.Add("Celeste::WaveDashPage::Transition", this->Transition);
}
#endif

} // namespace Celeste
