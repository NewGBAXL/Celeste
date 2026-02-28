#include "TalkComponent.h"

#include <system/scope_guard.h>

#include "Textbox.h"
#include "Tags.h"
#include "SaveData.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "FakeWall.h"
#include "Facings.h"
#include "Audio.h"
#include "Assists.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2342081390u, ::Celeste::TalkComponent::HoverDisplay, ThisTypeBaseTypesInfo);

TalkComponent::HoverDisplay::HoverDisplay() : SfxIn(u"event:/ui/game/hotspot_main_in")
    , SfxOut(u"event:/ui/game/hotspot_main_out")
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TalkComponent::HoverDisplay::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::TalkComponent::HoverDisplay::Texture", this->Texture);
    result.Add("Celeste::TalkComponent::HoverDisplay::InputPosition", this->InputPosition);
}
#endif

RTTI_INFO_IMPL_HASH(4172304957u, ::Celeste::TalkComponent::TalkComponentUI, ThisTypeBaseTypesInfo);

bool TalkComponent::TalkComponentUI::get_Highlighted()
{
    return this->highlighted;
}

void TalkComponent::TalkComponentUI::set_Highlighted(bool value)
{
    if (this->highlighted != value & this->get_Display())
    {
        this->highlighted = value;
        if (this->highlighted)
        {
            Audio::Play(this->Handler->HoverUI->SfxIn);
        }
        else
        {
            Audio::Play(this->Handler->HoverUI->SfxOut);
        }
        this->wiggler->Start();
    }
}

bool TalkComponent::TalkComponentUI::get_Display()
{
    if (!this->Handler->Enabled)
    {
        return false;
    }
    if (Monocle::Entity::get_Scene() == nullptr)
    {
        return false;
    }
    if (Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Textbox> >() != nullptr)
    {
        return false;
    }
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity == nullptr || entity->StateMachine->get_State() == 11)
    {
        return false;
    }
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    return !level->get_FrozenOrPaused() && level->RetryPlayerCorpse == nullptr;
}

TalkComponent::TalkComponentUI::TalkComponentUI(System::SharedPtr<TalkComponent> handler) : highlighted(false)
    , slide(0), timer(0), alpha(1.f), lineColor(Microsoft::Xna::Framework::Color(1.f, 1.f, 1.f))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Handler = handler;
    Monocle::Entity::AddTag(BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::Persistent));
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.25f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
}

void TalkComponent::TalkComponentUI::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (this->Handler->get_Entity() == nullptr || Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<FakeWall> >(this->Handler->get_Entity()->Position))
    {
        this->alpha = 0.f;
    }
}

void TalkComponent::TalkComponentUI::Update()
{
    this->timer += Engine::get_DeltaTime();
    this->slide = Calc::Approach(this->slide, (float)(this->get_Display() ? 1 : 0), Engine::get_DeltaTime() * 4.f);
    if (this->alpha < 1.f && this->Handler->get_Entity() != nullptr && !Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<FakeWall> >(this->Handler->get_Entity()->Position))
    {
        this->alpha = Calc::Approach(this->alpha, 1.f, 2.f * Engine::get_DeltaTime());
    }
    Monocle::Entity::Update();
}

void TalkComponent::TalkComponentUI::Render()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level->get_FrozenOrPaused())
    {
        return;
    }
    if (this->slide > 0.f && this->Handler->get_Entity() != nullptr)
    {
        Microsoft::Xna::Framework::Vector2 value = Calc::Floor(level->Camera->Position);
        Microsoft::Xna::Framework::Vector2 vector = this->Handler->get_Entity()->Position + this->Handler->DrawAt - value;
        if (SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode)
        {
            vector.X = 320.f - vector.X;
        }
        vector.X *= 6.f;
        vector.Y *= 6.f;
        vector.Y += (float)System::Math::Sin((double)(this->timer * 4.f)) * 12.f + 64.f * (1.f - Ease::CubeOut(this->slide));
        float num;
        if (this->get_Highlighted())
        {
            num = 1.f - this->wiggler->get_Value() * 0.5f;
        }
        else
        {
            num = 1.f + this->wiggler->get_Value() * 0.5f;
        }
        float scale = Ease::CubeInOut(this->slide) * this->alpha;
        Microsoft::Xna::Framework::Color value2 = this->lineColor * scale;
        if (this->get_Highlighted())
        {
            this->Handler->HoverUI->Texture->DrawJustified(vector, Microsoft::Xna::Framework::Vector2(0.5f, 1.f), value2 * this->alpha, num);
        }
        else
        {
            GFX::Gui->idx_get(u"hover/idle")->DrawJustified(vector, Microsoft::Xna::Framework::Vector2(0.5f, 1.f), value2 * this->alpha, num);
        }
        if (this->get_Highlighted())
        {
            Microsoft::Xna::Framework::Vector2 position = vector + this->Handler->HoverUI->InputPosition * num;
            if (Input::GuiInputController(Celeste::Input::PrefixMode::Latest))
            {
                Input::GuiButton(Input::Talk, Celeste::Input::PrefixMode::Latest, u"controls/keyboard/oemquestion")->DrawJustified(position, Microsoft::Xna::Framework::Vector2(0.5f), Microsoft::Xna::Framework::Color::get_White() * scale, num);
                return;
            }
            ActiveFont::DrawOutline(System::ObjectExt::ToString(Input::FirstKey(Input::Talk)).ToUpper(), position, Microsoft::Xna::Framework::Vector2(0.5f), Microsoft::Xna::Framework::Vector2(num), Microsoft::Xna::Framework::Color::get_White() * scale, 2.f, Microsoft::Xna::Framework::Color::get_Black());
        }
    }
}

TalkComponent::TalkComponentUI::~TalkComponentUI()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TalkComponent::TalkComponentUI::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TalkComponent::TalkComponentUI::Handler", this->Handler);
    result.Add("Celeste::TalkComponent::TalkComponentUI::wiggler", this->wiggler);
    result.Add("Celeste::TalkComponent::TalkComponentUI::lineColor", this->lineColor);
}
#endif


RTTI_INFO_IMPL_HASH(147097832u, ::Celeste::TalkComponent, ThisTypeBaseTypesInfo);

System::SharedPtr<TalkComponent> TalkComponent::PlayerOver;

TalkComponent::TalkComponent(Microsoft::Xna::Framework::Rectangle bounds, Microsoft::Xna::Framework::Vector2 drawAt, System::Action<System::SharedPtr<Player>> onTalk, System::SharedPtr<TalkComponent::HoverDisplay> hoverDisplay /* = nullptr*/)
    : Component(true, true), Enabled(true), PlayerMustBeFacing(true), cooldown(0), hoverTimer(0), disableDelay(0)
{
    this->Bounds = bounds;
    this->DrawAt = drawAt;
    this->OnTalk = onTalk;
    if (hoverDisplay == nullptr)
    {
        this->HoverUI = [&]{ auto tmp_0 = System::MakeObject<TalkComponent::HoverDisplay>(); tmp_0->Texture = GFX::Gui->idx_get(u"hover/highlight"); tmp_0->InputPosition = Microsoft::Xna::Framework::Vector2(0.f, -75.f); return tmp_0; }();
        return;
    }
    this->HoverUI = hoverDisplay;
}

void TalkComponent::Update()
{
    if (this->UI == nullptr)
    {
        Monocle::Component::get_Entity()->get_Scene()->Add(this->UI = System::MakeObject<TalkComponent::TalkComponentUI>(System::MakeSharedPtr(this)));
    }
    System::SharedPtr<Player> entity = Monocle::Component::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    bool flag = this->disableDelay < 0.05f && entity != nullptr && entity->CollideRect(Microsoft::Xna::Framework::Rectangle((int32_t)(Monocle::Component::get_Entity()->get_X() + (float)this->Bounds.X), (int32_t)(Monocle::Component::get_Entity()->get_Y() + (float)this->Bounds.Y), this->Bounds.Width, this->Bounds.Height)) && entity->OnGround(1) && entity->get_Bottom() < Monocle::Component::get_Entity()->get_Y() + (float)this->Bounds.get_Bottom() + 4.f && entity->StateMachine->get_State() == 0 && (!this->PlayerMustBeFacing || System::Math::Abs(entity->get_X() - Monocle::Component::get_Entity()->get_X()) <= 16.f || entity->Facing == (Facings)System::Math::Sign(Monocle::Component::get_Entity()->get_X() - entity->get_X())) && (TalkComponent::PlayerOver == nullptr || TalkComponent::PlayerOver == this);
    if (flag)
    {
        this->hoverTimer += Engine::get_DeltaTime();
    }
    else if (this->UI->get_Display())
    {
        this->hoverTimer = 0.f;
    }
    if (TalkComponent::PlayerOver == this && !flag)
    {
        TalkComponent::PlayerOver.reset();
    }
    else if (flag)
    {
        TalkComponent::PlayerOver = System::MakeSharedPtr(this);
    }
    if (flag && this->cooldown <= 0.f && entity != nullptr && entity->StateMachine == 0 && Input::Talk->get_Pressed() && this->Enabled && !Monocle::Component::get_Scene()->Paused)
    {
        this->cooldown = 0.1f;
        if (this->OnTalk != nullptr)
        {
            this->OnTalk(entity);
        }
    }
    if (flag && entity->StateMachine == 0)
    {
        this->cooldown -= Engine::get_DeltaTime();
    }
    if (!this->Enabled)
    {
        this->disableDelay += Engine::get_DeltaTime();
    }
    else
    {
        this->disableDelay = 0.f;
    }
    this->UI->set_Highlighted((flag && this->hoverTimer > 0.1f));
    Monocle::Component::Update();
}

void TalkComponent::Removed(System::SharedPtr<Monocle::Entity> entity)
{
    this->Dispose();
    Monocle::Component::Removed(entity);
}

void TalkComponent::EntityRemoved(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Component::EntityRemoved(scene);
}

void TalkComponent::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Component::SceneEnd(scene);
}

void TalkComponent::Dispose()
{
    if (TalkComponent::PlayerOver == this)
    {
        TalkComponent::PlayerOver.reset();
    }
    Monocle::Component::get_Scene()->Remove(this->UI);
    this->UI.reset();
}

void TalkComponent::DebugRender(System::SharedPtr<Monocle::Camera> camera)
{
    Monocle::Component::DebugRender(camera);
    Draw::HollowRect(Monocle::Component::get_Entity()->get_X() + (float)this->Bounds.X, Monocle::Component::get_Entity()->get_Y() + (float)this->Bounds.Y, (float)this->Bounds.Width, (float)this->Bounds.Height, Microsoft::Xna::Framework::Color::get_Green());
}

TalkComponent::~TalkComponent()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TalkComponent::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::TalkComponent::Bounds", this->Bounds);
    result.Add("Celeste::TalkComponent::DrawAt", this->DrawAt);
    result.Add("Celeste::TalkComponent::OnTalk", this->OnTalk);
    result.Add("Celeste::TalkComponent::UI", this->UI);
    result.Add("Celeste::TalkComponent::HoverUI", this->HoverUI);
}
#endif

} // namespace Celeste
