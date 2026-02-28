#include "Oui.h"

#include <system/scope_guard.h>
#include <system/object.h>

#include "Tags.h"
#include "Monocle/BitTag.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(597714298u, ::Celeste::Oui, ThisTypeBaseTypesInfo);

System::SharedPtr<Celeste::Overworld> Oui::get_Overworld()
{
    return Monocle::Entity::SceneAs<System::SharedPtr<Celeste::Overworld> >();
}

bool Oui::get_Selected()
{
    return this->get_Overworld() != nullptr && this->get_Overworld()->Current == this;
}

Oui::Oui() : Focused(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::AddTag(BitTag::to_Int32(Tags::HUD));
}

bool Oui::IsStart(System::SharedPtr<Celeste::Overworld> overworld, Celeste::Overworld::StartMode start)
{
    return false;
}

Oui::~Oui()
{
}

} // namespace Celeste
