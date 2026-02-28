#include "Monocle/ColliderList.h"

#include <system/scope_guard.h>
#include <system/linq/enumerable.h>
#include <system/exceptions.h>
#include <cstdint>

#include "Monocle/Hitbox.h"
#include "Monocle/Grid.h"
#include "Monocle/Entity.h"
#include "Monocle/Circle.h"
#include "Monocle/Camera.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3188202123u, ::Monocle::ColliderList, ThisTypeBaseTypesInfo);

System::ArrayPtr<System::SharedPtr<Collider>> ColliderList::get_colliders()
{
    return pr_colliders;
}

void ColliderList::set_colliders(System::ArrayPtr<System::SharedPtr<Collider>> value)
{
    pr_colliders = value;
}

float ColliderList::get_Width()
{
    return this->get_Right() - this->get_Left();
}

void ColliderList::set_Width(float value)
{
    throw System::NotImplementedException();
}

float ColliderList::get_Height()
{
    return this->get_Bottom() - this->get_Top();
}

void ColliderList::set_Height(float value)
{
    throw System::NotImplementedException();
}

float ColliderList::get_Left()
{
    float left = this->get_colliders()[0]->get_Left();
    for (int32_t i = 1; i < this->get_colliders()->get_Length(); i++)
    {
        if (this->get_colliders()[i]->get_Left() < left)
        {
            left = this->get_colliders()[i]->get_Left();
        }
    }
    return left;
}

void ColliderList::set_Left(float value)
{
    float num = value - this->get_Left();
    
    {
        for (System::SharedPtr<Collider> collider : this->get_colliders())
        {
            this->Position.X = this->Position.X + num;
        }
        
    }
}

float ColliderList::get_Right()
{
    float right = this->get_colliders()[0]->get_Right();
    for (int32_t i = 1; i < this->get_colliders()->get_Length(); i++)
    {
        if (this->get_colliders()[i]->get_Right() > right)
        {
            right = this->get_colliders()[i]->get_Right();
        }
    }
    return right;
}

void ColliderList::set_Right(float value)
{
    float num = value - this->get_Right();
    
    {
        for (System::SharedPtr<Collider> collider : this->get_colliders())
        {
            this->Position.X = this->Position.X + num;
        }
        
    }
}

float ColliderList::get_Top()
{
    float top = this->get_colliders()[0]->get_Top();
    for (int32_t i = 1; i < this->get_colliders()->get_Length(); i++)
    {
        if (this->get_colliders()[i]->get_Top() < top)
        {
            top = this->get_colliders()[i]->get_Top();
        }
    }
    return top;
}

void ColliderList::set_Top(float value)
{
    float num = value - this->get_Top();
    
    {
        for (System::SharedPtr<Collider> collider : this->get_colliders())
        {
            this->Position.Y = this->Position.Y + num;
        }
        
    }
}

float ColliderList::get_Bottom()
{
    float bottom = this->get_colliders()[0]->get_Bottom();
    for (int32_t i = 1; i < this->get_colliders()->get_Length(); i++)
    {
        if (this->get_colliders()[i]->get_Bottom() > bottom)
        {
            bottom = this->get_colliders()[i]->get_Bottom();
        }
    }
    return bottom;
}

void ColliderList::set_Bottom(float value)
{
    float num = value - this->get_Bottom();
    
    {
        for (System::SharedPtr<Collider> collider : this->get_colliders())
        {
            this->Position.Y = this->Position.Y + num;
        }
        
    }
}

ColliderList::ColliderList(const System::ArrayPtr<System::SharedPtr<Collider>>& colliders)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_colliders(colliders);
}

void ColliderList::Add(const System::ArrayPtr<System::SharedPtr<Collider>>& toAdd)
{
    System::ArrayPtr<System::SharedPtr<Collider>> array = System::MakeArray<System::SharedPtr<Monocle::Collider>>(this->get_colliders()->get_Length() + toAdd->get_Length());
    for (int32_t i = 0; i < this->get_colliders()->get_Length(); i++)
    {
        array[i] = this->get_colliders()[i];
    }
    for (int32_t j = 0; j < toAdd->get_Length(); j++)
    {
        array[j + this->get_colliders()->get_Length()] = toAdd[j];
        toAdd[j]->Added(Monocle::Collider::get_Entity());
    }
    this->set_colliders(array);
}

void ColliderList::Remove(const System::ArrayPtr<System::SharedPtr<Collider>>& toRemove)
{
    System::ArrayPtr<System::SharedPtr<Collider>> array = System::MakeArray<System::SharedPtr<Monocle::Collider>>(this->get_colliders()->get_Length() - toRemove->get_Length());
    int32_t num = 0;
    
    {
        for (System::SharedPtr<Collider> collider : this->get_colliders())
        {
            if (!toRemove->LINQ_Contains(collider))
            {
                array[num] = collider;
                num++;
            }
        }
        
    }
    this->set_colliders(array);
}

void ColliderList::Added(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Collider::Added(entity);
    System::ArrayPtr<System::SharedPtr<Collider>> colliders = this->get_colliders();
    for (int32_t i = 0; i < colliders->get_Length(); i++)
    {
        colliders[i]->Added(entity);
    }
}

void ColliderList::Removed()
{
    Monocle::Collider::Removed();
    System::ArrayPtr<System::SharedPtr<Collider>> colliders = this->get_colliders();
    for (int32_t i = 0; i < colliders->get_Length(); i++)
    {
        colliders[i]->Removed();
    }
}

System::SharedPtr<Collider> ColliderList::Clone()
{
    System::ArrayPtr<System::SharedPtr<Collider>> array = System::MakeArray<System::SharedPtr<Monocle::Collider>>(this->get_colliders()->get_Length());
    for (int32_t i = 0; i < this->get_colliders()->get_Length(); i++)
    {
        array[i] = this->get_colliders()[i]->Clone();
    }
    return System::MakeObject<ColliderList>(array);
}

void ColliderList::Render(System::SharedPtr<Camera> camera, Microsoft::Xna::Framework::Color color)
{
    System::ArrayPtr<System::SharedPtr<Collider>> colliders = this->get_colliders();
    for (int32_t i = 0; i < colliders->get_Length(); i++)
    {
        colliders[i]->Render(camera, color);
    }
}

bool ColliderList::Collide(Microsoft::Xna::Framework::Vector2 point)
{
    System::ArrayPtr<System::SharedPtr<Collider>> colliders = this->get_colliders();
    for (int32_t i = 0; i < colliders->get_Length(); i++)
    {
        if (colliders[i]->Collide(point))
        {
            return true;
        }
    }
    return false;
}

bool ColliderList::Collide(Microsoft::Xna::Framework::Rectangle rect)
{
    System::ArrayPtr<System::SharedPtr<Collider>> colliders = this->get_colliders();
    for (int32_t i = 0; i < colliders->get_Length(); i++)
    {
        if (colliders[i]->Collide(rect))
        {
            return true;
        }
    }
    return false;
}

bool ColliderList::Collide(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
{
    System::ArrayPtr<System::SharedPtr<Collider>> colliders = this->get_colliders();
    for (int32_t i = 0; i < colliders->get_Length(); i++)
    {
        if (colliders[i]->Collide(from, to))
        {
            return true;
        }
    }
    return false;
}

bool ColliderList::Collide(System::SharedPtr<Hitbox> hitbox)
{
    System::ArrayPtr<System::SharedPtr<Collider>> colliders = this->get_colliders();
    for (int32_t i = 0; i < colliders->get_Length(); i++)
    {
        if (colliders[i]->Collide(hitbox))
        {
            return true;
        }
    }
    return false;
}

bool ColliderList::Collide(System::SharedPtr<Grid> grid)
{
    System::ArrayPtr<System::SharedPtr<Collider>> colliders = this->get_colliders();
    for (int32_t i = 0; i < colliders->get_Length(); i++)
    {
        if (colliders[i]->Collide(grid))
        {
            return true;
        }
    }
    return false;
}

bool ColliderList::Collide(System::SharedPtr<Circle> circle)
{
    System::ArrayPtr<System::SharedPtr<Collider>> colliders = this->get_colliders();
    for (int32_t i = 0; i < colliders->get_Length(); i++)
    {
        if (colliders[i]->Collide(circle))
        {
            return true;
        }
    }
    return false;
}

bool ColliderList::Collide(System::SharedPtr<ColliderList> list)
{
    System::ArrayPtr<System::SharedPtr<Collider>> colliders = this->get_colliders();
    for (int32_t i = 0; i < colliders->get_Length(); i++)
    {
        if (colliders[i]->Collide(list))
        {
            return true;
        }
    }
    return false;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ColliderList::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Collider::GetSharedMembers(result);
    
    result.Add("Monocle::ColliderList::pr_colliders", this->pr_colliders);
}
#endif

} // namespace Monocle
