#include "SeekerBarrierRenderer.h"

#include "Tags.h"
#include "SeekerBarrier.h"
#include "Monocle/VirtualMap.h"
#include "Monocle/Scene.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "CustomBloom.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4217832169u, ::Celeste::SeekerBarrierRenderer::Edge, ThisTypeBaseTypesInfo);

SeekerBarrierRenderer::Edge::Edge(System::SharedPtr<SeekerBarrier> parent, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b)
    : Visible(false), Length(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Parent = parent;
    this->Visible = true;
    this->A = a;
    this->B = b;
    this->Min = Microsoft::Xna::Framework::Vector2(System::Math::Min(a.X, b.X), System::Math::Min(a.Y, b.Y));
    this->Max = Microsoft::Xna::Framework::Vector2(System::Math::Max(a.X, b.X), System::Math::Max(a.Y, b.Y));
    this->Normal = Calc::SafeNormalize((b - a));
    this->Perpendicular = -Calc::Perpendicular(this->Normal);
    this->Length = (a - b).Length();
}

void SeekerBarrierRenderer::Edge::UpdateWave(float time)
{
    if (this->Wave == nullptr || (float)this->Wave->get_Length() <= this->Length)
    {
        this->Wave = System::MakeArray<float>((int32_t)this->Length + 2, 0.0f);
    }
    int32_t num = 0;
    while ((float)num <= this->Length)
    {
        this->Wave[num] = this->GetWaveAt(time, (float)num, this->Length);
        num++;
    }
}

float SeekerBarrierRenderer::Edge::GetWaveAt(float offset, float along, float length)
{
    if (along <= 1.f || along >= length - 1.f)
    {
        return 0.f;
    }
    if (this->Parent->Solidify >= 1.f)
    {
        return 0.f;
    }
    float num = offset + along * 0.25f;
    float num2 = (float)(System::Math::Sin((double)num) * 2.0 + System::Math::Sin((double)(num * 0.25f)));
    return (1.f + num2 * Ease::SineInOut(Calc::YoYo(along / length))) * (1.f - this->Parent->Solidify);
}

bool SeekerBarrierRenderer::Edge::InView(Microsoft::Xna::Framework::Rectangle& view)
{
    return (float)view.get_Left() < this->Parent->get_X() + this->Max.X && (float)view.get_Right() > this->Parent->get_X() + this->Min.X && (float)view.get_Top() < this->Parent->get_Y() + this->Max.Y && (float)view.get_Bottom() > this->Parent->get_Y() + this->Min.Y;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SeekerBarrierRenderer::Edge::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::SeekerBarrierRenderer::Edge::Parent", this->Parent);
    result.Add("Celeste::SeekerBarrierRenderer::Edge::A", this->A);
    result.Add("Celeste::SeekerBarrierRenderer::Edge::B", this->B);
    result.Add("Celeste::SeekerBarrierRenderer::Edge::Min", this->Min);
    result.Add("Celeste::SeekerBarrierRenderer::Edge::Max", this->Max);
    result.Add("Celeste::SeekerBarrierRenderer::Edge::Normal", this->Normal);
    result.Add("Celeste::SeekerBarrierRenderer::Edge::Perpendicular", this->Perpendicular);
    result.Add("Celeste::SeekerBarrierRenderer::Edge::Wave", this->Wave);
}
#endif


RTTI_INFO_IMPL_HASH(1186003660u, ::Celeste::SeekerBarrierRenderer, ThisTypeBaseTypesInfo);

SeekerBarrierRenderer::SeekerBarrierRenderer()
    : list(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<SeekerBarrier>>>())
    , edges(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<SeekerBarrierRenderer::Edge>>>())
    , dirty(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::Global) | BitTag::to_Int32(Tags::TransitionUpdate)));
    Monocle::Entity::set_Depth(0);
    Monocle::Entity::Add(System::MakeObject<CustomBloom>(static_cast<System::Action<>>(System::Delegate<void()>(&SeekerBarrierRenderer::OnRenderBloom, this))));
}

void SeekerBarrierRenderer::Track(System::SharedPtr<SeekerBarrier> block)
{
    this->list->Add(block);
    if (this->tiles == nullptr)
    {
        this->levelTileBounds = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_TileBounds();
        this->tiles = System::MakeObject<VirtualMap<bool>>(this->levelTileBounds.Width, this->levelTileBounds.Height, false);
    }
    int32_t num = (int32_t)block->get_X() / 8;
    while ((float)num < block->get_Right() / 8.f)
    {
        int32_t num2 = (int32_t)block->get_Y() / 8;
        while ((float)num2 < block->get_Bottom() / 8.f)
        {
            this->tiles->idx_set(num - this->levelTileBounds.X, num2 - this->levelTileBounds.Y, true);
            num2++;
        }
        num++;
    }
    this->dirty = true;
}

void SeekerBarrierRenderer::Untrack(System::SharedPtr<SeekerBarrier> block)
{
    this->list->Remove(block);
    if (this->list->get_Count() <= 0)
    {
        this->tiles.reset();
    }
    else
    {
        int32_t num = (int32_t)block->get_X() / 8;
        while ((float)num < block->get_Right() / 8.f)
        {
            int32_t num2 = (int32_t)block->get_Y() / 8;
            while ((float)num2 < block->get_Bottom() / 8.f)
            {
                this->tiles->idx_set(num - this->levelTileBounds.X, num2 - this->levelTileBounds.Y, false);
                num2++;
            }
            num++;
        }
    }
    this->dirty = true;
}

void SeekerBarrierRenderer::Update()
{
    if (this->dirty)
    {
        this->RebuildEdges();
    }
    this->UpdateEdges();
}

void SeekerBarrierRenderer::UpdateEdges()
{
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    Microsoft::Xna::Framework::Rectangle rectangle((int32_t)camera->get_Left() - 4, (int32_t)camera->get_Top() - 4, (int32_t)(camera->get_Right() - camera->get_Left()) + 8, (int32_t)(camera->get_Bottom() - camera->get_Top()) + 8);
    for (int32_t i = 0; i < this->edges->get_Count(); i++)
    {
        if (this->edges->idx_get(i)->Visible)
        {
            if (Monocle::Entity::get_Scene()->OnInterval(0.25f, (float)i * 0.01f) && !this->edges->idx_get(i)->InView(System::Ref(rectangle)))
            {
                this->edges->idx_get(i)->Visible = false;
            }
        }
        else if (Monocle::Entity::get_Scene()->OnInterval(0.05f, (float)i * 0.01f) && this->edges->idx_get(i)->InView(System::Ref(rectangle)))
        {
            this->edges->idx_get(i)->Visible = true;
        }
        if (this->edges->idx_get(i)->Visible && (Monocle::Entity::get_Scene()->OnInterval(0.05f, (float)i * 0.01f) || this->edges->idx_get(i)->Wave == nullptr))
        {
            this->edges->idx_get(i)->UpdateWave(Monocle::Entity::get_Scene()->TimeActive * 3.f);
        }
    }
}

void SeekerBarrierRenderer::RebuildEdges()
{
    this->dirty = false;
    this->edges->Clear();
    if (this->list->get_Count() > 0)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
        int32_t left = level->get_TileBounds().get_Left();
        int32_t top = level->get_TileBounds().get_Top();
        int32_t right = level->get_TileBounds().get_Right();
        int32_t bottom = level->get_TileBounds().get_Bottom();
        System::ArrayPtr<Microsoft::Xna::Framework::Point> array = System::MakeArray<Microsoft::Xna::Framework::Point>({Microsoft::Xna::Framework::Point(0, -1), Microsoft::Xna::Framework::Point(0, 1), Microsoft::Xna::Framework::Point(-1, 0), Microsoft::Xna::Framework::Point(1, 0)});
        
        {
            auto seekerBarrier_enumerator = (this->list)->GetEnumerator();
            while (seekerBarrier_enumerator->MoveNext())
            {
                auto&& seekerBarrier = seekerBarrier_enumerator->get_Current();
                
                int32_t num = (int32_t)seekerBarrier->get_X() / 8;
                while ((float)num < seekerBarrier->get_Right() / 8.f)
                {
                    int32_t num2 = (int32_t)seekerBarrier->get_Y() / 8;
                    while ((float)num2 < seekerBarrier->get_Bottom() / 8.f)
                    {
                        
                        {
                            for (Microsoft::Xna::Framework::Point point : array)
                            {
                                Microsoft::Xna::Framework::Point point2(-point.Y, point.X);
                                if (!this->Inside(num + point.X, num2 + point.Y) && (!this->Inside(num - point2.X, num2 - point2.Y) || this->Inside(num + point.X - point2.X, num2 + point.Y - point2.Y)))
                                {
                                    Microsoft::Xna::Framework::Point point3(num, num2);
                                    Microsoft::Xna::Framework::Point point4(num + point2.X, num2 + point2.Y);
                                    Microsoft::Xna::Framework::Vector2 value = Microsoft::Xna::Framework::Vector2(4.f) + Microsoft::Xna::Framework::Vector2((float)(point.X - point2.X), (float)(point.Y - point2.Y)) * 4.f;
                                    while (this->Inside(point4.X, point4.Y) && !this->Inside(point4.X + point.X, point4.Y + point.Y))
                                    {
                                        point4.X += point2.X;
                                        point4.Y += point2.Y;
                                    }
                                    Microsoft::Xna::Framework::Vector2 a = Microsoft::Xna::Framework::Vector2((float)point3.X, (float)point3.Y) * 8.f + value - seekerBarrier->Position;
                                    Microsoft::Xna::Framework::Vector2 b = Microsoft::Xna::Framework::Vector2((float)point4.X, (float)point4.Y) * 8.f + value - seekerBarrier->Position;
                                    this->edges->Add(System::MakeObject<SeekerBarrierRenderer::Edge>(seekerBarrier, a, b));
                                }
                            }
                            
                        }
                        num2++;
                    }
                    num++;
                }
            }
        }
    }
}

bool SeekerBarrierRenderer::Inside(int32_t tx, int32_t ty)
{
    return this->tiles->idx_get(tx - this->levelTileBounds.X, ty - this->levelTileBounds.Y);
}

void SeekerBarrierRenderer::OnRenderBloom()
{
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    Microsoft::Xna::Framework::Rectangle((int32_t)camera->get_Left(), (int32_t)camera->get_Top(), (int32_t)(camera->get_Right() - camera->get_Left()), (int32_t)(camera->get_Bottom() - camera->get_Top()));
    
    {
        auto seekerBarrier_enumerator = (this->list)->GetEnumerator();
        while (seekerBarrier_enumerator->MoveNext())
        {
            auto&& seekerBarrier = seekerBarrier_enumerator->get_Current();
            
            if (seekerBarrier->Visible)
            {
                Draw::Rect(seekerBarrier->get_X(), seekerBarrier->get_Y(), seekerBarrier->get_Width(), seekerBarrier->get_Height(), Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
    
    {
        auto edge_enumerator = (this->edges)->GetEnumerator();
        while (edge_enumerator->MoveNext())
        {
            auto&& edge = edge_enumerator->get_Current();
            
            if (edge->Visible)
            {
                Microsoft::Xna::Framework::Vector2 value = edge->Parent->Position + edge->A;
                edge->Parent->Position + edge->B;
                int32_t num = 0;
                while ((float)num <= edge->Length)
                {
                    Microsoft::Xna::Framework::Vector2 vector = value + edge->Normal * (float)num;
                    Draw::Line(vector, vector + edge->Perpendicular * edge->Wave[num], Microsoft::Xna::Framework::Color::get_White());
                    num++;
                }
            }
        }
    }
}

void SeekerBarrierRenderer::Render()
{
    if (this->list->get_Count() <= 0)
    {
        return;
    }
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White() * 0.15f;
    Microsoft::Xna::Framework::Color value = Microsoft::Xna::Framework::Color::get_White() * 0.25f;
    
    {
        auto seekerBarrier_enumerator = (this->list)->GetEnumerator();
        while (seekerBarrier_enumerator->MoveNext())
        {
            auto&& seekerBarrier = seekerBarrier_enumerator->get_Current();
            
            if (seekerBarrier->Visible)
            {
                Draw::Rect(seekerBarrier->get_Collider(), color);
            }
        }
    }
    if (this->edges->get_Count() > 0)
    {
        auto edge_enumerator = (this->edges)->GetEnumerator();
        while (edge_enumerator->MoveNext())
        {
            auto&& edge = edge_enumerator->get_Current();
            
            if (edge->Visible)
            {
                Microsoft::Xna::Framework::Vector2 value2 = edge->Parent->Position + edge->A;
                edge->Parent->Position + edge->B;
                Microsoft::Xna::Framework::Color::Lerp(value, Microsoft::Xna::Framework::Color::get_White(), edge->Parent->Flash);
                int32_t num = 0;
                while ((float)num <= edge->Length)
                {
                    Microsoft::Xna::Framework::Vector2 vector = value2 + edge->Normal * (float)num;
                    Draw::Line(vector, vector + edge->Perpendicular * edge->Wave[num], color);
                    num++;
                }
            }
        }
    }
}

SeekerBarrierRenderer::~SeekerBarrierRenderer()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SeekerBarrierRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SeekerBarrierRenderer::list", this->list);
    result.Add("Celeste::SeekerBarrierRenderer::edges", this->edges);
    result.Add("Celeste::SeekerBarrierRenderer::tiles", this->tiles);
    result.Add("Celeste::SeekerBarrierRenderer::levelTileBounds", this->levelTileBounds);
}
#endif

} // namespace Celeste
