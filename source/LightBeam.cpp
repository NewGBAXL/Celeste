#include "LightBeam.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>

#include "Tags.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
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

RTTI_INFO_IMPL_HASH(3820533756u, ::Celeste::LightBeam, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> LightBeam::P_Glow;

LightBeam::LightBeam(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), LightWidth(0), LightLength(0), Rotation(0)
    , texture(GFX::Game->idx_get(u"util/lightbeam")), color(Microsoft::Xna::Framework::Color(0.8f, 1.f, 1.f))
    , alpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->timer = Calc::NextFloat(Calc::Random, 1000.f);
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Depth(-9998);
    this->LightWidth = data->Width;
    this->LightLength = data->Height;
    this->Flag = data->Attr(u"flag", u"");
    this->Rotation = data->Float(u"rotation", 0.f) * 0.017453292f;
}

void LightBeam::Update()
{
    this->timer += Engine::get_DeltaTime();
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr && (System::String::IsNullOrEmpty(this->Flag) || level->Session->GetFlag(this->Flag)))
    {
        Microsoft::Xna::Framework::Vector2 value = Calc::AngleToVector(this->Rotation + 1.5707964f, 1.f);
        Microsoft::Xna::Framework::Vector2 value2 = Calc::ClosestPointOnLine(this->Position, this->Position + value * 10000.f, entity->get_Center());
        float target = System::Math::Min(1.f, System::Math::Max(0.f, (value2 - this->Position).Length() - 8.f) / (float)this->LightLength);
        if ((value2 - entity->get_Center()).Length() > (float)this->LightWidth / 2.f)
        {
            target = 1.f;
        }
        if (level->get_Transitioning())
        {
            target = 0.f;
        }
        this->alpha = Calc::Approach(this->alpha, target, Engine::get_DeltaTime() * 4.f);
    }
    if (this->alpha >= 0.5f && level->OnInterval(0.8f))
    {
        Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(this->Rotation + 1.5707964f, 1.f);
        Microsoft::Xna::Framework::Vector2 vector2 = this->Position - vector * 4.f;
        float scaleFactor = (float)(Calc::Random->Next(this->LightWidth - 4) + 2 - this->LightWidth / 2);
        vector2 += scaleFactor * Calc::Perpendicular(vector);
        level->Particles->Emit(LightBeam::P_Glow, vector2, this->Rotation + 1.5707964f);
    }
    Monocle::Entity::Update();
}

void LightBeam::Render()
{
    if (this->alpha > 0.f)
    {
        this->DrawTexture(0.f, (float)this->LightWidth, (float)(this->LightLength - 4) + (float)System::Math::Sin((double)(this->timer * 2.f)) * 4.f, 0.4f);
        for (int32_t i = 0; i < this->LightWidth; i += 4)
        {
            float num = this->timer + (float)i * 0.6f;
            float num2 = 4.f + (float)System::Math::Sin((double)(num * 0.5f + 1.2f)) * 4.f;
            float offset = (float)System::Math::Sin((double)((num + (float)(i * 32)) * 0.1f) + System::Math::Sin((double)(num * 0.05f + (float)i * 0.1f)) * 0.25) * ((float)this->LightWidth / 2.f - num2 / 2.f);
            float length = (float)this->LightLength + (float)System::Math::Sin((double)(num * 0.25f)) * 8.f;
            float a = 0.6f + (float)System::Math::Sin((double)(num + 0.8f)) * 0.3f;
            this->DrawTexture(offset, num2, length, a);
        }
    }
}

void LightBeam::DrawTexture(float offset, float width, float length, float a)
{
    float rotation = this->Rotation + 1.5707964f;
    if (width >= 1.f)
    {
        this->texture->Draw(this->Position + Calc::AngleToVector(this->Rotation, 1.f) * offset, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), this->color * a * this->alpha, Microsoft::Xna::Framework::Vector2(1.f / (float)this->texture->get_Width() * length, width), rotation);
    }
}

LightBeam::~LightBeam()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LightBeam::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::LightBeam::texture", this->texture);
    result.Add("Celeste::LightBeam::color", this->color);
}
#endif

} // namespace Celeste
