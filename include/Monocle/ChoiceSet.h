#pragma once

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/exceptions.h>
#include <system/details/pointer_collection_helpers.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>
#include <system/array.h>
#include <cstdint>

#include "Monocle/Calc.h"

namespace Monocle {

// Token: 0x02000125 RID: 293
template<typename T>
class ChoiceSet : public System::Object
{
    typedef ChoiceSet<T> ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_TEMPLATE_CLASS(ThisType, ThisTypeBaseTypesInfo);
    
    template<typename FT0> friend class ChoiceSet;
    
private:

    class Choice : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Choice ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_TEMPLATE_CLASS(ThisType, ThisTypeBaseTypesInfo);
        
        template<typename FT0> friend class ChoiceSet;
        
    public:
    
        T Data;
        int32_t Weight;
        
        Choice(T data, int32_t weight) : Data(T()), Weight(0)
        {
            (*this).Data = data;
            (*this).Weight = weight;
        }
        
        Choice() : Data(T()), Weight(0)
        {
        }
        
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override
        {
            System::Object::GetSharedMembers(result);
            
            result.Add("Monocle::ChoiceSet::Choice::Data", this->Data);
        }
        #endif
        
        
        
    };
    
    
public:

    int32_t get_TotalWeight()
    {
        return pr_TotalWeight;
    }
    
    ChoiceSet() : pr_TotalWeight(0)
    {
        //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
        System::Details::ThisProtector __local_self_ref(this);
        //---------------------------------------------------------Self Reference
        
        this->choices = System::MakeObject<System::Collections::Generic::Dictionary<T, int32_t>>();
        this->set_TotalWeight(0);
    }
    
    void Set(T choice, int32_t weight)
    {
        int32_t num = 0;
        this->choices->TryGetValue(choice, num);
        System::setter_sub_wrap(static_cast<ChoiceSet<T>*>(this), &ChoiceSet<T>::get_TotalWeight, &ChoiceSet<T>::set_TotalWeight, num);
        if (weight <= 0)
        {
            if (this->choices->ContainsKey(choice))
            {
                this->choices->Remove(choice);
                return;
            }
        }
        else
        {
            System::setter_add_wrap(static_cast<ChoiceSet<T>*>(this), &ChoiceSet<T>::get_TotalWeight, &ChoiceSet<T>::set_TotalWeight, weight);
            this->choices->idx_set(choice, weight);
        }
    }
    
    int32_t idx_get(T choice)
    {
        int32_t result = 0;
        this->choices->TryGetValue(choice, result);
        return result;
    }
    
    void idx_set(T choice, int32_t value)
    {
        this->Set(choice, value);
    }
    
    void Set(T choice, float chance)
    {
        int32_t num = 0;
        this->choices->TryGetValue(choice, num);
        System::setter_sub_wrap(static_cast<ChoiceSet<T>*>(this), &ChoiceSet<T>::get_TotalWeight, &ChoiceSet<T>::set_TotalWeight, num);
        int32_t num2 = (int32_t)System::Math::Round((double)((float)this->get_TotalWeight() / (1.f - chance)));
        if (num2 <= 0 && chance > 0.f)
        {
            num2 = 1;
        }
        if (num2 <= 0)
        {
            if (this->choices->ContainsKey(choice))
            {
                this->choices->Remove(choice);
                return;
            }
        }
        else
        {
            System::setter_add_wrap(static_cast<ChoiceSet<T>*>(this), &ChoiceSet<T>::get_TotalWeight, &ChoiceSet<T>::set_TotalWeight, num2);
            this->choices->idx_set(choice, num2);
        }
    }
    
    void SetMany(float totalChance, const System::ArrayPtr<T>& choices)
    {
        if (choices->get_Length() != 0)
        {
            float num = totalChance / (float)choices->get_Length();
            int32_t num2 = 0;
            
            {
                for (T key : choices)
                {
                    int32_t num3 = 0;
                    this->choices->TryGetValue(key, num3);
                    num2 += num3;
                }
                
            }
            System::setter_sub_wrap(static_cast<ChoiceSet<T>*>(this), &ChoiceSet<T>::get_TotalWeight, &ChoiceSet<T>::set_TotalWeight, num2);
            int32_t num4 = (int32_t)System::Math::Round((double)((float)this->get_TotalWeight() / (1.f - totalChance) / (float)choices->get_Length()));
            if (num4 <= 0 && totalChance > 0.f)
            {
                num4 = 1;
            }
            if (num4 <= 0)
            {
                
                {
                    for (T key2 : choices)
                    {
                        if (this->choices->ContainsKey(key2))
                        {
                            this->choices->Remove(key2);
                        }
                    }
                    
                }
                return;
            }
            System::setter_add_wrap(static_cast<ChoiceSet<T>*>(this), &ChoiceSet<T>::get_TotalWeight, &ChoiceSet<T>::set_TotalWeight, num4 * choices->get_Length());
            
            {
                for (T key3 : choices)
                {
                    this->choices->idx_set(key3, num4);
                }
                
            }
        }
    }
    
    T Get(System::SharedPtr<System::Random> random)
    {
        int32_t num = random->Next(this->get_TotalWeight());
        
        {
            auto keyValuePair_enumerator = (this->choices)->GetEnumerator();
            while (keyValuePair_enumerator->MoveNext())
            {
                auto&& keyValuePair = keyValuePair_enumerator->get_Current();
                
                if (num < keyValuePair.get_Value())
                {
                    return keyValuePair.get_Key();
                }
                num -= keyValuePair.get_Value();
            }
        }
        throw System::Exception(u"Random choice error!");
    }
    
    T Get()
    {
        return this->Get(Calc::Random);
    }
    
    void SetTemplateWeakPtr(uint32_t argument) override
    {
        switch (argument)
        {
            case 0:
                System::Details::CollectionHelpers::SetWeakPointer(0, choices);
                break;
                
        }
    }
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override
    {
        System::Object::GetSharedMembers(result);
        
        result.Add("Monocle::ChoiceSet::choices", this->choices);
    }
    #endif
    
    
    
private:

    int32_t pr_TotalWeight;
    
    void set_TotalWeight(int32_t value)
    {
        pr_TotalWeight = value;
    }
    
    System::SharedPtr<System::Collections::Generic::Dictionary<T, int32_t>> choices;
    
};

} // namespace Monocle


