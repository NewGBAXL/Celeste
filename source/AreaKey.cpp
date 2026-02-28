#include "AreaKey.h"

#include <system/convert.h>
#include <system/collections/list.h>

#include "AreaData.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(3784949033u, ::Celeste::AreaKey, ThisTypeBaseTypesInfo);

AreaKey AreaKey::None = AreaKey(-1, Celeste::AreaMode::Normal);
AreaKey AreaKey::Default = AreaKey(0, Celeste::AreaMode::Normal);

int32_t AreaKey::get_ChapterIndex()
{
    if (AreaData::Areas->idx_get((*this).ID)->Interlude)
    {
        return -1;
    }
    int32_t num = 0;
    for (int32_t i = 0; i <= (*this).ID; i++)
    {
        if (!AreaData::Areas->idx_get(i)->Interlude)
        {
            num++;
        }
    }
    return num;
}

AreaKey::AreaKey(int32_t id, AreaMode mode /* = Celeste::AreaMode::Normal*/) : ID(0), Mode(((Celeste::AreaMode)0))
{
    (*this).ID = id;
    (*this).Mode = mode;
}

bool operator ==(AreaKey a, AreaKey b)
{
    return a.ID == b.ID && a.Mode == b.Mode;
}

bool operator !=(AreaKey a, AreaKey b)
{
    return a.ID != b.ID || a.Mode != b.Mode;
}

bool AreaKey::Equals(System::SharedPtr<System::Object> obj)
{
    return false;
}

int32_t AreaKey::GetHashCode() const
{
    return (int32_t)(static_cast<AreaMode>((*this).ID * 3 + static_cast<int32_t>((*this).Mode)));
}

System::String AreaKey::ToString_NonConst()
{
    System::String text = System::Convert::ToString((*this).ID);
    if ((*this).Mode == Celeste::AreaMode::BSide)
    {
        text += u"H";
    }
    else if ((*this).Mode == Celeste::AreaMode::CSide)
    {
        text += u"HH";
    }
    return text;
}

AreaKey::AreaKey() : ID(0), Mode(((Celeste::AreaMode)0))
{
}

System::String AreaKey::ToString() const
{
    using Type = typename std::remove_const<typename std::remove_reference<decltype(*this)>::type>::type;
    using TypePtr = typename std::add_pointer<Type>::type;
    return const_cast<TypePtr>(this)->ToString_NonConst();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AreaKey::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AreaKey::Mode", this->Mode);
}
#endif

} // namespace Celeste
