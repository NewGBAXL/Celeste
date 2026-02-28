#include "SolidOnInvinciblePlayer.h"

#include <system/scope_guard.h>

#include "TheoCrystal.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/Draw.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3668839521u, ::Celeste::SolidOnInvinciblePlayer::Outline, ThisTypeBaseTypesInfo);

SolidOnInvinciblePlayer::Outline::Outline(System::SharedPtr<SolidOnInvinciblePlayer> parent)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Parent = parent;
    Monocle::Entity::set_Depth(-10);
}

void SolidOnInvinciblePlayer::Outline::Render()
{
    if (this->Parent != nullptr && this->Parent->get_Entity() != nullptr)
    {
        System::SharedPtr<Entity> entity = this->Parent->get_Entity();
        int32_t num = (int32_t)entity->get_Left();
        int32_t num2 = (int32_t)entity->get_Right();
        int32_t num3 = (int32_t)entity->get_Top();
        int32_t num4 = (int32_t)entity->get_Bottom();
        Draw::Rect((float)(num + 4), (float)(num3 + 4), entity->get_Width() - 8.f, entity->get_Height() - 8.f, Microsoft::Xna::Framework::Color::get_White() * 0.25f);
        for (float num5 = (float)num; num5 < (float)(num2 - 3); num5 += 3.f)
        {
            Draw::Line(num5, (float)num3, num5 + 2.f, (float)num3, Microsoft::Xna::Framework::Color::get_White());
            Draw::Line(num5, (float)(num4 - 1), num5 + 2.f, (float)(num4 - 1), Microsoft::Xna::Framework::Color::get_White());
        }
        for (float num6 = (float)num3; num6 < (float)(num4 - 3); num6 += 3.f)
        {
            Draw::Line((float)(num + 1), num6, (float)(num + 1), num6 + 2.f, Microsoft::Xna::Framework::Color::get_White());
            Draw::Line((float)num2, num6, (float)num2, num6 + 2.f, Microsoft::Xna::Framework::Color::get_White());
        }
        Draw::Rect((float)(num + 1), (float)num3, 1.f, 2.f, Microsoft::Xna::Framework::Color::get_White());
        Draw::Rect((float)(num2 - 2), (float)num3, 2.f, 2.f, Microsoft::Xna::Framework::Color::get_White());
        Draw::Rect((float)num, (float)(num4 - 2), 2.f, 2.f, Microsoft::Xna::Framework::Color::get_White());
        Draw::Rect((float)(num2 - 2), (float)(num4 - 2), 2.f, 2.f, Microsoft::Xna::Framework::Color::get_White());
    }
}

SolidOnInvinciblePlayer::Outline::~Outline()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SolidOnInvinciblePlayer::Outline::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SolidOnInvinciblePlayer::Outline::Parent", this->Parent);
}
#endif


RTTI_INFO_IMPL_HASH(595345249u, ::Celeste::SolidOnInvinciblePlayer, ThisTypeBaseTypesInfo);

SolidOnInvinciblePlayer::SolidOnInvinciblePlayer() : Component(true, false), wasCollidable(false), wasVisible(false)
{
}

void SolidOnInvinciblePlayer::Added(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Added(entity);
    Audio::Play(u"event:/game/general/assist_nonsolid_in", entity->get_Center());
    this->wasCollidable = entity->Collidable;
    this->wasVisible = entity->Visible;
    entity->Collidable = false;
    entity->Visible = false;
    if (entity->get_Scene() != nullptr)
    {
        entity->get_Scene()->Add(this->outline = System::MakeObject<SolidOnInvinciblePlayer::Outline>(System::MakeSharedPtr(this)));
    }
}

void SolidOnInvinciblePlayer::Update()
{
    Monocle::Component::Update();
    Monocle::Component::get_Entity()->Collidable = true;
    if (!Monocle::Component::get_Entity()->CollideCheck<System::SharedPtr<Player> >() && !Monocle::Component::get_Entity()->CollideCheck<System::SharedPtr<TheoCrystal> >())
    {
        Monocle::Component::RemoveSelf();
        return;
    }
    Monocle::Component::get_Entity()->Collidable = false;
}

void SolidOnInvinciblePlayer::Removed(System::SharedPtr<Monocle::Entity> entity)
{
    Audio::Play(u"event:/game/general/assist_nonsolid_out", entity->get_Center());
    entity->Collidable = this->wasCollidable;
    entity->Visible = this->wasVisible;
    if (this->outline != nullptr)
    {
        this->outline->RemoveSelf();
    }
    Monocle::Component::Removed(entity);
}

SolidOnInvinciblePlayer::~SolidOnInvinciblePlayer()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SolidOnInvinciblePlayer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::SolidOnInvinciblePlayer::outline", this->outline);
}
#endif

} // namespace Celeste
