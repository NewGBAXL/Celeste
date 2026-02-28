#include "UnlockEverythingThingy.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <functional>

#include "Settings.h"
#include "Session.h"
#include "SaveData.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "LevelExit.h"
#include "Level.h"
#include "Input.h"
#include "HiresSnow.h"
#include "FMOD/Studio/EventInstance.h"
#include "FadeWipe.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(446539787u, ::Celeste::UnlockEverythingThingy, ThisTypeBaseTypesInfo);

UnlockEverythingThingy::UnlockEverythingThingy()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::CheatListener::AddInput(u'u', static_cast<System::Func<bool>>(static_cast<std::function<bool()>>([]() -> bool
    {
        return Input::MenuUp->get_Pressed() && !Input::MenuUp->get_Repeating();
    })));
    Monocle::CheatListener::AddInput(u'd', static_cast<System::Func<bool>>(static_cast<std::function<bool()>>([]() -> bool
    {
        return Input::MenuDown->get_Pressed() && !Input::MenuDown->get_Repeating();
    })));
    Monocle::CheatListener::AddInput(u'r', static_cast<System::Func<bool>>(static_cast<std::function<bool()>>([]() -> bool
    {
        return Input::MenuRight->get_Pressed() && !Input::MenuRight->get_Repeating();
    })));
    Monocle::CheatListener::AddInput(u'l', static_cast<System::Func<bool>>(static_cast<std::function<bool()>>([]() -> bool
    {
        return Input::MenuLeft->get_Pressed() && !Input::MenuLeft->get_Repeating();
    })));
    Monocle::CheatListener::AddInput(u'A', static_cast<System::Func<bool>>(static_cast<std::function<bool()>>([]() -> bool
    {
        return Input::MenuConfirm->get_Pressed();
    })));
    Monocle::CheatListener::AddInput(u'L', static_cast<System::Func<bool>>(static_cast<std::function<bool()>>([]() -> bool
    {
        return Input::MenuJournal->get_Pressed();
    })));
    Monocle::CheatListener::AddInput(u'R', static_cast<System::Func<bool>>(static_cast<std::function<bool()>>([]() -> bool
    {
        return Input::Grab->get_Pressed() && !Input::MenuJournal->get_Pressed();
    })));
    Monocle::CheatListener::AddCheat(u"lrLRuudlRA", static_cast<System::Action<>>(System::Delegate<void()>(&UnlockEverythingThingy::EnteredCheat, this)));
    this->Logging = true;
}

void UnlockEverythingThingy::EnteredCheat()
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Level>> _lch_level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    System::SharedPtr<Level> &level = _lch_level.GetCapture();
    level->PauseLock = true;
    level->Frozen = true;
    level->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    Audio::Play(u"event:/game/06_reflection/feather_bubble_get", (System::AsCast<Celeste::Level>(Monocle::CheatListener::get_Scene()))->Camera->Position + Microsoft::Xna::Framework::Vector2(160.f, 90.f));
    auto self = System::SharedPtr<UnlockEverythingThingy>(this);
    System::MakeObject<FadeWipe>(Monocle::CheatListener::get_Scene(), false, static_cast<System::Action<>>(static_cast<std::function<void()>>([_lch_level, &level, self]() -> void
    {
        self->UnlockEverything(level);
    })).template AddHeldVariable<System::Action<>>("level", level).template AddHeldVariable<System::Action<>>("self", self))->Duration = 2.f;
    Monocle::Entity::RemoveSelf();
}

void UnlockEverythingThingy::UnlockEverything(System::SharedPtr<Level> level)
{
    SaveData::Instance->RevealedChapter9 = true;
    SaveData::Instance->UnlockedAreas = SaveData::Instance->get_MaxArea();
    SaveData::Instance->CheatMode = true;
    Settings::Instance->Pico8OnMainMenu = true;
    Settings::Instance->VariantsUnlocked = true;
    level->Session->InArea = false;
    Engine::set_Scene(System::MakeObject<LevelExit>(Celeste::LevelExit::Mode::GiveUp, level->Session, nullptr));
}

UnlockEverythingThingy::~UnlockEverythingThingy()
{
}

} // namespace Celeste
