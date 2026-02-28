#pragma once

#include <system/object.h>
#include <system/math.h>
#include <system/details/pointer_collection_helpers.h>
#include <system/collections/dictionary.h>
#include <cstdint>

#include "Monocle/Engine.h"
#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Engine;
} // namespace Monocle

namespace Monocle {

// Token: 0x020000FE RID: 254
template<typename T>
class CounterSet : public Component
{
    typedef CounterSet<T> ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_TEMPLATE_CLASS(ThisType, ThisTypeBaseTypesInfo);
    
    template<typename FT0> friend class CounterSet;
    
public:

    CounterSet() : Component(true, false), timer(0)
    {
        this->counters = System::MakeObject<System::Collections::Generic::Dictionary<T, float>>();
    }
    
    float idx_get(T index)
    {
        float num;
        if (this->counters->TryGetValue(index, num))
        {
            return System::Math::Max(num - this->timer, 0.f);
        }
        return 0.f;
    }
    
    void idx_set(T index, float value)
    {
        this->counters->idx_set(index, this->timer + value);
    }
    
    bool Check(T index)
    {
        float num;
        return this->counters->TryGetValue(index, num) && num - this->timer > 0.f;
    }
    
    void Update() override
    {
        this->timer += Engine::get_DeltaTime();
    }
    
    void SetTemplateWeakPtr(uint32_t argument) override
    {
        switch (argument)
        {
            case 0:
                System::Details::CollectionHelpers::SetWeakPointer(0, counters);
                break;
                
        }
    }
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override
    {
        Component::GetSharedMembers(result);
        
        result.Add("Monocle::CounterSet::counters", this->counters);
    }
    #endif
    
    
    
private:

    System::SharedPtr<System::Collections::Generic::Dictionary<T, float>> counters;
    float timer;
    
};

} // namespace Monocle


