#include "LightOcclude.h"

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

RTTI_INFO_IMPL_HASH(3646847820u, ::Celeste::LightOcclude, ThisTypeBaseTypesInfo);

int32_t LightOcclude::get_Left()
{
    if (this->bounds != nullptr)
    {
        return (int32_t)Monocle::Component::get_Entity()->get_X() + this->bounds.get_Value().get_Left();
    }
    return (int32_t)Monocle::Component::get_Entity()->get_Collider()->get_AbsoluteLeft();
}

int32_t LightOcclude::get_Width()
{
    if (this->bounds != nullptr)
    {
        return this->bounds.get_Value().Width;
    }
    return (int32_t)Monocle::Component::get_Entity()->get_Collider()->get_Width();
}

int32_t LightOcclude::get_Top()
{
    if (this->bounds != nullptr)
    {
        return (int32_t)Monocle::Component::get_Entity()->get_Y() + this->bounds.get_Value().get_Top();
    }
    return (int32_t)Monocle::Component::get_Entity()->get_Collider()->get_AbsoluteTop();
}

int32_t LightOcclude::get_Height()
{
    if (this->bounds != nullptr)
    {
        return this->bounds.get_Value().Height;
    }
    return (int32_t)Monocle::Component::get_Entity()->get_Collider()->get_Height();
}

int32_t LightOcclude::get_Right()
{
    return this->get_Left() + this->get_Width();
}

int32_t LightOcclude::get_Bottom()
{
    return this->get_Top() + this->get_Height();
}

LightOcclude::LightOcclude(float alpha /* = 1.f*/) : Component(true, true), Alpha(1.f), lastVisible(false)
    , lastAlpha(0)
{
    this->Alpha = alpha;
}

LightOcclude::LightOcclude(Microsoft::Xna::Framework::Rectangle bounds, float alpha /* = 1.f*/) : LightOcclude(alpha)
{
    this->bounds = System::Nullable<Microsoft::Xna::Framework::Rectangle>(bounds);
}

void LightOcclude::Update()
{
    Monocle::Component::Update();
    bool flag = this->Visible && Monocle::Component::get_Entity()->Visible;
    Microsoft::Xna::Framework::Rectangle b(this->get_Left(), this->get_Top(), this->get_Width(), this->get_Height());
    if (this->lastSize != b || this->lastVisible != flag || this->lastAlpha != this->Alpha)
    {
        this->MakeLightsDirty();
        this->lastVisible = flag;
        this->lastSize = b;
        this->lastAlpha = this->Alpha;
    }
}

void LightOcclude::Removed(System::SharedPtr<Monocle::Entity> entity)
{
    this->MakeLightsDirty();
    Monocle::Component::Removed(entity);
}

void LightOcclude::EntityRemoved(System::SharedPtr<Monocle::Scene> scene)
{
    this->MakeLightsDirty();
    Monocle::Component::EntityRemoved(scene);
}

void LightOcclude::MakeLightsDirty()
{
    Microsoft::Xna::Framework::Rectangle rectangle(this->get_Left(), this->get_Top(), this->get_Width(), this->get_Height());
    
    {
        auto component_enumerator = (Monocle::Component::get_Entity()->get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<VertexLight> >())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<VertexLight> vertexLight = System::ExplicitCast<Celeste::VertexLight>(component);
            if (!vertexLight->Dirty)
            {
                Microsoft::Xna::Framework::Rectangle value((int32_t)(vertexLight->get_Center().X - vertexLight->get_EndRadius()), (int32_t)(vertexLight->get_Center().Y - vertexLight->get_EndRadius()), (int32_t)vertexLight->get_EndRadius() * 2, (int32_t)vertexLight->get_EndRadius() * 2);
                if (rectangle.Intersects(value) || this->lastSize.Intersects(value))
                {
                    vertexLight->Dirty = true;
                }
            }
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LightOcclude::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::LightOcclude::RenderBounds", this->RenderBounds);
    result.Add("Celeste::LightOcclude::bounds", this->bounds);
    result.Add("Celeste::LightOcclude::lastSize", this->lastSize);
}
#endif

} // namespace Celeste
