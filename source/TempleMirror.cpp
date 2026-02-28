#include "TempleMirror.h"

#include <system/scope_guard.h>
#include <system/multi_array.h>
#include <functional>

#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Draw.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "MirrorSurface.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3494029176u, ::Celeste::TempleMirror::Frame, ThisTypeBaseTypesInfo);

TempleMirror::Frame::Frame(System::SharedPtr<TempleMirror> mirror)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->mirror = mirror;
    Monocle::Entity::set_Depth(8995);
}

void TempleMirror::Frame::Render()
{
    this->Position = this->mirror->Position;
    System::ArrayPtr<std::vector<System::SharedPtr<MTexture>>> frame = this->mirror->frame;
    Microsoft::Xna::Framework::Vector2 size = this->mirror->size;
    frame[0][0]->Draw(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 0.f));
    frame[2][0]->Draw(this->Position + Microsoft::Xna::Framework::Vector2(size.X - 8.f, 0.f));
    frame[0][2]->Draw(this->Position + Microsoft::Xna::Framework::Vector2(0.f, size.Y - 8.f));
    frame[2][2]->Draw(this->Position + Microsoft::Xna::Framework::Vector2(size.X - 8.f, size.Y - 8.f));
    int32_t num = 1;
    while ((float)num < size.X / 8.f - 1.f)
    {
        frame[1][0]->Draw(this->Position + Microsoft::Xna::Framework::Vector2((float)(num * 8), 0.f));
        frame[1][2]->Draw(this->Position + Microsoft::Xna::Framework::Vector2((float)(num * 8), size.Y - 8.f));
        num++;
    }
    int32_t num2 = 1;
    while ((float)num2 < size.Y / 8.f - 1.f)
    {
        frame[0][1]->Draw(this->Position + Microsoft::Xna::Framework::Vector2(0.f, (float)(num2 * 8)));
        frame[2][1]->Draw(this->Position + Microsoft::Xna::Framework::Vector2(size.X - 8.f, (float)(num2 * 8)));
        num2++;
    }
}

TempleMirror::Frame::~Frame()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleMirror::Frame::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TempleMirror::Frame::mirror", this->mirror);
}
#endif


RTTI_INFO_IMPL_HASH(2101666101u, ::Celeste::TempleMirror, ThisTypeBaseTypesInfo);

void TempleMirror::_anonymous_method_0(System::SharedPtr<TempleMirror> self)
{
    Draw::Rect(Monocle::Entity::get_X() + 2.f, Monocle::Entity::get_Y() + 2.f, this->size.X - 4.f, this->size.Y - 4.f, this->surface->get_ReflectionColor());
}

TempleMirror::TempleMirror(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(e->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->color = Calc::HexToColor(u"05070e");
    this->frame = System::MakeArray<std::vector<System::SharedPtr<MTexture>>>(3);
    RESIZE_MARRAY(i1, this->frame->data(), 3)
    RESIZE_MARRAY_END()
    
    
    this->size = Microsoft::Xna::Framework::Vector2((float)e->Width, (float)e->Height);
    Monocle::Entity::set_Depth(9500);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)e->Width, (float)e->Height, 0.f, 0.f));
    Monocle::Entity::Add(this->surface = System::MakeObject<MirrorSurface>(static_cast<System::Action<>>(nullptr)));
    this->surface->set_ReflectionOffset(Microsoft::Xna::Framework::Vector2(e->Float(u"reflectX", 0.f), e->Float(u"reflectY", 0.f)));
    this->surface->OnRender = std::bind(&TempleMirror::_anonymous_method_0, this, System::MakeSharedPtr(this));
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"scenery/templemirror");
    for (int32_t i = 0; i < mtexture->get_Width() / 8; i++)
    {
        for (int32_t j = 0; j < mtexture->get_Height() / 8; j++)
        {
            this->frame[i][j] = mtexture->GetSubtexture(Microsoft::Xna::Framework::Rectangle(i * 8, j * 8, 8, 8));
        }
    }
}

void TempleMirror::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    scene->Add(System::MakeObject<TempleMirror::Frame>(System::MakeSharedPtr(this)));
}

void TempleMirror::Render()
{
    Draw::Rect(Monocle::Entity::get_X() + 3.f, Monocle::Entity::get_Y() + 3.f, this->size.X - 6.f, this->size.Y - 6.f, this->color);
}

TempleMirror::~TempleMirror()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleMirror::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TempleMirror::color", this->color);
    result.Add("Celeste::TempleMirror::size", this->size);
    result.Add("Celeste::TempleMirror::frame", this->frame);
    result.Add("Celeste::TempleMirror::surface", this->surface);
}
#endif

} // namespace Celeste
