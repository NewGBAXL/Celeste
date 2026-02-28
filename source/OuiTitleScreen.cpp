#include "OuiTitleScreen.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "Settings.h"
#include "OuiMainMenu.h"
#include "MountainRenderer.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tween.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Celeste.h"
#include "Audio.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2888434474u, ::Celeste::OuiTitleScreen, ThisTypeBaseTypesInfo);

MountainCamera OuiTitleScreen::MountainTarget = MountainCamera(Microsoft::Xna::Framework::Vector3(0.f, 12.f, 24.f), MountainRenderer::RotateLookAt);
const float OuiTitleScreen::TextY = 1000.f;
const float OuiTitleScreen::TextOutY = 1200.f;
const int32_t OuiTitleScreen::ReflectionSliceSize = 4;

OuiTitleScreen::OuiTitleScreen() : alpha(0), fade(0)
    , version(System::String(u"v.") + Celeste::Celeste::Instance->Version), hideConfirmButton(false), textY(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->logo = System::MakeObject<Image>(GFX::Gui->idx_get(u"logo"));
    this->logo->CenterOrigin();
    this->logo->Position = Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) / 2.f;
    this->title = GFX::Gui->idx_get(u"title");
    this->reflections = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MTexture>>>();
    for (int32_t i = this->title->get_Height() - 4; i > 0; i -= 4)
    {
        this->reflections->Add(this->title->GetSubtexture(0, i, this->title->get_Width(), 4, nullptr));
    }
    if (Celeste::Celeste::PlayMode != Celeste::Celeste::PlayModes::Normal)
    {
        if (System::String(u"").get_Length() > 0)
        {
            this->version += u"\n";
        }
        this->version = this->version + u"\n" + System::ObjectExt::ToString(Celeste::Celeste::PlayMode) + u" Build";
    }
    if (Settings::Instance->LaunchWithFMODLiveUpdate)
    {
        this->version += u"\nFMOD Live Update Enabled";
    }
}

bool OuiTitleScreen::IsStart(System::SharedPtr<Celeste::Overworld> overworld, Celeste::Overworld::StartMode start)
{
    if (start == Celeste::Overworld::StartMode::Titlescreen)
    {
        overworld->ShowInputUI = false;
        overworld->Mountain->SnapCamera(-1, OuiTitleScreen::MountainTarget, false);
        this->textY = 1000.f;
        this->alpha = 1.f;
        this->fade = 1.f;
        return true;
    }
    this->textY = 1200.f;
    return false;
}

System::SharedPtr<System::Collections::IEnumerator> OuiTitleScreen::Enter(System::SharedPtr<Oui> from)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    Celeste::Oui::get_Overworld()->ShowInputUI = false;
    MountainCamera camera = Celeste::Oui::get_Overworld()->Mountain->get_Camera();
    Microsoft::Xna::Framework::Vector3 rotateLookAt = MountainRenderer::RotateLookAt;
    Microsoft::Xna::Framework::Vector3 value = Calc::SafeNormalize((camera.Position - Microsoft::Xna::Framework::Vector3(rotateLookAt.X, camera.Position.Y - 2.f, rotateLookAt.Z)));
    MountainCamera transform(MountainRenderer::RotateLookAt + value * 20.f, camera.Target);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->FadeBgTo(1.f), true));
    this->hideConfirmButton = false;
    this->Visible = true;
    Celeste::Oui::get_Overworld()->Mountain->EaseCamera(-1, transform, System::Nullable<float>(2.f), false, false);
    System::Details::LambdaCaptureHolder<float> _lch_start = this->textY;
    float &start = _lch_start.GetCapture();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeInOut, 0.6f, true);
    auto self = System::SharedPtr<OuiTitleScreen>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_start, &start, self](System::SharedPtr<Tween> t) -> void
    {
        self->alpha = t->get_Percent();
        self->textY = Microsoft::Xna::Framework::MathHelper::Lerp(start, 1000.f, t->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("start", start).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return tween.Wait ();
    
    Celeste::Oui::get_Overworld()->Mountain->SnapCamera(-1, OuiTitleScreen::MountainTarget, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiTitleScreen::Leave(System::SharedPtr<Oui> next)
{
    Celeste::Oui::get_Overworld()->ShowInputUI = true;
    Celeste::Oui::get_Overworld()->Mountain->GotoRotationMode();
    System::Details::LambdaCaptureHolder<float> _lch_start = this->textY;
    float &start = _lch_start.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeInOut, 0.6f, true);
    auto self = System::SharedPtr<OuiTitleScreen>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_start, &start, self](System::SharedPtr<Tween> t) -> void
    {
        self->alpha = 1.f - t->get_Percent();
        self->textY = Microsoft::Xna::Framework::MathHelper::Lerp(start, 1200.f, t->get_Eased());
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("start", start).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return tween.Wait ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.FadeBgTo (0f);
    
    this->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OuiTitleScreen::FadeBgTo(float to)
{
    while (this->fade != to)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->fade = Calc::Approach(this->fade, to, Engine::get_DeltaTime() * 2.f);
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OuiTitleScreen::Update()
{
    int32_t gamepad = -1;
    if (Celeste::Oui::get_Selected() && Input::AnyGamepadConfirmPressed(gamepad) && !this->hideConfirmButton)
    {
        Input::set_Gamepad(gamepad);
        Audio::Play(u"event:/ui/main/title_firstinput");
        Celeste::Oui::get_Overworld()->Goto<System::SharedPtr<OuiMainMenu> >();
    }
    Monocle::Entity::Update();
}

void OuiTitleScreen::Render()
{
    Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * this->fade);
    if (!this->hideConfirmButton)
    {
        Input::GuiButton(Input::MenuConfirm, Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion")->DrawJustified(Microsoft::Xna::Framework::Vector2(1840.f, this->textY), Microsoft::Xna::Framework::Vector2(1.f, 1.f), Microsoft::Xna::Framework::Color::get_White() * this->alpha, 1.f);
    }
    ActiveFont::Draw(this->version, Microsoft::Xna::Framework::Vector2(80.f, this->textY), Microsoft::Xna::Framework::Vector2(0.f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.5f, Microsoft::Xna::Framework::Color::get_DarkSlateBlue());
    if (this->alpha > 0.f)
    {
        float num = Microsoft::Xna::Framework::MathHelper::Lerp(0.5f, 1.f, Ease::SineOut(this->alpha));
        this->logo->Color = Microsoft::Xna::Framework::Color::get_White() * this->alpha;
        this->logo->Scale = Microsoft::Xna::Framework::Vector2::get_One() * num;
        this->logo->Render();
        float num2 = Celeste::Oui::get_Scene()->TimeActive * 3.f;
        float num3 = 1.f / (float)this->reflections->get_Count() * 6.2831855f * 2.f;
        float scaleFactor = (float)this->title->get_Width() / this->logo->get_Width() * num;
        for (int32_t i = 0; i < this->reflections->get_Count(); i++)
        {
            float num4 = (float)i / (float)this->reflections->get_Count();
            float x = (float)System::Math::Sin((double)num2) * 32.f * num4;
            Microsoft::Xna::Framework::Vector2 position = Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) / 2.f + Microsoft::Xna::Framework::Vector2(x, this->logo->get_Height() * 0.5f + (float)(i * 4)) * scaleFactor;
            float scale = Ease::CubeIn(1.f - num4) * this->alpha * 0.9f;
            this->reflections->idx_get(i)->DrawJustified(position, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Color::get_White() * scale, Microsoft::Xna::Framework::Vector2(1.f, -1.f) * scaleFactor);
            num2 += num3 * ((float)System::Math::Sin((double)(Celeste::Oui::get_Scene()->TimeActive + (float)i * 6.2831855f * 0.04f)) + 1.f);
        }
    }
}

OuiTitleScreen::~OuiTitleScreen()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiTitleScreen::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Oui::GetSharedMembers(result);
    
    result.Add("Celeste::OuiTitleScreen::logo", this->logo);
    result.Add("Celeste::OuiTitleScreen::title", this->title);
    result.Add("Celeste::OuiTitleScreen::reflections", this->reflections);
}
#endif

} // namespace Celeste
