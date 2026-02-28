#include "Monocle/Binding.h"

#include <system/object_ext.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "Monocle/MInput.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2045964300u, ::Monocle::Binding, ThisTypeBaseTypesInfo);

bool Binding::get_HasInput()
{
    return this->Keyboard->get_Count() > 0 || this->Controller->get_Count() > 0;
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
bool Binding::Add(const System::ArrayPtr<Microsoft::Xna::Framework::Input::Keys>& keys)
{
    bool result = false;
    
    {
        for (Microsoft::Xna::Framework::Input::Keys keys2 : keys)
        {
            if (!this->Keyboard->Contains(keys2))
            {
                {
                    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Binding>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Binding>>::Enumerator>(this->ExclusiveFrom->GetEnumerator());
                    // Clearing resources under 'using' statement
                    System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                    // ------------------------------------------
                    
                    try
                    {
                        while (enumerator->MoveNext())
                        {
                            if (enumerator->get_Current()->Needs(keys2))
                            {
                                goto IL_61;
                            }
                        }
                    }
                    catch(...)
                    {
                        __dispose_guard_0.SetCurrentException(std::current_exception());
                    }
                }
                this->Keyboard->Add(keys2);
                result = true;
            }
            IL_61:
             ;
        }
        
    }
    return result;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
bool Binding::Add(const System::ArrayPtr<Microsoft::Xna::Framework::Input::Buttons>& buttons)
{
    bool result = false;
    
    {
        for (Microsoft::Xna::Framework::Input::Buttons buttons2 : buttons)
        {
            if (!this->Controller->Contains(buttons2))
            {
                {
                    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Binding>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Binding>>::Enumerator>(this->ExclusiveFrom->GetEnumerator());
                    // Clearing resources under 'using' statement
                    System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                    // ------------------------------------------
                    
                    try
                    {
                        while (enumerator->MoveNext())
                        {
                            if (enumerator->get_Current()->Needs(buttons2))
                            {
                                goto IL_61;
                            }
                        }
                    }
                    catch(...)
                    {
                        __dispose_guard_0.SetCurrentException(std::current_exception());
                    }
                }
                this->Controller->Add(buttons2);
                result = true;
            }
            IL_61:
             ;
        }
        
    }
    return result;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

bool Binding::Needs(Microsoft::Xna::Framework::Input::Buttons button)
{
    if (!this->Controller->Contains(button))
    {
        return false;
    }
    if (this->Controller->get_Count() <= 1)
    {
        return true;
    }
    if (!this->IsExclusive(button))
    {
        return false;
    }
    
    {
        auto buttons_enumerator = (this->Controller)->GetEnumerator();
        while (buttons_enumerator->MoveNext())
        {
            auto&& buttons = buttons_enumerator->get_Current();
            
            if (buttons != button && this->IsExclusive(buttons))
            {
                return false;
            }
        }
    }
    return true;
}

bool Binding::Needs(Microsoft::Xna::Framework::Input::Keys key)
{
    if (!this->Keyboard->Contains(key))
    {
        return false;
    }
    if (this->Keyboard->get_Count() <= 1)
    {
        return true;
    }
    if (!this->IsExclusive(key))
    {
        return false;
    }
    
    {
        auto keys_enumerator = (this->Keyboard)->GetEnumerator();
        while (keys_enumerator->MoveNext())
        {
            auto&& keys = keys_enumerator->get_Current();
            
            if (keys != key && this->IsExclusive(keys))
            {
                return false;
            }
        }
    }
    return true;
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
bool Binding::IsExclusive(Microsoft::Xna::Framework::Input::Buttons button)
{
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Binding>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Binding>>::Enumerator>(this->ExclusiveFrom->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (enumerator->get_Current()->Controller->Contains(button))
                {
                    return false;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return true;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
bool Binding::IsExclusive(Microsoft::Xna::Framework::Input::Keys key)
{
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Binding>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Binding>>::Enumerator>(this->ExclusiveFrom->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (enumerator->get_Current()->Keyboard->Contains(key))
                {
                    return false;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return true;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

bool Binding::ClearKeyboard()
{
    if (this->ExclusiveFrom->get_Count() > 0)
    {
        if (this->Keyboard->get_Count() <= 1)
        {
            return false;
        }
        int32_t index = 0;
        for (int32_t i = 1; i < this->Keyboard->get_Count(); i++)
        {
            if (this->IsExclusive(this->Keyboard->idx_get(i)))
            {
                index = i;
            }
        }
        Microsoft::Xna::Framework::Input::Keys item = this->Keyboard->idx_get(index);
        this->Keyboard->Clear();
        this->Keyboard->Add(item);
    }
    else
    {
        this->Keyboard->Clear();
    }
    return true;
}

bool Binding::ClearGamepad()
{
    if (this->ExclusiveFrom->get_Count() > 0)
    {
        if (this->Controller->get_Count() <= 1)
        {
            return false;
        }
        int32_t index = 0;
        for (int32_t i = 1; i < this->Controller->get_Count(); i++)
        {
            if (this->IsExclusive(this->Controller->idx_get(i)))
            {
                index = i;
            }
        }
        Microsoft::Xna::Framework::Input::Buttons item = this->Controller->idx_get(index);
        this->Controller->Clear();
        this->Controller->Add(item);
    }
    else
    {
        this->Controller->Clear();
    }
    return true;
}

float Binding::Axis(int32_t gamepadIndex, float threshold)
{
    
    {
        auto key_enumerator = (this->Keyboard)->GetEnumerator();
        while (key_enumerator->MoveNext())
        {
            auto&& key = key_enumerator->get_Current();
            
            if (MInput::get_Keyboard()->Check(key))
            {
                return 1.f;
            }
        }
    }
    
    {
        auto button_enumerator = (this->Controller)->GetEnumerator();
        while (button_enumerator->MoveNext())
        {
            auto&& button = button_enumerator->get_Current();
            
            float num = MInput::get_GamePads()[gamepadIndex]->Axis(button, threshold);
            if (num != 0.f)
            {
                return num;
            }
        }
    }
    return 0.f;
}

bool Binding::Check(int32_t gamepadIndex, float threshold)
{
    for (int32_t i = 0; i < this->Keyboard->get_Count(); i++)
    {
        if (MInput::get_Keyboard()->Check(this->Keyboard->idx_get(i)))
        {
            return true;
        }
    }
    for (int32_t j = 0; j < this->Controller->get_Count(); j++)
    {
        if (MInput::get_GamePads()[gamepadIndex]->Check(this->Controller->idx_get(j), threshold))
        {
            return true;
        }
    }
    return false;
}

bool Binding::Pressed(int32_t gamepadIndex, float threshold)
{
    for (int32_t i = 0; i < this->Keyboard->get_Count(); i++)
    {
        if (MInput::get_Keyboard()->Pressed(this->Keyboard->idx_get(i)))
        {
            return true;
        }
    }
    for (int32_t j = 0; j < this->Controller->get_Count(); j++)
    {
        if (MInput::get_GamePads()[gamepadIndex]->Pressed(this->Controller->idx_get(j), threshold))
        {
            return true;
        }
    }
    return false;
}

bool Binding::Released(int32_t gamepadIndex, float threshold)
{
    for (int32_t i = 0; i < this->Keyboard->get_Count(); i++)
    {
        if (MInput::get_Keyboard()->Released(this->Keyboard->idx_get(i)))
        {
            return true;
        }
    }
    for (int32_t j = 0; j < this->Controller->get_Count(); j++)
    {
        if (MInput::get_GamePads()[gamepadIndex]->Released(this->Controller->idx_get(j), threshold))
        {
            return true;
        }
    }
    return false;
}

void Binding::SetExclusive(const System::ArrayPtr<System::SharedPtr<Binding>>& list)
{
    for (int32_t i = 0; i < list->get_Length(); i++)
    {
        list[i]->ExclusiveFrom->Clear();
    }
    
    {
        for (System::SharedPtr<Binding> binding : list)
        {
            for (System::SharedPtr<Binding> binding2 : list)
            {
                if (binding != binding2)
                {
                    binding->ExclusiveFrom->Add(binding2);
                    binding2->ExclusiveFrom->Add(binding);
                }
            }
            
        }
        
    }
}

Binding::Binding()
    : Keyboard(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Keys>>())
    , Controller(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Input::Buttons>>())
    , ExclusiveFrom(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Binding>>>())
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Binding::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Binding::Keyboard", this->Keyboard);
    result.Add("Monocle::Binding::Controller", this->Controller);
    result.Add("Monocle::Binding::ExclusiveFrom", this->ExclusiveFrom);
}
#endif

} // namespace Monocle
