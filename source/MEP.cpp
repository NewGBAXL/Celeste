#include "MEP.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(578042511u, ::Celeste::MEP, ThisTypeBaseTypesInfo);

MEP::MEP() : Value(0)
{
}

MEP::MEP(System::String key, float value) : Value(0)
{
    this->Key = key;
    this->Value = value;
}

} // namespace Celeste
