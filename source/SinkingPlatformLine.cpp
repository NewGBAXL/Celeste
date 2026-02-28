#include "SinkingPlatformLine.h"

#include <system/scope_guard.h>

#include "Monocle/Scene.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2522383565u, ::Celeste::SinkingPlatformLine, ThisTypeBaseTypesInfo);

SinkingPlatformLine::SinkingPlatformLine(Microsoft::Xna::Framework::Vector2 position) : height(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->lineEdgeColor = Calc::HexToColor(u"2a1923");
    this->lineInnerColor = Calc::HexToColor(u"160b12");
    
    this->Position = position;
    Monocle::Entity::set_Depth(9001);
}

void SinkingPlatformLine::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->height = (float)Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds().Height - (Monocle::Entity::get_Y() - (float)Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->get_Bounds().Y);
}

void SinkingPlatformLine::Render()
{
    Draw::Rect(Monocle::Entity::get_X() - 1.f, Monocle::Entity::get_Y(), 3.f, this->height, this->lineEdgeColor);
    Draw::Rect(Monocle::Entity::get_X(), Monocle::Entity::get_Y() + 1.f, 1.f, this->height, this->lineInnerColor);
}

SinkingPlatformLine::~SinkingPlatformLine()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SinkingPlatformLine::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SinkingPlatformLine::lineEdgeColor", this->lineEdgeColor);
    result.Add("Celeste::SinkingPlatformLine::lineInnerColor", this->lineInnerColor);
}
#endif

} // namespace Celeste
