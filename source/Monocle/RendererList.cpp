#include "Monocle/RendererList.h"

#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <cstdint>

#include "Monocle/Scene.h"
#include "Monocle/Renderer.h"
#include "Monocle/Draw.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1956611386u, ::Monocle::RendererList, ThisTypeBaseTypesInfo);

RendererList::RendererList(System::SharedPtr<Scene> scene)
{
    this->scene = scene;
    this->Renderers = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Renderer>>>();
    this->adding = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Renderer>>>();
    this->removing = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Renderer>>>();
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(RendererList, CODEPORTING_ARGS(System::SharedPtr<Scene> scene), CODEPORTING_ARGS(scene));

void RendererList::UpdateLists()
{
    if (this->adding->get_Count() > 0)
    {
        auto item_enumerator = (this->adding)->GetEnumerator();
        while (item_enumerator->MoveNext())
        {
            auto&& item = item_enumerator->get_Current();
            
            this->Renderers->Add(item);
        }
    }
    this->adding->Clear();
    if (this->removing->get_Count() > 0)
    {
        auto item2_enumerator = (this->removing)->GetEnumerator();
        while (item2_enumerator->MoveNext())
        {
            auto&& item2 = item2_enumerator->get_Current();
            
            this->Renderers->Remove(item2);
        }
    }
    this->removing->Clear();
}

void RendererList::Update()
{
    auto renderer_enumerator = (this->Renderers)->GetEnumerator();
    while (renderer_enumerator->MoveNext())
    {
        auto&& renderer = renderer_enumerator->get_Current();
        
        renderer->Update(this->scene);
    }
}

void RendererList::BeforeRender()
{
    for (int32_t i = 0; i < this->Renderers->get_Count(); i++)
    {
        if (this->Renderers->idx_get(i)->Visible)
        {
            Draw::set_Renderer(this->Renderers->idx_get(i));
            this->Renderers->idx_get(i)->BeforeRender(this->scene);
        }
    }
}

void RendererList::Render()
{
    for (int32_t i = 0; i < this->Renderers->get_Count(); i++)
    {
        if (this->Renderers->idx_get(i)->Visible)
        {
            Draw::set_Renderer(this->Renderers->idx_get(i));
            this->Renderers->idx_get(i)->Render(this->scene);
        }
    }
}

void RendererList::AfterRender()
{
    for (int32_t i = 0; i < this->Renderers->get_Count(); i++)
    {
        if (this->Renderers->idx_get(i)->Visible)
        {
            Draw::set_Renderer(this->Renderers->idx_get(i));
            this->Renderers->idx_get(i)->AfterRender(this->scene);
        }
    }
}

void RendererList::MoveToFront(System::SharedPtr<Renderer> renderer)
{
    this->Renderers->Remove(renderer);
    this->Renderers->Add(renderer);
}

void RendererList::Add(System::SharedPtr<Renderer> renderer)
{
    this->adding->Add(renderer);
}

void RendererList::Remove(System::SharedPtr<Renderer> renderer)
{
    this->removing->Add(renderer);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void RendererList::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::RendererList::Renderers", this->Renderers);
    result.Add("Monocle::RendererList::adding", this->adding);
    result.Add("Monocle::RendererList::removing", this->removing);
    result.Add("Monocle::RendererList::scene", this->scene);
}
#endif

} // namespace Monocle
