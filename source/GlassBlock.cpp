#include "GlassBlock.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>

#include "SolidTiles.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Draw.h"
#include "MirrorSurface.h"
#include "LightOcclude.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2104266094u, ::Celeste::GlassBlock::Line, ThisTypeBaseTypesInfo);

GlassBlock::Line::Line(Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b)
{
    (*this).A = a;
    (*this).B = b;
}

GlassBlock::Line::Line()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GlassBlock::Line::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::GlassBlock::Line::A", this->A);
    result.Add("Celeste::GlassBlock::Line::B", this->B);
}
#endif


RTTI_INFO_IMPL_HASH(1557722586u, ::Celeste::GlassBlock, ThisTypeBaseTypesInfo);

GlassBlock::GlassBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, bool sinks)
    : Solid(position, width, height, false), sinks(false), startY(0)
    , lines(System::MakeObject<System::Collections::Generic::List<GlassBlock::Line>>())
    , lineColor(Microsoft::Xna::Framework::Color::get_White())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->sinks = sinks;
    this->startY = Celeste::Solid::get_Y();
    Celeste::Solid::set_Depth(-10000);
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(1.f));
    Monocle::Entity::Add(System::MakeObject<MirrorSurface>(static_cast<System::Action<>>(nullptr)));
    this->SurfaceSoundIndex = 32;
}

GlassBlock::GlassBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : GlassBlock(data->Position + offset, (float)data->Width, (float)data->Height, data->Bool(u"sinks", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void GlassBlock::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    int32_t num = (int32_t)Celeste::Solid::get_Width() / 8;
    int32_t num2 = (int32_t)Celeste::Solid::get_Height() / 8;
    this->AddSide(Microsoft::Xna::Framework::Vector2(0.f, 0.f), Microsoft::Xna::Framework::Vector2(0.f, -1.f), num);
    this->AddSide(Microsoft::Xna::Framework::Vector2((float)(num - 1), 0.f), Microsoft::Xna::Framework::Vector2(1.f, 0.f), num2);
    this->AddSide(Microsoft::Xna::Framework::Vector2((float)(num - 1), (float)(num2 - 1)), Microsoft::Xna::Framework::Vector2(0.f, 1.f), num);
    this->AddSide(Microsoft::Xna::Framework::Vector2(0.f, (float)(num2 - 1)), Microsoft::Xna::Framework::Vector2(-1.f, 0.f), num2);
}

float GlassBlock::Mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

void GlassBlock::AddSide(Microsoft::Xna::Framework::Vector2 start, Microsoft::Xna::Framework::Vector2 normal, int32_t tiles)
{
    Microsoft::Xna::Framework::Vector2 vector(-normal.Y, normal.X);
    for (int32_t i = 0; i < tiles; i++)
    {
        if (this->Open(start + vector * (float)i + normal))
        {
            Microsoft::Xna::Framework::Vector2 value = (start + vector * (float)i) * 8.f + Microsoft::Xna::Framework::Vector2(4.f) - vector * 4.f + normal * 4.f;
            if (!this->Open(start + vector * (float)(i - 1)))
            {
                value -= vector;
            }
            while (i < tiles && this->Open(start + vector * (float)i + normal))
            {
                i++;
            }
            Microsoft::Xna::Framework::Vector2 value2 = (start + vector * (float)i) * 8.f + Microsoft::Xna::Framework::Vector2(4.f) - vector * 4.f + normal * 4.f;
            if (!this->Open(start + vector * (float)i))
            {
                value2 += vector;
            }
            this->lines->Add(GlassBlock::Line(value + normal, value2 + normal));
        }
    }
}

bool GlassBlock::Open(Microsoft::Xna::Framework::Vector2 tile)
{
    Microsoft::Xna::Framework::Vector2 point(Celeste::Solid::get_X() + tile.X * 8.f + 4.f, Celeste::Solid::get_Y() + tile.Y * 8.f + 4.f);
    return !Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<SolidTiles> >(point) && !Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<GlassBlock> >(point);
}

void GlassBlock::Render()
{
    auto line_enumerator = (this->lines)->GetEnumerator();
    while (line_enumerator->MoveNext())
    {
        auto&& line = line_enumerator->get_Current();
        
        Draw::Line(this->Position + line.A, this->Position + line.B, this->lineColor);
    }
}

GlassBlock::~GlassBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GlassBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::GlassBlock::lines", this->lines);
    result.Add("Celeste::GlassBlock::lineColor", this->lineColor);
}
#endif

} // namespace Celeste
