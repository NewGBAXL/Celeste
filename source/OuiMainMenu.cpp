#include "OuiMainMenu.h"

#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "TextMenu.h"
#include "Settings.h"
#include "SaveData.h"
#include "Pico8/Emulator.h"
#include "OuiTitleScreen.h"
#include "OuiOptions.h"
#include "OuiFileSelect.h"
#include "OuiCredits.h"
#include "OuiChapterSelect.h"
#include "MountainRenderer.h"
#include "MountainCamera.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "MenuButton.h"
#include "MainMenuSmallButton.h"
#include "MainMenuClimb.h"
#include "Maddy3D.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "FadeWipe.h"
#include "Celeste.h"
#include "Audio.h"


using namespace Celeste::Pico8;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1357741810u, ::Celeste::OuiMainMenu, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 OuiMainMenu::TargetPosition = Microsoft::Xna::Framework::Vector2(160.f, 160.f);
Microsoft::Xna::Framework::Vector2 OuiMainMenu::TweenFrom = Microsoft::Xna::Framework::Vector2(-500.f, 160.f);
Microsoft::Xna::Framework::Color OuiMainMenu::UnselectedColor = Microsoft::Xna::Framework::Color::get_White();
Microsoft::Xna::Framework::Color OuiMainMenu::SelectedColorA = TextMenu::HighlightColorA;
Microsoft::Xna::Framework::Color OuiMainMenu::SelectedColorB = TextMenu::HighlightColorB;
const float OuiMainMenu::IconWidth = 64.f;
const float OuiMainMenu::IconSpacing = 20.f;

Microsoft::Xna::Framework::Color OuiMainMenu::get_SelectionColor()
{
    if (!Settings::Instance->DisableFlashes && !Celeste::Oui::get_Scene()->BetweenInterval(0.1f))
    {
        return OuiMainMenu::SelectedColorB;
    }
    return OuiMainMenu::SelectedColorA;
}

OuiMainMenu::OuiMainMenu() : ease(0), startOnOptions(false), mountainStartFront(false)
{
    this->buttons = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MenuButton>>>();
}

void OuiMainMenu::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->Position = OuiMainMenu::TweenFrom;
    this->CreateButtons();
}

void OuiMainMenu::CreateButtons()
{
    
    {
        auto menuButton_enumerator = (this->buttons)->GetEnumerator();
        while (menuButton_enumerator->MoveNext())
        {
            auto&& menuButton = menuButton_enumerator->get_Current();
            
            menuButton->RemoveSelf();
        }
    }
    this->buttons->Clear();
    Microsoft::Xna::Framework::Vector2 vector(320.f, 160.f);
    Microsoft::Xna::Framework::Vector2 value(-640.f, 0.f);
    this->climbButton = System::MakeObject<MainMenuClimb>(System::MakeSharedPtr(this), vector, vector + value, static_cast<System::Action<>>(System::Delegate<void()>(&OuiMainMenu::OnBegin, this)));
    if (!this->startOnOptions)
    {
        this->climbButton->StartSelected();
    }
    this->buttons->Add(this->climbButton);
    vector += Microsoft::Xna::Framework::Vector2::get_UnitY() * this->climbButton->get_ButtonHeight();
    vector.X -= 140.f;
    if (Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Debug)
    {
        System::SharedPtr<MainMenuSmallButton> mainMenuSmallButton = System::MakeObject<MainMenuSmallButton>(u"menu_debug", u"menu/options", System::MakeSharedPtr(this), vector, vector + value, static_cast<System::Action<>>(System::Delegate<void()>(&OuiMainMenu::OnDebug, this)));
        this->buttons->Add(mainMenuSmallButton);
        vector += Microsoft::Xna::Framework::Vector2::get_UnitY() * mainMenuSmallButton->get_ButtonHeight();
    }
    if (Settings::Instance->Pico8OnMainMenu || Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Debug || Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Event)
    {
        System::SharedPtr<MainMenuSmallButton> mainMenuSmallButton2 = System::MakeObject<MainMenuSmallButton>(u"menu_pico8", u"menu/pico8", System::MakeSharedPtr(this), vector, vector + value, static_cast<System::Action<>>(System::Delegate<void()>(&OuiMainMenu::OnPico8, this)));
        this->buttons->Add(mainMenuSmallButton2);
        vector += Microsoft::Xna::Framework::Vector2::get_UnitY() * mainMenuSmallButton2->get_ButtonHeight();
    }
    System::SharedPtr<MainMenuSmallButton> mainMenuSmallButton3 = System::MakeObject<MainMenuSmallButton>(u"menu_options", u"menu/options", System::MakeSharedPtr(this), vector, vector + value, static_cast<System::Action<>>(System::Delegate<void()>(&OuiMainMenu::OnOptions, this)));
    if (this->startOnOptions)
    {
        mainMenuSmallButton3->StartSelected();
    }
    this->buttons->Add(mainMenuSmallButton3);
    vector += Microsoft::Xna::Framework::Vector2::get_UnitY() * mainMenuSmallButton3->get_ButtonHeight();
    System::SharedPtr<MainMenuSmallButton> mainMenuSmallButton4 = System::MakeObject<MainMenuSmallButton>(u"menu_credits", u"menu/credits", System::MakeSharedPtr(this), vector, vector + value, static_cast<System::Action<>>(System::Delegate<void()>(&OuiMainMenu::OnCredits, this)));
    this->buttons->Add(mainMenuSmallButton4);
    vector += Microsoft::Xna::Framework::Vector2::get_UnitY() * mainMenuSmallButton4->get_ButtonHeight();
    System::SharedPtr<MainMenuSmallButton> mainMenuSmallButton5 = System::MakeObject<MainMenuSmallButton>(u"menu_exit", u"menu/exit", System::MakeSharedPtr(this), vector, vector + value, static_cast<System::Action<>>(System::Delegate<void()>(&OuiMainMenu::OnExit, this)));
    this->buttons->Add(mainMenuSmallButton5);
    vector += Microsoft::Xna::Framework::Vector2::get_UnitY() * mainMenuSmallButton5->get_ButtonHeight();
    for (int32_t i = 0; i < this->buttons->get_Count(); i++)
    {
        if (i > 0)
        {
            this->buttons->idx_get(i)->UpButton = this->buttons->idx_get(i - 1);
        }
        if (i < this->buttons->get_Count() - 1)
        {
            this->buttons->idx_get(i)->DownButton = this->buttons->idx_get(i + 1);
        }
        Celeste::Oui::get_Scene()->Add(this->buttons->idx_get(i));
    }
    if (this->Visible && this->Focused)
    {
        auto menuButton2_enumerator = (this->buttons)->GetEnumerator();
        while (menuButton2_enumerator->MoveNext())
        {
            auto&& menuButton2 = menuButton2_enumerator->get_Current();
            
            menuButton2->Position = menuButton2->TargetPosition;
        }
    }
}

void OuiMainMenu::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    
    {
        auto entity_enumerator = (this->buttons)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            scene->Remove(entity);
        }
    }
    Monocle::Entity::Removed(scene);
}

bool OuiMainMenu::IsStart(System::SharedPtr<Celeste::Overworld> overworld, Celeste::Overworld::StartMode start)
{
    if (start == Celeste::Overworld::StartMode::ReturnFromOptions)
    {
        this->startOnOptions = true;
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Enter(nullptr), true));
        return true;
    }
    if (start == Celeste::Overworld::StartMode::MainMenu)
    {
        this->mountainStartFront = true;
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Enter(nullptr), true));
        return true;
    }
    return start == Celeste::Overworld::StartMode::ReturnFromOptions || start == Celeste::Overworld::StartMode::ReturnFromPico8;
}

System::SharedPtr<System::Collections::IEnumerator> OuiMainMenu::Enter(System::SharedPtr<Oui> from)
{
    if (System::ObjectExt::Is<OuiTitleScreen>(from) || System::ObjectExt::Is<OuiFileSelect>(from))
    {
        Audio::Play(u"event:/ui/main/whoosh_list_in");
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.1f;
        
    }
    if (System::ObjectExt::Is<OuiTitleScreen>(from))
    {
        MenuButton::ClearSelection(Celeste::Oui::get_Scene());
        this->climbButton->StartSelected();
    }
    this->Visible = true;
    if (this->mountainStartFront)
    {
        Celeste::Oui::get_Overworld()->Mountain->SnapCamera(-1, MountainCamera(Microsoft::Xna::Framework::Vector3(0.f, 6.f, 12.f), MountainRenderer::RotateLookAt), false);
    }
    Celeste::Oui::get_Overworld()->Mountain->GotoRotationMode();
    Celeste::Oui::get_Overworld()->Maddy->Hide(true);
    
    {
        auto menuButton_enumerator = (this->buttons)->GetEnumerator();
        while (menuButton_enumerator->MoveNext())
        {
            auto&& menuButton = menuButton_enumerator->get_Current();
            
            menuButton->TweenIn(0.2f);
        }
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->Focused = true;
    this->mountainStartFront = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiMainMenu::_anonymous_method_0(System::SharedPtr<OuiMainMenu> self, System::SharedPtr<Monocle::Tween> t)
{
    this->ease = 1.f - t->get_Eased();
    this->Position = Microsoft::Xna::Framework::Vector2::Lerp(OuiMainMenu::TargetPosition, OuiMainMenu::TweenFrom, t->get_Eased());
}

System::SharedPtr<System::Collections::IEnumerator> OuiMainMenu::Leave(System::SharedPtr<Oui> next)
{
    this->Focused = false;
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeInOut, 0.2f, true);
    tween->OnUpdate = std::bind(&OuiMainMenu::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(tween);
    bool keepClimb = this->climbButton->get_Selected() && !(System::ObjectExt::Is<OuiTitleScreen>(next));
    
    {
        auto menuButton_enumerator = (this->buttons)->GetEnumerator();
        while (menuButton_enumerator->MoveNext())
        {
            auto&& menuButton = menuButton_enumerator->get_Current();
            
            if (menuButton != this->climbButton || !keepClimb)
            {
                menuButton->TweenOut(0.2f);
            }
        }
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    if (keepClimb)
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->SlideClimbOutLate(), true));
    }
    else
    {
        this->Visible = false;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiMainMenu::SlideClimbOutLate()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->climbButton->TweenOut(0.2f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    this->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiMainMenu::Update()
{
    if (Celeste::Oui::get_Selected() && this->Focused && Input::MenuCancel->get_Pressed())
    {
        this->Focused = false;
        Audio::Play(u"event:/ui/main/whoosh_list_out");
        Audio::Play(u"event:/ui/main/button_back");
        Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiTitleScreen> >();
    }
    Monocle::Entity::Update();
}

void OuiMainMenu::Render()
{
    auto menuButton_enumerator = (this->buttons)->GetEnumerator();
    while (menuButton_enumerator->MoveNext())
    {
        auto&& menuButton = menuButton_enumerator->get_Current();
        
        if (menuButton->get_Scene() == Celeste::Oui::get_Scene())
        {
            menuButton->Render();
        }
    }
}

void OuiMainMenu::OnDebug()
{
    Audio::Play(u"event:/ui/main/whoosh_list_out");
    Audio::Play(u"event:/ui/main/button_select");
    SaveData::InitializeDebugMode(true);
    Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiChapterSelect> >();
}

void OuiMainMenu::OnBegin()
{
    Audio::Play(u"event:/ui/main/whoosh_list_out");
    Audio::Play(u"event:/ui/main/button_climb");
    if (Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Event)
    {
        SaveData::InitializeDebugMode(false);
        Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiChapterSelect> >();
        return;
    }
    Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiFileSelect> >();
}

void OuiMainMenu::_anonymous_method_1(System::SharedPtr<OuiMainMenu> self)
{
    this->Focused = true;
    Celeste::Oui::get_Overworld()->EnteringPico8 = true;
    SaveData::Instance.reset();
    SaveData::NoFileAssistChecks();
    Engine::set_Scene(System::MakeObject<Pico8::Emulator>(Celeste::Oui::get_Overworld(), 0, 0));
}

void OuiMainMenu::OnPico8()
{
    Audio::Play(u"event:/ui/main/button_select");
    this->Focused = false;
    System::MakeObject<FadeWipe>(Celeste::Oui::get_Scene(), false, static_cast<System::Action<>>(std::bind(&OuiMainMenu::_anonymous_method_1, this, System::MakeSharedPtr(this))));
}

void OuiMainMenu::OnOptions()
{
    Audio::Play(u"event:/ui/main/button_select");
    Audio::Play(u"event:/ui/main/whoosh_large_in");
    Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiOptions> >();
}

void OuiMainMenu::OnCredits()
{
    Audio::Play(u"event:/ui/main/button_select");
    Audio::Play(u"event:/ui/main/whoosh_large_in");
    Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiCredits> >();
}

void OuiMainMenu::_anonymous_method_2()
{
    Engine::set_Scene(System::MakeObject<Monocle::Scene>());
    Engine::get_Instance()->Exit();
}

void OuiMainMenu::OnExit()
{
    Audio::Play(u"event:/ui/main/button_select");
    this->Focused = false;
    System::MakeObject<FadeWipe>(Celeste::Oui::get_Scene(), false, static_cast<System::Action<>>(&OuiMainMenu::_anonymous_method_2));
}

OuiMainMenu::~OuiMainMenu()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiMainMenu::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Oui::GetSharedMembers(result);
    
    result.Add("Celeste::OuiMainMenu::climbButton", this->climbButton);
    result.Add("Celeste::OuiMainMenu::buttons", this->buttons);
}
#endif

} // namespace Celeste
