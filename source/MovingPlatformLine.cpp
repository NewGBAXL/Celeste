#include "MovingPlatformLine.h"

#include <system/scope_guard.h>
#include <cstdint>

#include "Monocle/Scene.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3065426846u, ::Celeste::MovingPlatformLine, ThisTypeBaseTypesInfo);

MovingPlatformLine::MovingPlatformLine(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 end)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    Monocle::Entity::set_Depth(9001);
    this->end = end;
}

void MovingPlatformLine::Added(System::SharedPtr<Monocle::Scene> scene)
{
    if ((System::AsCast<Celeste::Level>(scene))->Session->Area->ID == 4)
    {
        this->lineEdgeColor = Calc::HexToColor(u"a4464a");
        this->lineInnerColor = Calc::HexToColor(u"86354e");
    }
    else
    {
        this->lineEdgeColor = Calc::HexToColor(u"2a1923");
        this->lineInnerColor = Calc::HexToColor(u"160b12");
    }
    Monocle::Entity::Added(scene);
}

void MovingPlatformLine::Render()
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((this->end - this->Position));
    Microsoft::Xna::Framework::Vector2 value(-vector.Y, vector.X);
    Draw::Line(this->Position - vector - value, this->end + vector - value, this->lineEdgeColor);
    Draw::Line(this->Position - vector, this->end + vector, this->lineEdgeColor);
    Draw::Line(this->Position - vector + value, this->end + vector + value, this->lineEdgeColor);
    Draw::Line(this->Position, this->end, this->lineInnerColor);
}

MovingPlatformLine::~MovingPlatformLine()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MovingPlatformLine::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::MovingPlatformLine::lineEdgeColor", this->lineEdgeColor);
    result.Add("Celeste::MovingPlatformLine::lineInnerColor", this->lineInnerColor);
    result.Add("Celeste::MovingPlatformLine::end", this->end);
}
#endif

} // namespace Celeste
