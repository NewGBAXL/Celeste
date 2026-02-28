#include "OuiCredits.h"

#include "OVR.h"
#include "Overworld.h"
#include "OuiMainMenu.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Credits.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(149696u, ::Celeste::OuiCredits, ThisTypeBaseTypesInfo);

void OuiCredits::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->Position = this->offScreen;
    this->Visible = false;
}

System::SharedPtr<System::Collections::IEnumerator> OuiCredits::Enter(System::SharedPtr<Oui> from)
{
    Audio::SetMusic(u"event:/music/menu/credits", true, true);
    Celeste::Oui::get_Overworld()->ShowConfirmUI = false;
    Credits::BorderColor = Microsoft::Xna::Framework::Color::get_Black();
    this->credits = System::MakeObject<Credits>(0.5f, 1.f, true, false);
    this->credits->Enabled = false;
    this->Visible = true;
    this->vignetteAlpha = 0.f;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        this->Position = this->offScreen + (this->onScreen - this->offScreen) * Ease::CubeOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiCredits::Leave(System::SharedPtr<Oui> next)
{
    Audio::Play(u"event:/ui/main/whoosh_large_out");
    Celeste::Oui::get_Overworld()->SetNormalMusic();
    Celeste::Oui::get_Overworld()->ShowConfirmUI = true;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        this->Position = this->onScreen + (this->offScreen - this->onScreen) * Ease::CubeIn(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiCredits::Update()
{
    if (this->Focused && (Input::MenuCancel->get_Pressed() || this->credits->BottomTimer > 3.f))
    {
        Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiMainMenu> >();
    }
    if (this->credits != nullptr)
    {
        this->credits->Update();
        this->credits->Enabled = (this->Focused && Celeste::Oui::get_Selected());
    }
    this->vignetteAlpha = Calc::Approach(this->vignetteAlpha, (float)(Celeste::Oui::get_Selected() ? 1 : 0), Engine::get_DeltaTime() * (Celeste::Oui::get_Selected() ? 1.f : 4.f));
    Monocle::Entity::Update();
}

void OuiCredits::Render()
{
    if (this->vignetteAlpha > 0.f)
    {
        Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * this->vignetteAlpha * 0.4f);
        OVR::Atlas->idx_get(u"vignette")->Draw(Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White() * Ease::CubeInOut(this->vignetteAlpha), 1.f);
    }
    if (this->credits != nullptr)
    {
        this->credits->Render(this->Position);
    }
}

OuiCredits::OuiCredits() : onScreen(Microsoft::Xna::Framework::Vector2(960.f, 0.f))
    , offScreen(Microsoft::Xna::Framework::Vector2(3840.f, 0.f)), vignetteAlpha(0)
{
}

OuiCredits::~OuiCredits()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiCredits::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Oui::GetSharedMembers(result);
    
    result.Add("Celeste::OuiCredits::onScreen", this->onScreen);
    result.Add("Celeste::OuiCredits::offScreen", this->offScreen);
    result.Add("Celeste::OuiCredits::credits", this->credits);
}
#endif

} // namespace Celeste
