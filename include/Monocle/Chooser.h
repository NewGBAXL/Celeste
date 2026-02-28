#pragma once

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/math.h>
#include <system/iconvertible.h>
#include <system/globalization/culture_info.h>
#include <system/exceptions.h>
#include <system/details/pointer_collection_helpers.h>
#include <system/default.h>
#include <system/convert.h>
#include <system/collections/list.h>
#include <system/array.h>
#include <cstdint>

#include "Monocle/Calc.h"

namespace Monocle {

// Token: 0x02000126 RID: 294
template<typename T>
class Chooser : public System::Object
{
    typedef Chooser<T> ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_TEMPLATE_CLASS(ThisType, ThisTypeBaseTypesInfo);
    
    template<typename FT0> friend class Chooser;
    
private:

    class Choice : public System::Object
    {
        typedef Choice ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_TEMPLATE_CLASS(ThisType, ThisTypeBaseTypesInfo);
        
        template<typename FT0> friend class Chooser;
        
    public:
    
        T Value;
        float Weight;
        
        Choice(T value, float weight) : Value(T()), Weight(0)
        {
            this->Value = value;
            this->Weight = weight;
        }
        
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override
        {
            System::Object::GetSharedMembers(result);
            
            result.Add("Monocle::Chooser::Choice::Value", this->Value);
        }
        #endif
        
        
        
    };
    
    
public:

    int32_t get_Count()
    {
        return this->choices->get_Count();
    }
    
    float get_TotalWeight()
    {
        return pr_TotalWeight;
    }
    
    bool get_CanChoose()
    {
        return this->get_TotalWeight() > 0.f;
    }
    
    Chooser() : pr_TotalWeight(0)
    {
        this->choices = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Choice>>>();
    }
    
    Chooser(T firstChoice, float weight) : Chooser()
    {
        //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
        System::Details::ThisProtector __local_self_ref(this);
        //---------------------------------------------------------Self Reference
        
        this->Add(firstChoice, weight);
    }
    
    Chooser(const System::ArrayPtr<T>& choices) : Chooser()
    {
        //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
        System::Details::ThisProtector __local_self_ref(this);
        //---------------------------------------------------------Self Reference
        
        for (T choice : choices)
        {
            this->Add(choice, 1.f);
        }
        
    }
    
    T idx_get(int32_t index)
    {
        if (index < 0 || index >= this->get_Count())
        {
            throw System::IndexOutOfRangeException();
        }
        return this->choices->idx_get(index)->Value;
    }
    
    void idx_set(int32_t index, T value)
    {
        if (index < 0 || index >= this->get_Count())
        {
            throw System::IndexOutOfRangeException();
        }
        this->choices->idx_get(index)->Value = value;
    }
    
    System::SharedPtr<Chooser<T>> Add(T choice, float weight)
    {
        weight = System::Math::Max(weight, 0.f);
        this->choices->Add(System::MakeObject<Choice>(choice, weight));
        System::setter_add_wrap(static_cast<Chooser<T>*>(this), &Chooser<T>::get_TotalWeight, &Chooser<T>::set_TotalWeight, weight);
        return System::MakeSharedPtr(this);
    }
    
    T Choose()
    {
        if (this->get_TotalWeight() <= 0.f)
        {
            return System::Default<T>();
        }
        if (this->choices->get_Count() == 1)
        {
            return this->choices->idx_get(0)->Value;
        }
        double num = Calc::Random->NextDouble() * (double)this->get_TotalWeight();
        float num2 = 0.f;
        for (int32_t i = 0; i < this->choices->get_Count() - 1; i++)
        {
            num2 += this->choices->idx_get(i)->Weight;
            if (num < (double)num2)
            {
                return this->choices->idx_get(i)->Value;
            }
        }
        return this->choices->idx_get(this->choices->get_Count() - 1)->Value;
    }
    
    template <typename TT>
    static System::SharedPtr<Chooser<TT>> FromString(System::String data)
    {
        typedef System::IConvertible BaseT_IConvertible;
        assert_is_base_of(BaseT_IConvertible, TT);
        
        System::SharedPtr<Chooser<TT>> chooser = System::MakeObject<Chooser<TT>>();
        System::ArrayPtr<System::String> array = data.Split(System::MakeArray<char16_t>({u','}));
        if (array->get_Length() == 1 && array[0].IndexOf(u':') == -1)
        {
            chooser->Add(System::ExplicitCast<TT>((System::ExplicitCast<System::Object>(System::Convert::ChangeType(System::ExplicitCast<System::Object>(array[0]), System::ObjectExt::GetType<TT>())))), 1.f);
            return chooser;
        }
        
        {
            for (System::String text : array)
            {
                if (text.IndexOf(u':') == -1)
                {
                    chooser->Add(System::ExplicitCast<TT>((System::ExplicitCast<System::Object>(System::Convert::ChangeType(System::ExplicitCast<System::Object>(text), System::ObjectExt::GetType<TT>())))), 1.f);
                }
                else
                {
                    System::ArrayPtr<System::String> array3 = text.Split(System::MakeArray<char16_t>({u':'}));
                    System::String value = array3[0].Trim();
                    System::String value2 = array3[1].Trim();
                    chooser->Add(System::ExplicitCast<TT>((System::ExplicitCast<System::Object>(System::Convert::ChangeType(System::ExplicitCast<System::Object>(value), System::ObjectExt::GetType<TT>())))), System::Convert::ToSingle(value2, System::Globalization::CultureInfo::get_InvariantCulture()));
                }
            }
            
        }
        return chooser;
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

    virtual ~Chooser()
    {
    }
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override
    {
        System::Object::GetSharedMembers(result);
        
        result.Add("Monocle::Chooser::choices", this->choices);
    }
    #endif
    
    
    
private:

    float pr_TotalWeight;
    
    void set_TotalWeight(float value)
    {
        pr_TotalWeight = value;
    }
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Choice>>> choices;
    
};

} // namespace Monocle


