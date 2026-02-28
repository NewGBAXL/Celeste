#include "CliffsideWindFlag.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>

#include "Tags.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2218978737u, ::Celeste::CliffsideWindFlag::Segment, ThisTypeBaseTypesInfo);

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CliffsideWindFlag::Segment::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::CliffsideWindFlag::Segment::Texture", this->Texture);
    result.Add("Celeste::CliffsideWindFlag::Segment::Offset", this->Offset);
}
#endif


RTTI_INFO_IMPL_HASH(3981227554u, ::Celeste::CliffsideWindFlag, ThisTypeBaseTypesInfo);

float CliffsideWindFlag::get_wind()
{
    return Calc::ClampedMap(System::Math::Abs((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Wind->X), 0.f, 800.f, 0.f, 1.f);
}

CliffsideWindFlag::CliffsideWindFlag(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), sine(0), random(0), sign(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    System::SharedPtr<MTexture> atlasSubtexturesAt = GFX::Game->GetAtlasSubtexturesAt(u"scenery/cliffside/flag", data->Int(u"index", 0));
    this->segments = System::MakeArray<System::SharedPtr<Celeste::CliffsideWindFlag::Segment>>(atlasSubtexturesAt->get_Width());
    for (int32_t i = 0; i < this->segments->get_Length(); i++)
    {
        System::SharedPtr<CliffsideWindFlag::Segment> segment = System::MakeObject<CliffsideWindFlag::Segment>();
        segment->Texture = atlasSubtexturesAt->GetSubtexture(i, 0, 1, atlasSubtexturesAt->get_Height(), nullptr);
        segment->Offset = Microsoft::Xna::Framework::Vector2((float)i, 0.f);
        this->segments[i] = segment;
    }
    this->sine = Calc::NextFloat(Calc::Random, 6.2831855f);
    this->random = Calc::NextFloat(Calc::Random);
    Monocle::Entity::set_Depth(8999);
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
}

void CliffsideWindFlag::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->sign = 1;
    if (this->get_wind() != 0.f)
    {
        this->sign = System::Math::Sign((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Wind->X);
    }
    for (int32_t i = 0; i < this->segments->get_Length(); i++)
    {
        this->SetFlagSegmentPosition(i, true);
    }
}

void CliffsideWindFlag::Update()
{
    Monocle::Entity::Update();
    if (this->get_wind() != 0.f)
    {
        this->sign = System::Math::Sign((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Wind->X);
    }
    this->sine += Engine::get_DeltaTime() * (4.f + this->get_wind() * 4.f) * (0.8f + this->random * 0.2f);
    for (int32_t i = 0; i < this->segments->get_Length(); i++)
    {
        this->SetFlagSegmentPosition(i, false);
    }
}

float CliffsideWindFlag::Sin(float timer)
{
    return (float)System::Math::Sin((double)(-(double)timer));
}

void CliffsideWindFlag::SetFlagSegmentPosition(int32_t i, bool snap)
{
    System::SharedPtr<CliffsideWindFlag::Segment> segment = this->segments[i];
    float value = (float)(i * this->sign) * (0.2f + this->get_wind() * 0.8f * (0.8f + this->random * 0.2f)) * (0.9f + this->Sin(this->sine) * 0.1f);
    float num = Calc::LerpClamp(this->Sin(this->sine * 0.5f - (float)i * 0.1f) * ((float)i / (float)this->segments->get_Length()) * (float)i * 0.2f, value, (float)System::Math::Ceiling((double)this->get_wind()));
    float num2 = (float)i / (float)this->segments->get_Length() * System::Math::Max(0.1f, 1.f - this->get_wind()) * 16.f;
    if (!snap)
    {
        segment->Offset.X = Calc::Approach(segment->Offset.X, num, Engine::get_DeltaTime() * 40.f);
        segment->Offset.Y = Calc::Approach(segment->Offset.Y, num2, Engine::get_DeltaTime() * 40.f);
        return;
    }
    segment->Offset.X = num;
    segment->Offset.Y = num2;
}

void CliffsideWindFlag::Render()
{
    Monocle::Entity::Render();
    for (int32_t i = 0; i < this->segments->get_Length(); i++)
    {
        System::SharedPtr<CliffsideWindFlag::Segment> segment = this->segments[i];
        float scaleFactor = (float)i / (float)this->segments->get_Length() * this->Sin((float)(-(float)i) * 0.1f + this->sine) * 2.f;
        segment->Texture->Draw(this->Position + segment->Offset + Microsoft::Xna::Framework::Vector2::get_UnitY() * scaleFactor);
    }
}

CliffsideWindFlag::~CliffsideWindFlag()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CliffsideWindFlag::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::CliffsideWindFlag::segments", this->segments);
}
#endif

} // namespace Celeste
