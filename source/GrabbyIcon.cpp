#include "GrabbyIcon.h"

#include <system/scope_guard.h>
#include <system/object.h>
#include <system/action.h>
#include <cstdint>

#include "Tags.h"
#include "Settings.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "GrabModes.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3542369829u, ::Celeste::GrabbyIcon, ThisTypeBaseTypesInfo);

GrabbyIcon::GrabbyIcon() : enabled(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-1000001);
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::Global) | BitTag::to_Int32(Tags::PauseUpdate) | BitTag::to_Int32(Tags::TransitionUpdate)));
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.1f, 0.3f, static_cast<System::Action<float>>(nullptr), false, false));
}

void GrabbyIcon::Update()
{
    Monocle::Entity::Update();
    bool flag = false;
    if (!Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->InCutscene)
    {
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && !entity->get_Dead() && Settings::Instance->GrabMode == Celeste::GrabModes::Toggle && Input::get_GrabCheck())
        {
            flag = true;
        }
    }
    if (flag != this->enabled)
    {
        this->enabled = flag;
        this->wiggler->Start();
    }
}

void GrabbyIcon::Render()
{
    if (this->enabled)
    {
        Microsoft::Xna::Framework::Vector2 scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + this->wiggler->get_Value() * 0.2f);
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr)
        {
            GFX::Game->idx_get(u"util/glove")->DrawJustified(Microsoft::Xna::Framework::Vector2(entity->get_X(), entity->get_Y() - 16.f), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Color::get_White(), scale);
        }
    }
}

GrabbyIcon::~GrabbyIcon()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GrabbyIcon::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::GrabbyIcon::wiggler", this->wiggler);
}
#endif

} // namespace Celeste
