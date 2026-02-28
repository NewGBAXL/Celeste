#include "FMOD/HandleBase.h"

#include <system/object_ext.h>

namespace FMOD {

RTTI_INFO_IMPL_HASH(3574687381u, ::FMOD::HandleBase, ThisTypeBaseTypesInfo);

HandleBase::HandleBase(IntPtr newPtr) : rawPtr(IntPtrZero)
{
    this->rawPtr = newPtr;
}

bool HandleBase::isValid()
{
    return this->rawPtr != IntPtrZero;
}

IntPtr HandleBase::getRaw()
{
    return this->rawPtr;
}

bool HandleBase::Equals(System::SharedPtr<System::Object> obj)
{
    return this->Equals(System::AsCast<FMOD::HandleBase>(obj));
}

bool HandleBase::Equals(System::SharedPtr<HandleBase> p)
{
    return p != nullptr && this->rawPtr == p->rawPtr;
}

int32_t HandleBase::GetHashCode() const
{
    return static_cast<int32_t>(this->rawPtr);
}

bool operator ==(System::SharedPtr<HandleBase> a, System::SharedPtr<HandleBase> b)
{
    return a == b || (a != nullptr && b != nullptr && a->rawPtr == b->rawPtr);
}

bool operator !=(System::SharedPtr<HandleBase> a, System::SharedPtr<HandleBase> b)
{
    return !(a == b);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void HandleBase::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::HandleBase::rawPtr", this->rawPtr);
}
#endif

} // namespace FMOD
