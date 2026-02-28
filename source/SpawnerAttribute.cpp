#include "SpawnerAttribute.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(1215453117u, ::Celeste::SpawnerAttribute, ThisTypeBaseTypesInfo);

SpawnerAttribute::SpawnerAttribute(System::String name /* = nullptr*/)
{
    this->Name = name;
}

} // namespace Celeste
