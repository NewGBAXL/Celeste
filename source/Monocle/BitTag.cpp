#include "Monocle/BitTag.h"

#include <system/string_comparer.h>
#include <system/scope_guard.h>
#include <system/collections/dictionary.h>

namespace Monocle {

RTTI_INFO_IMPL_HASH(2480783750u, ::Monocle::BitTag, ThisTypeBaseTypesInfo);

int32_t BitTag::TotalTags = 0;
System::ArrayPtr<System::SharedPtr<BitTag>> BitTag::byID;
System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<BitTag>>> BitTag::byName = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<BitTag>>>(System::StringComparer::get_OrdinalIgnoreCase());

BitTag::__StaticConstructor__ BitTag::s_constructor__;

System::SharedPtr<BitTag> BitTag::Get(System::String name)
{
    return BitTag::byName->idx_get(name);
}

BitTag::BitTag(System::String name) : ID(0), Value(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->ID = BitTag::TotalTags;
    this->Value = static_cast<int32_t>(1 << BitTag::TotalTags);
    this->Name = name;
    BitTag::byID[this->ID] = System::MakeSharedPtr(this);
    BitTag::byName->idx_set(name, System::MakeSharedPtr(this));
    BitTag::TotalTags++;
}

int32_t BitTag::to_Int32(System::SharedPtr<BitTag> tag)
{
    return tag->Value;
}

BitTag::__StaticConstructor__::__StaticConstructor__()
{
    byID = System::MakeArray<System::SharedPtr<Monocle::BitTag>>(32);
}

BitTag::~BitTag()
{
}

} // namespace Monocle
