#include "CS03_Memo.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/math.h>
#include <system/io/path.h>
#include <system/enum_helpers.h>
#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "Tags.h"
#include "Settings.h"
#include "Player.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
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
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "BeforeRenderHook.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2116937670u, ::Celeste::CS03_Memo::MemoPage, ThisTypeBaseTypesInfo);

const float CS03_Memo::MemoPage::TextScale = 0.75f;
const float CS03_Memo::MemoPage::PaperScale = 1.5f;

CS03_Memo::MemoPage::MemoPage() : textDownscale(1.f), alpha(1.f), scale(1.f), rotation(0), timer(0), easingOut(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    this->atlas = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Memo"), Monocle::Atlas::AtlasDataFormat::Packer);
    this->paper = this->atlas->idx_get(u"memo");
    if (this->atlas->Has(System::String(u"title_") + Settings::Instance->Language))
    {
        this->title = this->atlas->idx_get(System::String(u"title_") + Settings::Instance->Language);
    }
    else
    {
        this->title = this->atlas->idx_get(u"title_english");
    }
    float num = (float)this->paper->get_Width() * 1.5f - 120.f;
    this->text = FancyText::Parse(Dialog::Get(u"CH3_MEMO", nullptr), (int32_t)(num / 0.75f), -1, 1.f, System::Nullable<Microsoft::Xna::Framework::Color>(Microsoft::Xna::Framework::Color::get_Black() * 0.6f), nullptr);
    float num2 = this->text->WidestLine() * 0.75f;
    if (num2 > num)
    {
        this->textDownscale = num / num2;
    }
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(static_cast<void(MemoPage::*)()>(&MemoPage::BeforeRender), this))));
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Memo::MemoPage::EaseIn()
{
    Audio::Play(u"event:/game/03_resort/memo_in");
    Microsoft::Xna::Framework::Vector2 from((float)(Engine::get_Width() / 2), (float)(Engine::get_Height() + 100));
    Microsoft::Xna::Framework::Vector2 to((float)(Engine::get_Width() / 2), (float)(Engine::get_Height() / 2 - 150));
    float rFrom = -0.1f;
    float rTo = 0.05f;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        this->Position = from + (to - from) * Ease::CubeOut(p);
        this->alpha = Ease::CubeOut(p);
        this->rotation = rFrom + (rTo - rFrom) * Ease::CubeOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Memo::MemoPage::Wait()
{
    float start = this->Position.Y;
    int32_t index = 0;
    while (!Input::MenuCancel->get_Pressed())
    {
        float num = start - (float)(index * 400);
        this->Position.Y = this->Position.Y + (num - this->Position.Y) * (1.f - (float)System::Math::Pow(0.009999999776482582, (double)Engine::get_DeltaTime()));
        if (Input::MenuUp->get_Pressed() && index > 0)
        {
            int32_t num2 = index;
            index = num2 - 1;
        }
        else if (index < 2)
        {
            if ((Input::MenuDown->get_Pressed() && !Input::MenuDown->get_Repeating()) || Input::MenuConfirm->get_Pressed())
            {
                int32_t num2 = index;
                index = num2 + 1;
            }
        }
        else if (Input::MenuConfirm->get_Pressed())
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::Play(u"event:/ui/main/button_lowkey");
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Memo::MemoPage::EaseOut()
{
    Audio::Play(u"event:/game/03_resort/memo_out");
    this->easingOut = true;
    Microsoft::Xna::Framework::Vector2 from = this->Position;
    Microsoft::Xna::Framework::Vector2 to((float)(Engine::get_Width() / 2), (float)(-(float)this->target->get_Height()));
    float rFrom = this->rotation;
    float rTo = this->rotation + 0.1f;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 1.5f)
    {
        this->Position = from + (to - from) * Ease::CubeIn(p);
        this->alpha = 1.f - Ease::CubeIn(p);
        this->rotation = rFrom + (rTo - rFrom) * Ease::CubeIn(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS03_Memo::MemoPage::BeforeRender()
{
    if (this->target == nullptr)
    {
        this->target = VirtualContent::CreateRenderTarget(u"oshiro-memo", (int32_t)((float)this->paper->get_Width() * 1.5f), (int32_t)((float)this->paper->get_Height() * 1.5f), false, true, 0);
    }
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->target));
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend);
    this->paper->Draw(Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White(), 1.5f);
    this->title->Draw(Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White(), 1.5f);
    this->text->Draw(Microsoft::Xna::Framework::Vector2((float)this->paper->get_Width() * 1.5f / 2.f, 210.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.75f * this->textDownscale, 1.f, 0, std::numeric_limits<int32_t>::max());
    Draw::get_SpriteBatch()->End();
}

void CS03_Memo::MemoPage::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->target != nullptr)
    {
        this->target->Dispose();
    }
    this->target.reset();
    this->atlas->Dispose();
    Monocle::Entity::Removed(scene);
}

void CS03_Memo::MemoPage::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->target != nullptr)
    {
        this->target->Dispose();
    }
    this->target.reset();
    this->atlas->Dispose();
    Monocle::Entity::SceneEnd(scene);
}

void CS03_Memo::MemoPage::Update()
{
    this->timer += Engine::get_DeltaTime();
    Monocle::Entity::Update();
}

void CS03_Memo::MemoPage::Render()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level != nullptr && (level->get_FrozenOrPaused() || level->RetryPlayerCorpse != nullptr || level->SkippingCutscene))
    {
        return;
    }
    if (this->target != nullptr)
    {
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->target)), this->Position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->target->get_Bounds()), Microsoft::Xna::Framework::Color::get_White() * this->alpha, this->rotation, Microsoft::Xna::Framework::Vector2((float)this->target->get_Width(), 0.f) / 2.f, this->scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
        if (!this->easingOut)
        {
            GFX::Gui->idx_get(u"textboxbutton")->DrawCentered(this->Position + Microsoft::Xna::Framework::Vector2((float)(this->target->get_Width() / 2 + 40), (float)(this->target->get_Height() + ((System::Math::Modulus(this->timer,1.f) < 0.25f) ? 6 : 0))));
        }
    }
}

CS03_Memo::MemoPage::~MemoPage()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS03_Memo::MemoPage::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::CS03_Memo::MemoPage::atlas", this->atlas);
    result.Add("Celeste::CS03_Memo::MemoPage::paper", this->paper);
    result.Add("Celeste::CS03_Memo::MemoPage::title", this->title);
    result.Add("Celeste::CS03_Memo::MemoPage::target", this->target);
    result.Add("Celeste::CS03_Memo::MemoPage::text", this->text);
}
#endif


RTTI_INFO_IMPL_HASH(1196790749u, ::Celeste::CS03_Memo, ThisTypeBaseTypesInfo);

const System::String CS03_Memo::ReadOnceFlag = u"memo_read";

CS03_Memo::CS03_Memo(System::SharedPtr<Player> player) : CutsceneEntity(true, false)
{
    this->player = player;
}

void CS03_Memo::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS03_Memo::Routine()
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    if (!this->Level->Session->GetFlag(u"memo_read"))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("ch3_memo_opening", new Func<IEnumerator>[0]);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.1f;
        
    }
    this->memo = System::MakeObject<CS03_Memo::MemoPage>();
    Celeste::CutsceneEntity::get_Scene()->Add(this->memo);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.memo.EaseIn ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.memo.Wait ();
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.memo.EaseOut ();
    
    this->memo.reset();
    Celeste::CutsceneEntity::EndCutscene(this->Level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS03_Memo::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    level->Session->SetFlag(u"memo_read", true);
    if (this->memo != nullptr)
    {
        this->memo->RemoveSelf();
    }
}

CS03_Memo::~CS03_Memo()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS03_Memo::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS03_Memo::player", this->player);
    result.Add("Celeste::CS03_Memo::memo", this->memo);
}
#endif

} // namespace Celeste
