#include "NPC.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "VertexLight.h"
#include "Tags.h"
#include "SurfaceIndex.h"
#include "SoundSource.h"
#include "Session.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "MirrorReflection.h"
#include "Level.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(587025592u, ::Celeste::NPC, ThisTypeBaseTypesInfo);

const System::String NPC::MetTheo = u"MetTheo";
const System::String NPC::TheoKnowsName = u"TheoKnowsName";
const float NPC::TheoMaxSpeed = 48.f;

System::SharedPtr<Celeste::Session> NPC::get_Session()
{
    return this->Level->Session;
}

NPC::NPC(Microsoft::Xna::Framework::Vector2 position) : Maxspeed(80.f), MoveAnim(u""), IdleAnim(u""), MoveY(true)
    , UpdateLight(true), temp(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    Monocle::Entity::set_Depth(1000);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(8.f, 8.f, -4.f, -8.f));
    Monocle::Entity::Add(System::MakeObject<MirrorReflection>());
}

void NPC::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->Level = (System::AsCast<Celeste::Level>(scene));
}

void NPC::Update()
{
    Monocle::Entity::Update();
    if (this->UpdateLight && this->Light != nullptr)
    {
        Microsoft::Xna::Framework::Rectangle bounds = this->Level->get_Bounds();
        bool flag = Monocle::Entity::get_X() > (float)(bounds.get_Left() - 16) && Monocle::Entity::get_Y() > (float)(bounds.get_Top() - 16) && Monocle::Entity::get_X() < (float)(bounds.get_Right() + 16) && Monocle::Entity::get_Y() < (float)(bounds.get_Bottom() + 16);
        this->Light->Alpha = Calc::Approach(this->Light->Alpha, (float)((flag && !this->Level->get_Transitioning()) ? 1 : 0), Engine::get_DeltaTime() * 2.f);
    }
    if (this->Sprite != nullptr && this->Sprite->get_CurrentAnimationID() == u"usePhone")
    {
        if (this->PhoneTapSfx == nullptr)
        {
            Monocle::Entity::Add(this->PhoneTapSfx = System::MakeObject<SoundSource>());
        }
        if (!this->PhoneTapSfx->get_Playing())
        {
            this->PhoneTapSfx->Play(u"event:/char/theo/phone_taps_loop", nullptr, 0.f);
            return;
        }
    }
    else if (this->PhoneTapSfx != nullptr && this->PhoneTapSfx->get_Playing())
    {
        this->PhoneTapSfx->Stop(true);
    }
}

void NPC::_anonymous_method_0(System::SharedPtr<NPC> self, System::String anim)
{
    int32_t currentAnimationFrame = this->Sprite->get_CurrentAnimationFrame();
    if ((anim == u"walk" && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (anim == u"run" && (currentAnimationFrame == 0 || currentAnimationFrame == 4)))
    {
        System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Platform> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY(), this->temp));
        if (platformByPriority != nullptr)
        {
            Audio::Play(u"event:/char/madeline/footstep", Monocle::Entity::get_Center(), u"surface_index", (float)platformByPriority->GetStepSoundIndex(System::MakeSharedPtr(this)));
            return;
        }
    }
    else if (anim == u"crawl" && currentAnimationFrame == 0)
    {
        if (!this->Level->get_Transitioning())
        {
            Audio::Play(u"event:/char/theo/resort_crawl", this->Position);
            return;
        }
    }
    else if (anim == u"pullVent" && currentAnimationFrame == 0)
    {
        Audio::Play(u"event:/char/theo/resort_vent_tug", this->Position);
    }
}

void NPC::SetupTheoSpriteSounds()
{
    this->Sprite->OnFrameChange = std::bind(&NPC::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
}

void NPC::_anonymous_method_1(System::SharedPtr<NPC> self, System::String anim)
{
    int32_t currentAnimationFrame = this->Sprite->get_CurrentAnimationFrame();
    if (anim == u"walk" && (currentAnimationFrame == 0 || currentAnimationFrame == 4))
    {
        System::SharedPtr<Platform> platformByPriority = SurfaceIndex::GetPlatformByPriority(Monocle::Entity::CollideAll<System::SharedPtr<Platform> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY(), this->temp));
        if (platformByPriority != nullptr)
        {
            Audio::Play(u"event:/char/madeline/footstep", Monocle::Entity::get_Center(), u"surface_index", (float)platformByPriority->GetStepSoundIndex(System::MakeSharedPtr(this)));
            return;
        }
    }
    else if (anim == u"walk" && currentAnimationFrame == 2)
    {
        Audio::Play(u"event:/char/granny/cane_tap", this->Position);
    }
}

void NPC::SetupGrannySpriteSounds()
{
    this->Sprite->OnFrameChange = std::bind(&NPC::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1);
}

System::SharedPtr<System::Collections::IEnumerator> NPC::PlayerApproachRightSide(System::SharedPtr<Player> player, bool turnToFace /* = true*/, System::Nullable<float> spacing /* = nullptr*/)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PlayerApproach (player, turnToFace, spacing, new int? (1));
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC::PlayerApproachLeftSide(System::SharedPtr<Player> player, bool turnToFace /* = true*/, System::Nullable<float> spacing /* = nullptr*/)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PlayerApproach (player, turnToFace, spacing, new int? (-1));
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC::PlayerApproach(System::SharedPtr<Player> player, bool turnToFace /* = true*/, System::Nullable<float> spacing /* = nullptr*/, System::Nullable<int32_t> side /* = nullptr*/)
{
    if (side == nullptr)
    {
        side = System::Nullable<int32_t>(System::Math::Sign(player->get_X() - Monocle::Entity::get_X()));
    }
    System::Nullable<int32_t> num = side;
    int32_t num2 = 0;
    if (num.GetValueOrDefault() == num2 & num != nullptr)
    {
        side = System::Nullable<int32_t>(1);
    }
    player->StateMachine->set_State(11);
    player->StateMachine->Locked = true;
    if (spacing != nullptr)
    {
        float x = Monocle::Entity::get_X();
        num = side;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return player.DummyWalkToExact ((int)(x + ((num != null) ? new float? ((float)num.GetValueOrDefault ()) : null) * spacing).Value, false, 1f, false);
        
    }
    else if (System::Math::Abs(Monocle::Entity::get_X() - player->get_X()) < 12.f || System::Math::Sign(player->get_X() - Monocle::Entity::get_X()) != side.get_Value())
    {
        float x = Monocle::Entity::get_X();
        num = side;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return player.DummyWalkToExact ((int)(x + ((num != null) ? new float? ((float)(num.GetValueOrDefault () * 12)) : null)).Value, false, 1f, false);
        
    }
    player->Facing = (Facings)(-(Facings)side.get_Value());
    if (turnToFace && this->Sprite != nullptr)
    {
        this->Sprite->Scale.X = (float)side.get_Value();
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC::PlayerApproach48px()
{
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.PlayerApproach (entity, true, new float? ((float)48), null);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC::PlayerLeave(System::SharedPtr<Player> player, System::Nullable<float> to /* = nullptr*/)
{
    if (to != nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return player.DummyWalkToExact ((int)to.Value, false, 1f, false);
        
    }
    player->StateMachine->Locked = false;
    player->StateMachine->set_State(0);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC::MoveTo(Microsoft::Xna::Framework::Vector2 target, bool fadeIn /* = false*/, System::Nullable<int32_t> turnAtEndTo /* = nullptr*/, bool removeAtEnd /* = false*/)
{
    if (removeAtEnd)
    {
        System::setter_or_wrap(static_cast<Entity*>(this), &Entity::get_Tag, &Entity::set_Tag, Tags::TransitionUpdate);
    }
    if (System::Math::Sign(target.X - Monocle::Entity::get_X()) != 0 && this->Sprite != nullptr)
    {
        this->Sprite->Scale.X = (float)System::Math::Sign(target.X - Monocle::Entity::get_X());
    }
    Calc::SafeNormalize((target - this->Position));
    float alpha = fadeIn ? 0.f : 1.f;
    if (this->Sprite != nullptr && this->Sprite->Has(this->MoveAnim))
    {
        this->Sprite->Play(this->MoveAnim, false, false);
    }
    float speed = 0.f;
    while ((this->MoveY && this->Position != target) || (!this->MoveY && Monocle::Entity::get_X() != target.X))
    {
        speed = Calc::Approach(speed, this->Maxspeed, 160.f * Engine::get_DeltaTime());
        if (this->MoveY)
        {
            this->Position = Calc::Approach(this->Position, target, speed * Engine::get_DeltaTime());
        }
        else
        {
            Monocle::Entity::set_X(Calc::Approach(Monocle::Entity::get_X(), target.X, speed * Engine::get_DeltaTime()));
        }
        if (this->Sprite != nullptr)
        {
            this->Sprite->Color = Microsoft::Xna::Framework::Color::get_White() * alpha;
        }
        alpha = Calc::Approach(alpha, 1.f, Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (this->Sprite != nullptr && this->Sprite->Has(this->IdleAnim))
    {
        this->Sprite->Play(this->IdleAnim, false, false);
    }
    while (alpha < 1.f)
    {
        if (this->Sprite != nullptr)
        {
            this->Sprite->Color = Microsoft::Xna::Framework::Color::get_White() * alpha;
        }
        alpha = Calc::Approach(alpha, 1.f, Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (turnAtEndTo != nullptr && this->Sprite != nullptr)
    {
        this->Sprite->Scale.X = (float)turnAtEndTo.get_Value();
    }
    if (removeAtEnd)
    {
        Monocle::Entity::get_Scene()->Remove(System::MakeSharedPtr(this));
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC::MoveToAndRemove(Microsoft::Xna::Framework::Vector2 target)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->MoveTo(target, false, nullptr, true), true));
}

NPC::~NPC()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::NPC::Sprite", this->Sprite);
    result.Add("Celeste::NPC::Talker", this->Talker);
    result.Add("Celeste::NPC::Light", this->Light);
    result.Add("Celeste::NPC::Level", this->Level);
    result.Add("Celeste::NPC::PhoneTapSfx", this->PhoneTapSfx);
    result.Add("Celeste::NPC::temp", this->temp);
}
#endif

} // namespace Celeste
