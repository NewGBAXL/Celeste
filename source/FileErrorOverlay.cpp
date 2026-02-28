#include "FileErrorOverlay.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "TextMenu.h"
#include "SaveLoadIcon.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Language.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1763570925u, ::Celeste::FileErrorOverlay, ThisTypeBaseTypesInfo);

bool FileErrorOverlay::get_Open()
{
    return pr_Open;
}

void FileErrorOverlay::set_Open(bool value)
{
    pr_Open = value;
}

bool FileErrorOverlay::get_TryAgain()
{
    return pr_TryAgain;
}

void FileErrorOverlay::set_TryAgain(bool value)
{
    pr_TryAgain = value;
}

bool FileErrorOverlay::get_Ignore()
{
    return pr_Ignore;
}

void FileErrorOverlay::set_Ignore(bool value)
{
    pr_Ignore = value;
}

FileErrorOverlay::FileErrorOverlay(FileErrorOverlay::Error mode) : pr_Open(false), pr_TryAgain(false)
    , pr_Ignore(false), mode(((Celeste::FileErrorOverlay::Error)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Open(true);
    this->mode = mode;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
    Engine::get_Scene()->Add(System::MakeSharedPtr(this));
}

System::SharedPtr<System::Collections::IEnumerator> FileErrorOverlay::Routine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.FadeIn ();
    
    System::Details::LambdaCaptureHolder<bool> _lch_waiting = true;
    bool &waiting = _lch_waiting.GetCapture();
    System::Details::LambdaCaptureHolder<int32_t> _lch_option = 0;
    int32_t &option = _lch_option.GetCapture();
    Audio::Play(u"event:/ui/main/message_confirm");
    this->menu = System::MakeObject<TextMenu>();
    this->menu->Add(System::MakeObject<TextMenu::Header>(Dialog::Clean(u"savefailed_title", nullptr)));
    this->menu->Add(System::MakeObject<TextMenu::Button>(Dialog::Clean((this->mode == Celeste::FileErrorOverlay::Error::Save) ? System::String(u"savefailed_retry") : System::String(u"loadfailed_goback"), nullptr))->Pressed(static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_option, &option, _lch_waiting, &waiting]() -> void
    {
        option = 0;
        waiting = false;
    })).template AddHeldVariable<System::Action<>>("option", option).template AddHeldVariable<System::Action<>>("waiting", waiting)));
    this->menu->Add(System::MakeObject<TextMenu::Button>(Dialog::Clean(u"savefailed_ignore", nullptr))->Pressed(static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_option, &option, _lch_waiting, &waiting]() -> void
    {
        option = 1;
        waiting = false;
    })).template AddHeldVariable<System::Action<>>("option", option).template AddHeldVariable<System::Action<>>("waiting", waiting)));
    while (waiting)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->menu.reset();
    this->set_Ignore((option == 1));
    this->set_TryAgain((option == 0));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.FadeOut ();
    
    this->set_Open(false);
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void FileErrorOverlay::Update()
{
    Monocle::Entity::Update();
    if (this->menu != nullptr)
    {
        this->menu->Update();
    }
    if (SaveLoadIcon::Instance != nullptr && SaveLoadIcon::Instance->get_Scene() == Celeste::Overlay::get_Scene())
    {
        SaveLoadIcon::Instance->Update();
    }
}

void FileErrorOverlay::Render()
{
    Celeste::Overlay::RenderFade();
    if (this->menu != nullptr)
    {
        this->menu->Render();
    }
    Monocle::Entity::Render();
}

FileErrorOverlay::~FileErrorOverlay()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FileErrorOverlay::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Overlay::GetSharedMembers(result);
    
    result.Add("Celeste::FileErrorOverlay::mode", this->mode);
    result.Add("Celeste::FileErrorOverlay::menu", this->menu);
}
#endif

} // namespace Celeste
