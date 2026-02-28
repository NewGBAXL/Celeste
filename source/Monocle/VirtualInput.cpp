#include "Monocle/VirtualInput.h"

#include <system/scope_guard.h>
#include <system/collections/list.h>

#include "Monocle/MInput.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(509660312u, ::Monocle::VirtualInput, ThisTypeBaseTypesInfo);

VirtualInput::VirtualInput()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    MInput::VirtualInputs->Add(System::MakeSharedPtr(this));
}

void VirtualInput::Deregister()
{
    MInput::VirtualInputs->Remove(System::MakeSharedPtr(this));
}

VirtualInput::~VirtualInput()
{
}

} // namespace Monocle
