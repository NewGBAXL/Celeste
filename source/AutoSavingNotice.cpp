#include "AutoSavingNotice.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/action.h>
#include <functional>

#include "Monocle/Wiggler.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Language.h"
#include "GFX.h"
#include "Dialog.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3444868810u, ::Celeste::AutoSavingNotice, ThisTypeBaseTypesInfo);

const System::String AutoSavingNotice::title = u"autosaving_title_PC";
const System::String AutoSavingNotice::desc = u"autosaving_desc_PC";
const float AutoSavingNotice::duration = 3.f;
Microsoft::Xna::Framework::Color AutoSavingNotice::TextColor = Microsoft::Xna::Framework::Color::get_White();

void AutoSavingNotice::_anonymous_method_0(System::SharedPtr<AutoSavingNotice> self, float f)
{
    this->icon->Rotation = f * 0.1f;
}

AutoSavingNotice::AutoSavingNotice() : Display(true), StillVisible(false), ForceClose(false), ease(0), timer(0)
    , startTimer(0.5f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->icon = GFX::GuiSpriteBank->Create(u"save");
    
    this->icon->Visible = false;
    this->wiggler = Wiggler::Create(0.4f, 4.f, static_cast<System::Action<float>>(std::bind(&AutoSavingNotice::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false);
}

void AutoSavingNotice::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Renderer::Update(scene);
    if (this->startTimer > 0.f)
    {
        this->startTimer -= Engine::get_DeltaTime();
        if (this->startTimer <= 0.f)
        {
            this->icon->Play(u"start", false, false);
            this->icon->Visible = true;
        }
    }
    if (scene->OnInterval(1.f))
    {
        this->wiggler->Start();
    }
    bool flag = this->ForceClose || (!this->Display && this->timer >= 1.f);
    this->ease = Calc::Approach(this->ease, (float)((!flag) ? 1 : 0), Engine::get_DeltaTime());
    this->timer += Engine::get_DeltaTime() / 3.f;
    this->StillVisible = (this->Display || this->ease > 0.f);
    this->wiggler->Update();
    this->icon->Update();
    if (flag && !System::String::IsNullOrEmpty(this->icon->get_CurrentAnimationID()) && System::ObjectExt::Equals(this->icon->get_CurrentAnimationID(), u"idle"))
    {
        this->icon->Play(u"end", false, false);
    }
}

void AutoSavingNotice::Render(System::SharedPtr<Monocle::Scene> scene)
{
    float num = Ease::CubeInOut(this->ease);
    Microsoft::Xna::Framework::Color color = AutoSavingNotice::TextColor * num;
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr, nullptr, Engine::ScreenMatrix);
    ActiveFont::Draw(Dialog::Clean(u"autosaving_title_PC", nullptr), Microsoft::Xna::Framework::Vector2(960.f, 480.f - 30.f * num), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Vector2::get_One(), color);
    if (this->icon->Visible)
    {
        this->icon->set_RenderPosition(Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) / 2.f);
        this->icon->Render();
    }
    ActiveFont::Draw(Dialog::Clean(u"autosaving_desc_PC", nullptr), Microsoft::Xna::Framework::Vector2(960.f, 600.f + 30.f * num), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One(), color);
    Draw::get_SpriteBatch()->End();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AutoSavingNotice::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Renderer::GetSharedMembers(result);
    
    result.Add("Celeste::AutoSavingNotice::icon", this->icon);
    result.Add("Celeste::AutoSavingNotice::wiggler", this->wiggler);
}
#endif

} // namespace Celeste
