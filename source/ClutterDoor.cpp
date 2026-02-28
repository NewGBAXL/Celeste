#include "ClutterDoor.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/multicast_delegate.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "Tags.h"
#include "Session.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Camera.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "DashCollisionResults.h"
#include "Audio.h"

namespace Celeste
{
using DashCollision = System::MulticastDelegate<Celeste::DashCollisionResults(System::SharedPtr<Celeste::Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(16643070u, ::Celeste::ClutterDoor, ThisTypeBaseTypesInfo);

void ClutterDoor::_anonymous_method_0(System::SharedPtr<ClutterDoor> self, float f)
{
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f - f * 0.2f);
}

ClutterDoor::ClutterDoor(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, System::SharedPtr<Session> session)
    : Solid(data->Position + offset, (float)data->Width, (float)data->Height, false)
    , Color(((Celeste::ClutterBlock::Colors)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Color = data->Enum<ClutterBlock::Colors>(u"type", Celeste::ClutterBlock::Colors::Green);
    this->SurfaceSoundIndex = 20;
    Celeste::Solid::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"ghost_door"));
    this->sprite->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width(), Celeste::Solid::get_Height()) / 2.f;
    this->sprite->Play(u"idle", false, false);
    this->OnDashCollide = System::Delegate<DashCollisionResults(System::SharedPtr<Player>, Microsoft::Xna::Framework::Vector2)>(&ClutterDoor::OnDashed, this);
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.6f, 3.f, static_cast<System::Action<float>>(std::bind(&ClutterDoor::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    if (!this->IsLocked(session))
    {
        this->InstantUnlock();
    }
}

void ClutterDoor::Update()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene());
    if (level->get_Transitioning() && Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        this->Visible = false;
        this->Collidable = false;
    }
    else if (!this->Collidable && this->IsLocked(level->Session) && !Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        this->Visible = true;
        this->Collidable = true;
        this->wiggler->Start();
        Audio::Play(u"event:/game/03_resort/forcefield_bump", this->Position);
    }
    Celeste::Solid::Update();
}

bool ClutterDoor::IsLocked(System::SharedPtr<Session> session)
{
    return !session->GetFlag(u"oshiro_clutter_door_open") || this->IsComplete(session);
}

bool ClutterDoor::IsComplete(System::SharedPtr<Session> session)
{
    return session->GetFlag(System::String(u"oshiro_clutter_cleared_") + (int32_t)this->Color);
}

System::SharedPtr<System::Collections::IEnumerator> ClutterDoor::UnlockRoutine()
{
    System::SharedPtr<Camera> camera = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Camera;
    Microsoft::Xna::Framework::Vector2 from = camera->get_Position();
    Microsoft::Xna::Framework::Vector2 to = this->CameraTarget();
    if ((from - to).Length() > 8.f)
    {
        for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
        {
            camera->set_Position(from + (to - from) * Ease::CubeInOut(p));
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
    }
    Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    Audio::Play(u"event:/game/03_resort/forcefield_vanish", this->Position);
    this->sprite->Play(u"open", false, false);
    this->Collidable = false;
    for (float p = 0.f; p < 0.4f; p += Engine::get_DeltaTime())
    {
        camera->set_Position(this->CameraTarget());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void ClutterDoor::InstantUnlock()
{
    this->Visible = (this->Collidable = false);
}

Microsoft::Xna::Framework::Vector2 ClutterDoor::CameraTarget()
{
    System::SharedPtr<Level> level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    Microsoft::Xna::Framework::Vector2 vector = this->Position - Microsoft::Xna::Framework::Vector2(320.f, 180.f) / 2.f;
    vector.X = Microsoft::Xna::Framework::MathHelper::Clamp(vector.X, (float)level->get_Bounds().get_Left(), (float)(level->get_Bounds().get_Right() - 320));
    vector.Y = Microsoft::Xna::Framework::MathHelper::Clamp(vector.Y, (float)level->get_Bounds().get_Top(), (float)(level->get_Bounds().get_Bottom() - 180));
    return vector;
}

DashCollisionResults ClutterDoor::OnDashed(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction)
{
    this->wiggler->Start();
    Audio::Play(u"event:/game/03_resort/forcefield_bump", this->Position);
    return Celeste::DashCollisionResults::Bounce;
}

ClutterDoor::~ClutterDoor()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ClutterDoor::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::ClutterDoor::Color", this->Color);
    result.Add("Celeste::ClutterDoor::sprite", this->sprite);
    result.Add("Celeste::ClutterDoor::wiggler", this->wiggler);
}
#endif

} // namespace Celeste
