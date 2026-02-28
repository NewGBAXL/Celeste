#include "Postcard.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/collections/ienumerator_ng.h>

#include "Tags.h"
#include "SaveData.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Audio.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3911441625u, ::Celeste::Postcard, ThisTypeBaseTypesInfo);

const float Postcard::TextScale = 0.7f;

Postcard::Postcard(System::String msg, int32_t area)
    : Postcard(msg, System::String(u"event:/ui/main/postcard_ch") + area + u"_in", System::String(u"event:/ui/main/postcard_ch") + area + u"_out")
{
}

Postcard::Postcard(System::String msg, System::String sfxEventIn, System::String sfxEventOut) : alpha(1.f), scale(1.f)
    , rotation(0), buttonEase(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Visible = false;
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    this->sfxEventIn = sfxEventIn;
    this->sfxEventOut = sfxEventOut;
    this->postcard = GFX::Gui->idx_get(u"postcard");
    this->text = FancyText::Parse(msg, (int32_t)((float)(this->postcard->get_Width() - 120) / 0.7f), -1, 1.f, System::Nullable<Microsoft::Xna::Framework::Color>(Microsoft::Xna::Framework::Color::get_Black() * 0.6f), nullptr);
}

System::SharedPtr<System::Collections::IEnumerator> Postcard::DisplayRoutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.EaseIn ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.75f;
    
    while (!Input::MenuConfirm->get_Pressed())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::Play(u"event:/ui/main/button_lowkey");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.EaseOut ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Postcard::EaseIn()
{
    Audio::Play(this->sfxEventIn);
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2((float)Engine::get_Width(), (float)Engine::get_Height()) / 2.f;
    Microsoft::Xna::Framework::Vector2 from = vector + Microsoft::Xna::Framework::Vector2(0.f, 200.f);
    Microsoft::Xna::Framework::Vector2 to = vector;
    float rFrom = -0.1f;
    float rTo = 0.05f;
    this->Visible = true;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 0.8f)
    {
        this->Position = from + (to - from) * Ease::CubeOut(p);
        this->alpha = Ease::CubeOut(p);
        this->rotation = rFrom + (rTo - rFrom) * Ease::CubeOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::Add(this->easeButtonIn = System::MakeObject<Coroutine>(this->EaseButtinIn(), true));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Postcard::EaseButtinIn()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.75f;
    
    while ((this->buttonEase += Engine::get_DeltaTime() * 2.f) < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Postcard::EaseOut()
{
    Audio::Play(this->sfxEventOut);
    if (this->easeButtonIn != nullptr)
    {
        this->easeButtonIn->RemoveSelf();
    }
    Microsoft::Xna::Framework::Vector2 from = this->Position;
    Microsoft::Xna::Framework::Vector2 to = Microsoft::Xna::Framework::Vector2((float)Engine::get_Width(), (float)Engine::get_Height()) / 2.f + Microsoft::Xna::Framework::Vector2(0.f, -200.f);
    float rFrom = this->rotation;
    float rTo = this->rotation + 0.1f;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        this->Position = from + (to - from) * Ease::CubeIn(p);
        this->alpha = 1.f - Ease::CubeIn(p);
        this->rotation = rFrom + (rTo - rFrom) * Ease::CubeIn(p);
        this->buttonEase = Calc::Approach(this->buttonEase, 0.f, Engine::get_DeltaTime() * 8.f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->alpha = 0.f;
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Postcard::BeforeRender()
{
    if (this->target == nullptr)
    {
        this->target = VirtualContent::CreateRenderTarget(u"postcard", this->postcard->get_Width(), this->postcard->get_Height(), false, true, 0);
    }
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->target));
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
    Draw::get_SpriteBatch()->Begin();
    System::String text = Dialog::Clean(u"FILE_DEFAULT", nullptr);
    if (SaveData::Instance != nullptr && Dialog::Language->CanDisplay(SaveData::Instance->Name))
    {
        text = SaveData::Instance->Name;
    }
    this->postcard->Draw(Microsoft::Xna::Framework::Vector2::get_Zero());
    ActiveFont::Draw(text, Microsoft::Xna::Framework::Vector2(115.f, 30.f), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One() * 0.9f, Microsoft::Xna::Framework::Color::get_Black() * 0.7f);
    this->text->DrawJustifyPerLine(Microsoft::Xna::Framework::Vector2((float)this->postcard->get_Width(), (float)this->postcard->get_Height()) / 2.f + Microsoft::Xna::Framework::Vector2(0.f, 40.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.7f, 1.f, 0, std::numeric_limits<int32_t>::max());
    Draw::get_SpriteBatch()->End();
}

void Postcard::Render()
{
    if (this->target != nullptr)
    {
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->target)), this->Position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->target->get_Bounds()), Microsoft::Xna::Framework::Color::get_White() * this->alpha, this->rotation, Microsoft::Xna::Framework::Vector2((float)this->target->get_Width(), (float)this->target->get_Height()) / 2.f, this->scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
    }
    if (this->buttonEase > 0.f)
    {
        Input::GuiButton(Input::MenuConfirm, Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion")->DrawCentered(Microsoft::Xna::Framework::Vector2((float)(Engine::get_Width() - 120), (float)(Engine::get_Height() - 100) - 20.f * Ease::CubeOut(this->buttonEase)), Microsoft::Xna::Framework::Color::get_White() * Ease::CubeOut(this->buttonEase));
    }
}

void Postcard::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Entity::Removed(scene);
}

void Postcard::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Entity::SceneEnd(scene);
}

void Postcard::Dispose()
{
    if (this->target != nullptr)
    {
        this->target->Dispose();
    }
    this->target.reset();
}

Postcard::~Postcard()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Postcard::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Postcard::postcard", this->postcard);
    result.Add("Celeste::Postcard::target", this->target);
    result.Add("Celeste::Postcard::text", this->text);
    result.Add("Celeste::Postcard::easeButtonIn", this->easeButtonIn);
}
#endif

} // namespace Celeste
