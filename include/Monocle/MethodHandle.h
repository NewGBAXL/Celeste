#pragma once

#include <system/scope_guard.h>
#include <system/reflection/method_info.h>
#include <system/reflection/binding_flags.h>
#include <system/details/pointer_collection_helpers.h>
#include <system/constraints.h>

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Monocle {

// Token: 0x0200012C RID: 300
template<typename T>
class MethodHandle : public System::Object
{
    typedef Entity BaseT_Entity;
    assert_is_base_of(BaseT_Entity, T);
    
    typedef MethodHandle<T> ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_TEMPLATE_CLASS(ThisType, ThisTypeBaseTypesInfo);
    
    template<typename FT0> friend class MethodHandle;
    
public:

    MethodHandle(System::String methodName)
    {
        //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
        System::Details::ThisProtector __local_self_ref(this);
        //---------------------------------------------------------Self Reference
        
        this->info = System::ObjectExt::GetType<T>().GetMethod(methodName, System::Reflection::BindingFlags::Public | System::Reflection::BindingFlags::NonPublic);
    }
    
    void Call(T instance)
    {
        this->info->Invoke(instance, nullptr);
    }
    
    void SetTemplateWeakPtr(uint32_t argument) override
    {
        switch (argument)
        {
            case 0:
                break;
                
        }
    }
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override
    {
        System::Object::GetSharedMembers(result);
        
        result.Add("Monocle::MethodHandle::info", this->info);
    }
    #endif
    
    
    
private:

    System::SharedPtr<System::Reflection::MethodInfo> info;
    
};

} // namespace Monocle


