#include "OuiOptions.h"

#include "UserIO.h"
#include "TextMenu.h"
#include "Settings.h"
#include "Overworld.h"
#include "OuiMainMenu.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "MenuOptions.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3289822372u, ::Celeste::OuiOptions, ThisTypeBaseTypesInfo);

const float OuiOptions::onScreenX = 960.f;
const float OuiOptions::offScreenX = 2880.f;

void OuiOptions::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
}

void OuiOptions::ReloadMenu()
{
    Microsoft::Xna::Framework::Vector2 position = Microsoft::Xna::Framework::Vector2::get_Zero();
    int32_t num = -1;
    if (this->menu != nullptr)
    {
        position = this->menu->Position;
        num = this->menu->Selection;
        Celeste::Oui::get_Scene()->Remove(this->menu);
    }
    this->menu = MenuOptions::Create(false, nullptr);
    if (num >= 0)
    {
        this->menu->Selection = num;
        this->menu->Position = position;
    }
    Celeste::Oui::get_Scene()->Add(this->menu);
}

System::SharedPtr<System::Collections::IEnumerator> OuiOptions::Enter(System::SharedPtr<Oui> from)
{
    this->ReloadMenu();
    this->menu->Visible = (this->Visible = true);
    this->menu->Focused = false;
    this->currentLanguage = (this->startLanguage = Settings::Instance->Language);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        this->menu->set_X(2880.f + -1920.f * Ease::CubeOut(p));
        this->alpha = Ease::CubeOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->menu->Focused = true;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiOptions::Leave(System::SharedPtr<Oui> next)
{
    Audio::Play(u"event:/ui/main/whoosh_large_out");
    this->menu->Focused = false;
    UserIO::SaveHandler(false, true);
    while (UserIO::get_Saving())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        this->menu->set_X(960.f + 1920.f * Ease::CubeIn(p));
        this->alpha = 1.f - Ease::CubeIn(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (this->startLanguage != Settings::Instance->Language)
    {
        Celeste::Oui::get_Overworld()->ReloadMenus(Celeste::Overworld::StartMode::ReturnFromOptions);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->menu->Visible = (this->Visible = false);
    this->menu->RemoveSelf();
    this->menu.reset();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiOptions::Update()
{
    if (this->menu != nullptr && this->menu->Focused && Celeste::Oui::get_Selected() && Input::MenuCancel->get_Pressed())
    {
        Audio::Play(u"event:/ui/main/button_back");
        Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiMainMenu> >();
    }
    if (Celeste::Oui::get_Selected() && this->currentLanguage != Settings::Instance->Language)
    {
        this->currentLanguage = Settings::Instance->Language;
        this->ReloadMenu();
    }
    Monocle::Entity::Update();
}

void OuiOptions::Render()
{
    if (this->alpha > 0.f)
    {
        Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * this->alpha * 0.4f);
    }
    Monocle::Entity::Render();
}

OuiOptions::OuiOptions() : alpha(0)
{
}

OuiOptions::~OuiOptions()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiOptions::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Oui::GetSharedMembers(result);
    
    result.Add("Celeste::OuiOptions::menu", this->menu);
}
#endif

} // namespace Celeste
