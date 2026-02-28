#include "Selfie.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <functional>

#include "Tags.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tween.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3374195921u, ::Celeste::Selfie, ThisTypeBaseTypesInfo);

Selfie::Selfie(System::SharedPtr<Level> level) : waitForKeyPress(false), timer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    this->level = level;
}

System::SharedPtr<System::Collections::IEnumerator> Selfie::PictureRoutine(System::String photo /* = u"selfie"*/)
{
    this->level->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.OpenRoutine (photo);
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.WaitForInput ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.EndRoutine ();
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Selfie::FilterRoutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.OpenRoutine ("selfie");
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    System::Details::LambdaCaptureHolder<System::SharedPtr<MTexture>> _lch_tex = GFX::Portraits->idx_get(u"selfieFilter");
    System::SharedPtr<MTexture> &tex = _lch_tex.GetCapture();
    this->overImage = System::MakeObject<Image>(tex);
    this->overImage->Visible = false;
    this->overImage->CenterOrigin();
    System::Details::LambdaCaptureHolder<int32_t> _lch_atWidth = 0;
    int32_t &atWidth = _lch_atWidth.GetCapture();
    this->tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::SineInOut, 0.4f, true);
    auto self = System::SharedPtr<Selfie>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    this->tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_tex, &tex, _lch_atWidth, &atWidth, self](System::SharedPtr<Tween> t) -> void
    {
        int32_t num = (int32_t)System::Math::Round((double)Microsoft::Xna::Framework::MathHelper::Lerp(0.f, (float)tex->get_Width(), t->get_Eased()));
        if (num != atWidth)
        {
            atWidth = num;
            self->overImage->Texture = tex->GetSubtexture(tex->get_Width() - atWidth, 0, atWidth, tex->get_Height(), nullptr);
            self->overImage->Visible = true;
            self->overImage->Origin.X = (float)(atWidth - tex->get_Width() / 2);
        }
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("tex", tex).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("atWidth", atWidth).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Audio::Play(u"event:/game/02_old_site/theoselfie_photo_filter");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.tween.Wait ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.WaitForInput ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.EndRoutine ();
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Selfie::OpenRoutine(System::String selfie /* = u"selfie"*/)
{
    Audio::Play(u"event:/game/02_old_site/theoselfie_photo_in");
    this->image = System::MakeObject<Image>(GFX::Portraits->idx_get(selfie));
    this->image->CenterOrigin();
    float percent = 0.f;
    while (percent < 1.f)
    {
        percent += Engine::get_DeltaTime();
        this->image->Position = Microsoft::Xna::Framework::Vector2::Lerp(Microsoft::Xna::Framework::Vector2(992.f, 1080.f + this->image->get_Height() / 2.f), Microsoft::Xna::Framework::Vector2(960.f, 540.f), Ease::CubeOut(percent));
        this->image->Rotation = Microsoft::Xna::Framework::MathHelper::Lerp(0.5f, 0.f, Ease::BackOut(percent));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Selfie::WaitForInput()
{
    this->waitForKeyPress = true;
    while (!Input::MenuCancel->get_Pressed() && !Input::MenuConfirm->get_Pressed())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::Play(u"event:/ui/main/button_lowkey");
    this->waitForKeyPress = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Selfie::EndRoutine()
{
    Audio::Play(u"event:/game/02_old_site/theoselfie_photo_out");
    float percent = 0.f;
    while (percent < 1.f)
    {
        percent += Engine::get_DeltaTime() * 2.f;
        this->image->Position = Microsoft::Xna::Framework::Vector2::Lerp(Microsoft::Xna::Framework::Vector2(960.f, 540.f), Microsoft::Xna::Framework::Vector2(928.f, -this->image->get_Height() / 2.f), Ease::BackIn(percent));
        this->image->Rotation = Microsoft::Xna::Framework::MathHelper::Lerp(0.f, -0.15f, Ease::BackIn(percent));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    this->level->Remove(System::MakeSharedPtr(this));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Selfie::Update()
{
    if (this->tween != nullptr && this->tween->Active)
    {
        this->tween->Update();
    }
    if (this->waitForKeyPress)
    {
        this->timer += Engine::get_DeltaTime();
    }
}

void Selfie::Render()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level != nullptr && (level->get_FrozenOrPaused() || level->RetryPlayerCorpse != nullptr || level->SkippingCutscene))
    {
        return;
    }
    if (this->image != nullptr && this->image->Visible)
    {
        this->image->Render();
        if (this->overImage != nullptr && this->overImage->Visible)
        {
            this->overImage->Position = this->image->Position;
            this->overImage->Rotation = this->image->Rotation;
            this->overImage->Scale = this->image->Scale;
            this->overImage->Render();
        }
    }
    if (this->waitForKeyPress)
    {
        GFX::Gui->idx_get(u"textboxbutton")->DrawCentered(this->image->Position + Microsoft::Xna::Framework::Vector2(this->image->get_Width() / 2.f + 40.f, this->image->get_Height() / 2.f + (float)((System::Math::Modulus(this->timer,1.f) < 0.25f) ? 6 : 0)));
    }
}

Selfie::~Selfie()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Selfie::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Selfie::level", this->level);
    result.Add("Celeste::Selfie::image", this->image);
    result.Add("Celeste::Selfie::overImage", this->overImage);
    result.Add("Celeste::Selfie::tween", this->tween);
}
#endif

} // namespace Celeste
