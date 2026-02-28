#include "WallBooster.h"

#include <system/scope_guard.h>
#include <functional>

#include "Tags.h"
#include "StaticMover.h"
#include "SoundSource.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "GFX.h"
#include "Facings.h"
#include "EntityData.h"
#include "CoreModeListener.h"
#include "ClimbBlocker.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2894013885u, ::Celeste::WallBooster, ThisTypeBaseTypesInfo);

WallBooster::WallBooster(Microsoft::Xna::Framework::Vector2 position, float height, bool left, bool notCoreMode)
    : Entity(position), Facing(((Celeste::Facings)0)), IceMode(false), notCoreMode(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Depth(1999);
    this->notCoreMode = notCoreMode;
    if (left)
    {
        this->Facing = Celeste::Facings::Left;
        Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(2.f, height, 0.f, 0.f));
    }
    else
    {
        this->Facing = Celeste::Facings::Right;
        Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(2.f, height, 6.f, 0.f));
    }
    Monocle::Entity::Add(System::MakeObject<CoreModeListener>(static_cast<System::Action<Session::CoreModes>>(System::Delegate<void(Session::CoreModes)>(&WallBooster::OnChangeMode, this))));
    Monocle::Entity::Add(this->staticMover = System::MakeObject<StaticMover>());
    Monocle::Entity::Add(this->climbBlocker = System::MakeObject<ClimbBlocker>(false));
    Monocle::Entity::Add(this->idleSfx = System::MakeObject<SoundSource>());
    this->tiles = this->BuildSprite(left);
}

WallBooster::WallBooster(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : WallBooster(data->Position + offset, (float)data->Height, data->Bool(u"left", false), data->Bool(u"notCoreMode", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Sprite>>> WallBooster::BuildSprite(bool left)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Sprite>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Sprite>>>();
    int32_t num = 0;
    while ((float)num < Monocle::Entity::get_Height())
    {
        System::String id;
        if (num == 0)
        {
            id = u"WallBoosterTop";
        }
        else if ((float)(num + 16) > Monocle::Entity::get_Height())
        {
            id = u"WallBoosterBottom";
        }
        else
        {
            id = u"WallBoosterMid";
        }
        System::SharedPtr<Sprite> sprite = GFX::SpriteBank->Create(id);
        if (!left)
        {
            sprite->set_FlipX(true);
            sprite->Position = Microsoft::Xna::Framework::Vector2(4.f, (float)num);
        }
        else
        {
            sprite->Position = Microsoft::Xna::Framework::Vector2(0.f, (float)num);
        }
        list->Add(sprite);
        Monocle::Entity::Add(sprite);
        num += 8;
    }
    return list;
}

void WallBooster::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    Session::CoreModes mode = Celeste::Session::CoreModes::None;
    if (static_cast<Session::CoreModes>(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->CoreMode) == Celeste::Session::CoreModes::Cold || this->notCoreMode)
    {
        mode = Celeste::Session::CoreModes::Cold;
    }
    this->OnChangeMode(mode);
}

void WallBooster::_anonymous_method_0(System::SharedPtr<Monocle::Sprite> t)
{
    t->Play(this->IceMode ? System::String(u"ice") : System::String(u"hot"), false, false);
}

void WallBooster::OnChangeMode(Session::CoreModes mode)
{
    this->IceMode = (mode == Celeste::Session::CoreModes::Cold);
    this->climbBlocker->Blocking = this->IceMode;
    this->tiles->ForEach(static_cast<System::Action<System::SharedPtr<Sprite>>>(std::bind(&WallBooster::_anonymous_method_0, this, std::placeholders::_1)));
    if (this->IceMode)
    {
        this->idleSfx->Stop(true);
        return;
    }
    if (!this->idleSfx->get_Playing())
    {
        this->idleSfx->Play(u"event:/env/local/09_core/conveyor_idle", nullptr, 0.f);
    }
}

void WallBooster::Update()
{
    this->PositionIdleSfx();
    if ((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_Transitioning())
    {
        return;
    }
    Monocle::Entity::Update();
}

void WallBooster::PositionIdleSfx()
{
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        this->idleSfx->Position = Calc::ClosestPointOnLine(this->Position, this->Position + Microsoft::Xna::Framework::Vector2(0.f, Monocle::Entity::get_Height()), entity->get_Center()) - this->Position;
        this->idleSfx->UpdateSfxPosition();
    }
}

WallBooster::~WallBooster()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WallBooster::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::WallBooster::Facing", this->Facing);
    result.Add("Celeste::WallBooster::staticMover", this->staticMover);
    result.Add("Celeste::WallBooster::climbBlocker", this->climbBlocker);
    result.Add("Celeste::WallBooster::idleSfx", this->idleSfx);
    result.Add("Celeste::WallBooster::tiles", this->tiles);
}
#endif

} // namespace Celeste
