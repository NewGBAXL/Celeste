#include "ClutterBlockBase.h"

#include <system/scope_guard.h>
#include <system/object.h>

#include "Monocle/Entity.h"
#include "Monocle/Draw.h"
#include "LightOcclude.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4066150606u, ::Celeste::ClutterBlockBase, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Color ClutterBlockBase::enabledColor = Microsoft::Xna::Framework::Color::get_Black() * 0.7f;
Microsoft::Xna::Framework::Color ClutterBlockBase::disabledColor = Microsoft::Xna::Framework::Color::get_Black() * 0.3f;

ClutterBlockBase::ClutterBlockBase(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height, bool enabled, ClutterBlock::Colors blockColor)
    : Solid(position, (float)width, (float)height, true), BlockColor(((Celeste::ClutterBlock::Colors)0))
    , enabled(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->EnableAssistModeChecks = false;
    this->BlockColor = blockColor;
    Celeste::Solid::set_Depth(8999);
    this->enabled = enabled;
    this->color = (enabled ? ClutterBlockBase::enabledColor : ClutterBlockBase::disabledColor);
    if (enabled)
    {
        Monocle::Entity::Add(this->occluder = System::MakeObject<LightOcclude>(1.f));
    }
    else
    {
        this->Collidable = false;
    }
    if (blockColor == Celeste::ClutterBlock::Colors::Green)
    {
        this->SurfaceSoundIndex = 19;
        return;
    }
    if (blockColor == Celeste::ClutterBlock::Colors::Red)
    {
        this->SurfaceSoundIndex = 17;
        return;
    }
    if (blockColor == Celeste::ClutterBlock::Colors::Yellow)
    {
        this->SurfaceSoundIndex = 18;
    }
}

void ClutterBlockBase::Deactivate()
{
    this->Collidable = false;
    this->color = ClutterBlockBase::disabledColor;
    this->enabled = false;
    if (this->occluder != nullptr)
    {
        Monocle::Entity::Remove(this->occluder);
        this->occluder.reset();
    }
}

void ClutterBlockBase::Render()
{
    Draw::Rect(Celeste::Solid::get_X(), Celeste::Solid::get_Y(), Celeste::Solid::get_Width(), Celeste::Solid::get_Height() + (float)(this->enabled ? 2 : 0), this->color);
}

ClutterBlockBase::~ClutterBlockBase()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ClutterBlockBase::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::ClutterBlockBase::BlockColor", this->BlockColor);
    result.Add("Celeste::ClutterBlockBase::color", this->color);
    result.Add("Celeste::ClutterBlockBase::occluder", this->occluder);
}
#endif

} // namespace Celeste
