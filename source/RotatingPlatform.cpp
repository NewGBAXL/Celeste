#include "RotatingPlatform.h"

#include <system/scope_guard.h>

#include "Platform.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "LightOcclude.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1490828084u, ::Celeste::RotatingPlatform, ThisTypeBaseTypesInfo);

const float RotatingPlatform::RotateSpeed = 1.0471976f;

RotatingPlatform::RotatingPlatform(Microsoft::Xna::Framework::Vector2 position, int32_t width, Microsoft::Xna::Framework::Vector2 center, bool clockwise)
    : JumpThru(position, width, false), clockwise(false), length(0), currentAngle(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::JumpThru::get_Collider()->Position.X = (float)(-(float)width / 2);
    Celeste::JumpThru::get_Collider()->Position.Y = -Celeste::JumpThru::get_Height() / 2.f;
    this->center = center;
    this->clockwise = clockwise;
    this->length = (position - center).Length();
    this->currentAngle = Calc::Angle((position - center));
    this->SurfaceSoundIndex = 5;
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(0.2f));
}

void RotatingPlatform::Update()
{
    Celeste::Platform::Update();
    if (this->clockwise)
    {
        this->currentAngle -= 1.0471976f * Engine::get_DeltaTime();
    }
    else
    {
        this->currentAngle += 1.0471976f * Engine::get_DeltaTime();
    }
    this->currentAngle = Calc::WrapAngle(this->currentAngle);
    Celeste::Platform::MoveTo(this->center + Calc::AngleToVector(this->currentAngle, this->length));
}

void RotatingPlatform::Render()
{
    Monocle::Entity::Render();
    Draw::Rect(Celeste::JumpThru::get_Collider(), Microsoft::Xna::Framework::Color::get_White());
}

RotatingPlatform::~RotatingPlatform()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void RotatingPlatform::GetSharedMembers(System::Object::shared_members_type& result) const
{
    JumpThru::GetSharedMembers(result);
    
    result.Add("Celeste::RotatingPlatform::center", this->center);
}
#endif

} // namespace Celeste
