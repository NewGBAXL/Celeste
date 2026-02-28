#include "Monocle/Command.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(805872050u, ::Monocle::Command, ThisTypeBaseTypesInfo);

Command::Command(System::String name, System::String help)
{
    this->Name = name;
    this->Help = help;
}

} // namespace Monocle
