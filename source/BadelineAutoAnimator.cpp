#include "BadelineAutoAnimator.h"

#include <system/math.h>
#include <system/array.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "Textbox.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tracker.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(740488083u, ::Celeste::BadelineAutoAnimator, ThisTypeBaseTypesInfo);

BadelineAutoAnimator::BadelineAutoAnimator() : Component(true, false), Enabled(true), wasSyncingSprite(false)
{
}

void BadelineAutoAnimator::_anonymous_method_0(System::SharedPtr<BadelineAutoAnimator> self, float f)
{
    System::SharedPtr<Sprite> sprite = Monocle::Component::get_Entity()->Get<System::SharedPtr<Sprite> >();
    if (sprite != nullptr)
    {
        sprite->Scale = Microsoft::Xna::Framework::Vector2((float)System::Math::Sign(sprite->Scale.X), 1.f) * (1.f + 0.25f * f);
    }
}

void BadelineAutoAnimator::Added(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Added(entity);
    entity->Add(this->pop = Wiggler::Create(0.5f, 4.f, static_cast<System::Action<float>>(std::bind(&BadelineAutoAnimator::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
}

void BadelineAutoAnimator::Removed(System::SharedPtr<Monocle::Entity> entity)
{
    entity->Remove(this->pop);
    Monocle::Component::Removed(entity);
}

void BadelineAutoAnimator::SetReturnToAnimation(System::String anim)
{
    this->lastAnimation = anim;
}

void BadelineAutoAnimator::Update()
{
    System::SharedPtr<Sprite> sprite = Monocle::Component::get_Entity()->Get<System::SharedPtr<Sprite> >();
    if (Monocle::Component::get_Scene() != nullptr && sprite != nullptr)
    {
        bool flag = false;
        System::SharedPtr<Textbox> entity = Monocle::Component::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Textbox> >();
        if (this->Enabled && entity != nullptr && Calc::IsIgnoreCase(entity->get_PortraitName(), System::MakeArray<System::String>({u"badeline"})))
        {
            if (Calc::IsIgnoreCase(entity->get_PortraitAnimation(), System::MakeArray<System::String>({u"scoff"})))
            {
                if (!this->wasSyncingSprite)
                {
                    this->lastAnimation = sprite->get_CurrentAnimationID();
                }
                sprite->Play(u"laugh", false, false);
                flag = (this->wasSyncingSprite = true);
            }
            else if (Calc::IsIgnoreCase(entity->get_PortraitAnimation(), System::MakeArray<System::String>({u"yell", u"freakA", u"freakB", u"freakC"})))
            {
                if (!this->wasSyncingSprite)
                {
                    this->pop->Start();
                    this->lastAnimation = sprite->get_CurrentAnimationID();
                }
                sprite->Play(u"angry", false, false);
                flag = (this->wasSyncingSprite = true);
            }
        }
        if (this->wasSyncingSprite && !flag)
        {
            this->wasSyncingSprite = false;
            if (System::String::IsNullOrEmpty(this->lastAnimation) || this->lastAnimation == u"spin")
            {
                this->lastAnimation = u"fallSlow";
            }
            if (sprite->get_CurrentAnimationID() == u"angry")
            {
                this->pop->Start();
            }
            sprite->Play(this->lastAnimation, false, false);
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BadelineAutoAnimator::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::BadelineAutoAnimator::pop", this->pop);
}
#endif

} // namespace Celeste
