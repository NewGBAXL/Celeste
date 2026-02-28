#include "EffectCutout.h"

#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "VertexLight.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Collider.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2979819942u, ::Celeste::EffectCutout, ThisTypeBaseTypesInfo);

int32_t EffectCutout::get_Left()
{
    return (int32_t)Monocle::Component::get_Entity()->get_Collider()->get_AbsoluteLeft();
}

int32_t EffectCutout::get_Right()
{
    return (int32_t)Monocle::Component::get_Entity()->get_Collider()->get_AbsoluteRight();
}

int32_t EffectCutout::get_Top()
{
    return (int32_t)Monocle::Component::get_Entity()->get_Collider()->get_AbsoluteTop();
}

int32_t EffectCutout::get_Bottom()
{
    return (int32_t)Monocle::Component::get_Entity()->get_Collider()->get_AbsoluteBottom();
}

Microsoft::Xna::Framework::Rectangle EffectCutout::get_Bounds()
{
    return Monocle::Component::get_Entity()->get_Collider()->get_Bounds();
}

EffectCutout::EffectCutout() : Component(true, true), Alpha(1.f), lastVisible(false), lastAlpha(0)
{
}

void EffectCutout::Update()
{
    bool flag = this->Visible && Monocle::Component::get_Entity()->Visible;
    Microsoft::Xna::Framework::Rectangle bounds = this->get_Bounds();
    if (this->lastSize != bounds || this->lastAlpha != this->Alpha || this->lastVisible != flag)
    {
        this->MakeLightsDirty();
        this->lastSize = bounds;
        this->lastAlpha = this->Alpha;
        this->lastVisible = flag;
    }
}

void EffectCutout::Removed(System::SharedPtr<Monocle::Entity> entity)
{
    this->MakeLightsDirty();
    Monocle::Component::Removed(entity);
}

void EffectCutout::EntityRemoved(System::SharedPtr<Monocle::Scene> scene)
{
    this->MakeLightsDirty();
    Monocle::Component::EntityRemoved(scene);
}

void EffectCutout::MakeLightsDirty()
{
    Microsoft::Xna::Framework::Rectangle bounds = this->get_Bounds();
    
    {
        auto component_enumerator = (Monocle::Component::get_Entity()->get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<VertexLight> >())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<VertexLight> vertexLight = System::ExplicitCast<Celeste::VertexLight>(component);
            if (!vertexLight->Dirty)
            {
                Microsoft::Xna::Framework::Rectangle value((int32_t)(vertexLight->get_Center().X - vertexLight->get_EndRadius()), (int32_t)(vertexLight->get_Center().Y - vertexLight->get_EndRadius()), (int32_t)vertexLight->get_EndRadius() * 2, (int32_t)vertexLight->get_EndRadius() * 2);
                if (bounds.Intersects(value) || this->lastSize.Intersects(value))
                {
                    vertexLight->Dirty = true;
                }
            }
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void EffectCutout::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::EffectCutout::lastSize", this->lastSize);
}
#endif

} // namespace Celeste
