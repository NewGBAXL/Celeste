#include "TempleGate.h"

#include <system/string_comparison.h>
#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "TheoCrystal.h"
#include "Switch.h"
#include "PlayerDeadBody.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Shaker.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Alarm.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2829745761u, ::Celeste::TempleGate, ThisTypeBaseTypesInfo);

const int32_t TempleGate::OpenHeight = 0;
const float TempleGate::HoldingWaitTime = 0.2f;
const float TempleGate::HoldingOpenDistSq = 4096.f;
const float TempleGate::HoldingCloseDistSq = 6400.f;
const int32_t TempleGate::MinDrawHeight = 4;

TempleGate::TempleGate(Microsoft::Xna::Framework::Vector2 position, int32_t height, TempleGate::Types type, System::String spriteName, System::String levelID)
    : Solid(position, 8.f, (float)height, true), Type(((Celeste::TempleGate::Types)0)), ClaimedByASwitch(false)
    , theoGate(false), closedHeight(0), drawHeight(0), drawHeightMoveSpeed(0), open(false), holdingWaitTimer(0.2f)
    , lockState(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Type = type;
    this->closedHeight = height;
    this->LevelID = levelID;
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(System::String(u"templegate_") + spriteName));
    this->sprite->set_X(Celeste::Solid::get_Collider()->get_Width() / 2.f);
    this->sprite->Play(u"idle", false, false);
    Monocle::Entity::Add(this->shaker = System::MakeObject<Shaker>(false, static_cast<System::Action<Microsoft::Xna::Framework::Vector2>>(nullptr)));
    Celeste::Solid::set_Depth(-9000);
    this->theoGate = spriteName.Equals(u"theo", System::StringComparison::InvariantCultureIgnoreCase);
    this->holdingCheckFrom = this->Position + Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width() / 2.f, (float)(height / 2));
}

TempleGate::TempleGate(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, System::String levelID)
    : TempleGate(data->Position + offset, data->Height, data->Enum<TempleGate::Types>(u"type", Celeste::TempleGate::Types::NearestSwitch), data->Attr(u"sprite", u"default"), levelID)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void TempleGate::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    if (this->Type == Celeste::TempleGate::Types::CloseBehindPlayer)
    {
        System::SharedPtr<Player> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->get_Left() < Celeste::Solid::get_Right() && entity->get_Bottom() >= Celeste::Solid::get_Top() && entity->get_Top() <= Celeste::Solid::get_Bottom())
        {
            this->StartOpen();
            Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CloseBehindPlayer(), true));
        }
    }
    else if (this->Type == Celeste::TempleGate::Types::CloseBehindPlayerAlways)
    {
        this->StartOpen();
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CloseBehindPlayer(), true));
    }
    else if (this->Type == Celeste::TempleGate::Types::CloseBehindPlayerAndTheo)
    {
        this->StartOpen();
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CloseBehindPlayerAndTheo(), true));
    }
    else if (this->Type == Celeste::TempleGate::Types::HoldingTheo)
    {
        if (this->TheoIsNearby())
        {
            this->StartOpen();
        }
        Celeste::Solid::get_Hitbox()->set_Width(16.f);
    }
    else if (this->Type == Celeste::TempleGate::Types::TouchSwitches)
    {
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CheckTouchSwitches(), true));
    }
    this->drawHeight = System::Math::Max(4.f, Celeste::Solid::get_Height());
}

bool TempleGate::CloseBehindPlayerCheck()
{
    System::SharedPtr<Player> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    return entity != nullptr && entity->get_X() < Celeste::Solid::get_X();
}

void TempleGate::_anonymous_method_0(System::SharedPtr<TempleGate> self)
{
    this->shaker->ShakeFor(0.2f, false);
    Alarm::Set(System::MakeSharedPtr(this), 0.2f, static_cast<System::Action<>>(System::Delegate<void()>(&TempleGate::Open, this)), Monocle::Alarm::AlarmMode::Oneshot);
}

void TempleGate::SwitchOpen()
{
    this->sprite->Play(u"open", false, false);
    Alarm::Set(System::MakeSharedPtr(this), 0.2f, static_cast<System::Action<>>(std::bind(&TempleGate::_anonymous_method_0, this, System::MakeSharedPtr(this))), Monocle::Alarm::AlarmMode::Oneshot);
}

void TempleGate::Open()
{
    Audio::Play(this->theoGate ? System::String(u"event:/game/05_mirror_temple/gate_theo_open") : System::String(u"event:/game/05_mirror_temple/gate_main_open"), this->Position);
    this->holdingWaitTimer = 0.2f;
    this->drawHeightMoveSpeed = 200.f;
    this->drawHeight = Celeste::Solid::get_Height();
    this->shaker->ShakeFor(0.2f, false);
    this->SetHeight(0);
    this->sprite->Play(u"open", false, false);
    this->open = true;
}

void TempleGate::StartOpen()
{
    this->SetHeight(0);
    this->drawHeight = 4.f;
    this->open = true;
}

void TempleGate::Close()
{
    Audio::Play(this->theoGate ? System::String(u"event:/game/05_mirror_temple/gate_theo_close") : System::String(u"event:/game/05_mirror_temple/gate_main_close"), this->Position);
    this->holdingWaitTimer = 0.2f;
    this->drawHeightMoveSpeed = 300.f;
    this->drawHeight = System::Math::Max(4.f, Celeste::Solid::get_Height());
    this->shaker->ShakeFor(0.2f, false);
    this->SetHeight(this->closedHeight);
    this->sprite->Play(u"hit", false, false);
    this->open = false;
}

System::SharedPtr<System::Collections::IEnumerator> TempleGate::CloseBehindPlayer()
{
    for (; ; )
    {
        System::SharedPtr<Player> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (!this->lockState && entity != nullptr && entity->get_Left() > Celeste::Solid::get_Right() + 4.f)
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Close();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> TempleGate::CloseBehindPlayerAndTheo()
{
    for (; ; )
    {
        System::SharedPtr<Player> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->get_Left() > Celeste::Solid::get_Right() + 4.f)
        {
            System::SharedPtr<TheoCrystal> entity2 = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<TheoCrystal> >();
            if (!this->lockState && entity2 != nullptr && entity2->get_Left() > Celeste::Solid::get_Right() + 4.f)
            {
                break;
            }
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Close();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> TempleGate::CheckTouchSwitches()
{
    while (!Switch::Check(Celeste::Solid::get_Scene()))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->sprite->Play(u"open", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->shaker->ShakeFor(0.2f, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    while (this->lockState)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Open();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

bool TempleGate::TheoIsNearby()
{
    System::SharedPtr<TheoCrystal> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<TheoCrystal> >();
    return entity == nullptr || entity->get_X() > Celeste::Solid::get_X() + 10.f || Microsoft::Xna::Framework::Vector2::DistanceSquared(this->holdingCheckFrom, entity->get_Center()) < (this->open ? 6400.f : 4096.f);
}

void TempleGate::SetHeight(int32_t height)
{
    if ((float)height < Celeste::Solid::get_Collider()->get_Height())
    {
        Celeste::Solid::get_Collider()->set_Height((float)height);
        return;
    }
    float y = Celeste::Solid::get_Y();
    int32_t num = (int32_t)Celeste::Solid::get_Collider()->get_Height();
    if (Celeste::Solid::get_Collider()->get_Height() < 64.f)
    {
        System::setter_sub_wrap(this, &Solid::get_Y, &Solid::set_Y, 64.f - Celeste::Solid::get_Collider()->get_Height());
        Celeste::Solid::get_Collider()->set_Height(64.f);
    }
    this->MoveVExact(height - num);
    Celeste::Solid::set_Y(y);
    Celeste::Solid::get_Collider()->set_Height((float)height);
}

void TempleGate::Update()
{
    Celeste::Solid::Update();
    if (this->Type == Celeste::TempleGate::Types::HoldingTheo)
    {
        if (this->holdingWaitTimer > 0.f)
        {
            this->holdingWaitTimer -= Engine::get_DeltaTime();
        }
        else if (!this->lockState)
        {
            if (this->open && !this->TheoIsNearby())
            {
                this->Close();
                System::SharedPtr<Player> player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >(this->Position + Microsoft::Xna::Framework::Vector2(8.f, 0.f));
                if (player != nullptr)
                {
                    player->Die(Microsoft::Xna::Framework::Vector2::get_Zero(), false, true);
                }
            }
            else if (!this->open && this->TheoIsNearby())
            {
                this->Open();
            }
        }
    }
    float num = System::Math::Max(4.f, Celeste::Solid::get_Height());
    if (this->drawHeight != num)
    {
        this->lockState = true;
        this->drawHeight = Calc::Approach(this->drawHeight, num, this->drawHeightMoveSpeed * Engine::get_DeltaTime());
        return;
    }
    this->lockState = false;
}

void TempleGate::Render()
{
    Microsoft::Xna::Framework::Vector2 value((float)System::Math::Sign(this->shaker->Value.X), 0.f);
    Draw::Rect(Celeste::Solid::get_X() - 2.f, Celeste::Solid::get_Y() - 8.f, 14.f, 10.f, Microsoft::Xna::Framework::Color::get_Black());
    this->sprite->DrawSubrect(Microsoft::Xna::Framework::Vector2::get_Zero() + value, Microsoft::Xna::Framework::Rectangle(0, (int32_t)(this->sprite->get_Height() - this->drawHeight), (int32_t)this->sprite->get_Width(), (int32_t)this->drawHeight));
}

TempleGate::~TempleGate()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleGate::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::TempleGate::Type", this->Type);
    result.Add("Celeste::TempleGate::sprite", this->sprite);
    result.Add("Celeste::TempleGate::shaker", this->shaker);
    result.Add("Celeste::TempleGate::holdingCheckFrom", this->holdingCheckFrom);
}
#endif

} // namespace Celeste
