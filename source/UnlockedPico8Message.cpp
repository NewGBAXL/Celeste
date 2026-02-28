#include "UnlockedPico8Message.h"

#include <system/collections/ienumerator_ng.h>

#include "Tags.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/PixelFontSize.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Language.h"
#include "Input.h"
#include "GFX.h"
#include "Dialog.h"
#include "Celeste.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(199591648u, ::Celeste::UnlockedPico8Message, ThisTypeBaseTypesInfo);

UnlockedPico8Message::UnlockedPico8Message(System::Action<> callback /* = nullptr*/) : alpha(0)
    , waitForKeyPress(false), timer(0)
{
    this->callback = callback;
}

void UnlockedPico8Message::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::PauseUpdate)));
    this->text = ActiveFont::get_FontSize()->AutoNewline(Dialog::Clean(u"PICO8_UNLOCKED", nullptr), 900);
    Monocle::Entity::set_Depth(-10000);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> UnlockedPico8Message::Routine()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    level->PauseLock = true;
    level->Paused = true;
    while ((this->alpha += Engine::get_DeltaTime() / 0.5f) < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->alpha = 1.f;
    this->waitForKeyPress = true;
    while (!Input::MenuConfirm->get_Pressed())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->waitForKeyPress = false;
    while ((this->alpha -= Engine::get_DeltaTime() / 0.5f) > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->alpha = 0.f;
    level->PauseLock = false;
    level->Paused = false;
    Monocle::Entity::RemoveSelf();
    if (this->callback != nullptr)
    {
        this->callback();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void UnlockedPico8Message::Update()
{
    this->timer += Engine::get_DeltaTime();
    Monocle::Entity::Update();
}

void UnlockedPico8Message::Render()
{
    float num = Ease::CubeOut(this->alpha);
    Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * num * 0.8f);
    GFX::Gui->idx_get(u"pico8")->DrawJustified(Celeste::Celeste::get_TargetCenter() + Microsoft::Xna::Framework::Vector2(0.f, -64.f * (1.f - num) - 16.f), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Color::get_White() * num);
    Microsoft::Xna::Framework::Vector2 position = Celeste::Celeste::get_TargetCenter() + Microsoft::Xna::Framework::Vector2(0.f, 64.f * (1.f - num) + 16.f);
    Microsoft::Xna::Framework::Vector2 vector = ActiveFont::Measure(this->text);
    ActiveFont::Draw(this->text, position, Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_White() * num);
    if (this->waitForKeyPress)
    {
        GFX::Gui->idx_get(u"textboxbutton")->DrawCentered(Celeste::Celeste::get_TargetCenter() + Microsoft::Xna::Framework::Vector2(vector.X / 2.f + 32.f, vector.Y + 48.f + (float)((System::Math::Modulus(this->timer,1.f) < 0.25f) ? 6 : 0)));
    }
}

UnlockedPico8Message::~UnlockedPico8Message()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void UnlockedPico8Message::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::UnlockedPico8Message::callback", this->callback);
}
#endif

} // namespace Celeste
