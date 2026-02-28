#include "CS02_Journal.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/enum_helpers.h>
#include <system/collections/ienumerator_ng.h>
#include <cstdint>

#include "Tags.h"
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

RTTI_INFO_IMPL_HASH(973978633u, ::Celeste::CS02_Journal::PoemPage, ThisTypeBaseTypesInfo);

const float CS02_Journal::PoemPage::TextScale = 0.7f;

CS02_Journal::PoemPage::PoemPage() : alpha(1.f), scale(1.f), rotation(0), timer(0), easingOut(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    this->paper = GFX::Gui->idx_get(u"poempage");
    this->text = FancyText::Parse(Dialog::Get(u"CH2_POEM", nullptr), (int32_t)((float)(this->paper->get_Width() - 120) / 0.7f), -1, 1.f, System::Nullable<Microsoft::Xna::Framework::Color>(Microsoft::Xna::Framework::Color::get_Black() * 0.6f), nullptr);
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(static_cast<void(PoemPage::*)()>(&PoemPage::BeforeRender), this))));
}

System::SharedPtr<System::Collections::IEnumerator> CS02_Journal::PoemPage::EaseIn()
{
    Audio::Play(u"event:/game/03_resort/memo_in");
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2((float)Engine::get_Width(), (float)Engine::get_Height()) / 2.f;
    Microsoft::Xna::Framework::Vector2 from = vector + Microsoft::Xna::Framework::Vector2(0.f, 200.f);
    Microsoft::Xna::Framework::Vector2 to = vector;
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

System::SharedPtr<System::Collections::IEnumerator> CS02_Journal::PoemPage::EaseOut()
{
    Audio::Play(u"event:/game/03_resort/memo_out");
    this->easingOut = true;
    Microsoft::Xna::Framework::Vector2 from = this->Position;
    Microsoft::Xna::Framework::Vector2 to = Microsoft::Xna::Framework::Vector2((float)Engine::get_Width(), (float)Engine::get_Height()) / 2.f + Microsoft::Xna::Framework::Vector2(0.f, -200.f);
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

void CS02_Journal::PoemPage::BeforeRender()
{
    if (this->target == nullptr)
    {
        this->target = VirtualContent::CreateRenderTarget(u"journal-poem", this->paper->get_Width(), this->paper->get_Height(), false, true, 0);
    }
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->target));
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend);
    this->paper->Draw(Microsoft::Xna::Framework::Vector2::get_Zero());
    this->text->DrawJustifyPerLine(Microsoft::Xna::Framework::Vector2((float)this->paper->get_Width(), (float)this->paper->get_Height()) / 2.f, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.7f, 1.f, 0, std::numeric_limits<int32_t>::max());
    Draw::get_SpriteBatch()->End();
}

void CS02_Journal::PoemPage::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->target != nullptr)
    {
        this->target->Dispose();
    }
    this->target.reset();
    Monocle::Entity::Removed(scene);
}

void CS02_Journal::PoemPage::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->target != nullptr)
    {
        this->target->Dispose();
    }
    this->target.reset();
    Monocle::Entity::SceneEnd(scene);
}

void CS02_Journal::PoemPage::Update()
{
    this->timer += Engine::get_DeltaTime();
    Monocle::Entity::Update();
}

void CS02_Journal::PoemPage::Render()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level != nullptr && (level->get_FrozenOrPaused() || level->RetryPlayerCorpse != nullptr || level->SkippingCutscene))
    {
        return;
    }
    if (this->target != nullptr)
    {
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->target)), this->Position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->target->get_Bounds()), Microsoft::Xna::Framework::Color::get_White() * this->alpha, this->rotation, Microsoft::Xna::Framework::Vector2((float)this->target->get_Width(), (float)this->target->get_Height()) / 2.f, this->scale, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
        if (!this->easingOut)
        {
            GFX::Gui->idx_get(u"textboxbutton")->DrawCentered(this->Position + Microsoft::Xna::Framework::Vector2((float)(this->target->get_Width() / 2 + 40), (float)(this->target->get_Height() / 2 + ((System::Math::Modulus(this->timer,1.f) < 0.25f) ? 6 : 0))));
        }
    }
}

CS02_Journal::PoemPage::~PoemPage()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS02_Journal::PoemPage::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::CS02_Journal::PoemPage::paper", this->paper);
    result.Add("Celeste::CS02_Journal::PoemPage::target", this->target);
    result.Add("Celeste::CS02_Journal::PoemPage::text", this->text);
}
#endif


RTTI_INFO_IMPL_HASH(1179603155u, ::Celeste::CS02_Journal, ThisTypeBaseTypesInfo);

const System::String CS02_Journal::ReadOnceFlag = u"poem_read";

CS02_Journal::CS02_Journal(System::SharedPtr<Player> player) : CutsceneEntity(true, false)
{
    this->player = player;
}

void CS02_Journal::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS02_Journal::Routine()
{
    this->player->StateMachine->set_State(11);
    this->player->StateMachine->Locked = true;
    if (!this->Level->Session->GetFlag(u"poem_read"))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return Textbox.Say ("ch2_journal", new Func<IEnumerator>[0]);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.1f;
        
    }
    this->poem = System::MakeObject<CS02_Journal::PoemPage>();
    Celeste::CutsceneEntity::get_Scene()->Add(this->poem);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.poem.EaseIn ();
    
    while (!Input::MenuConfirm->get_Pressed())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::Play(u"event:/ui/main/button_lowkey");
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.poem.EaseOut ();
    
    this->poem.reset();
    Celeste::CutsceneEntity::EndCutscene(this->Level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS02_Journal::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    this->player->StateMachine->Locked = false;
    this->player->StateMachine->set_State(0);
    level->Session->SetFlag(u"poem_read", true);
    if (this->poem != nullptr)
    {
        this->poem->RemoveSelf();
    }
}

CS02_Journal::~CS02_Journal()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS02_Journal::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS02_Journal::player", this->player);
    result.Add("Celeste::CS02_Journal::poem", this->poem);
}
#endif

} // namespace Celeste
