#include "EntityID.h"

#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/array.h>

namespace Celeste {

RTTI_INFO_IMPL_HASH(1591139815u, ::Celeste::EntityID, ThisTypeBaseTypesInfo);

EntityID EntityID::None = EntityID(u"null", -1);

System::String EntityID::get_Key()
{
    return (*this).Level + u":" + (*this).ID;
}

void EntityID::set_Key(System::String value)
{
    System::ArrayPtr<System::String> array = value.Split(System::MakeArray<char16_t>({u':'}));
    (*this).Level = array[0];
    (*this).ID = System::Int32::Parse(array[1]);
}

EntityID::EntityID(System::String level, int32_t entityID) : ID(0)
{
    (*this).Level = level;
    (*this).ID = entityID;
}

System::String EntityID::ToString_NonConst()
{
    return (*this).get_Key();
}

int32_t EntityID::GetHashCode() const
{
    return System::ObjectExt::GetHashCode((*this).Level) ^ (*this).ID;
}

EntityID::EntityID() : ID(0)
{
}

System::String EntityID::ToString() const
{
    using Type = typename std::remove_const<typename std::remove_reference<decltype(*this)>::type>::type;
    using TypePtr = typename std::add_pointer<Type>::type;
    return const_cast<TypePtr>(this)->ToString_NonConst();
}

} // namespace Celeste
