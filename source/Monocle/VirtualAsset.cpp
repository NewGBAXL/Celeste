#include "Monocle/VirtualAsset.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3909751518u, ::Monocle::VirtualAsset, ThisTypeBaseTypesInfo);

System::String VirtualAsset::get_Name()
{
    return pr_Name;
}

void VirtualAsset::set_Name(System::String value)
{
    pr_Name = value;
}

int32_t VirtualAsset::get_Width()
{
    return pr_Width;
}

void VirtualAsset::set_Width(int32_t value)
{
    pr_Width = value;
}

int32_t VirtualAsset::get_Height()
{
    return pr_Height;
}

void VirtualAsset::set_Height(int32_t value)
{
    pr_Height = value;
}

void VirtualAsset::Unload()
{
}

void VirtualAsset::Reload()
{
}

void VirtualAsset::Dispose()
{
}

VirtualAsset::VirtualAsset() : pr_Width(0), pr_Height(0)
{
}

} // namespace Monocle
