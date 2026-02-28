#include "Monocle/CheatListener.h"

#include <system/tuple.h>
#include <system/convert.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(762932622u, ::Monocle::CheatListener, ThisTypeBaseTypesInfo);

CheatListener::CheatListener() : Logging(false), maxInput(0)
{
    this->Visible = false;
    this->CurrentInput = u"";
    this->inputs = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Tuple<char16_t, System::Func<bool>>>>>();
    this->cheats = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Tuple<System::String, System::Action<>>>>>();
}

void CheatListener::Update()
{
    bool flag = false;
    
    {
        auto tuple_enumerator = (this->inputs)->GetEnumerator();
        while (tuple_enumerator->MoveNext())
        {
            auto&& tuple = tuple_enumerator->get_Current();
            
            if (tuple->get_Item<1>()())
            {
                this->CurrentInput += System::Convert::ToString(tuple->get_Item<0>());
                flag = true;
            }
        }
    }
    if (flag)
    {
        if (this->CurrentInput.get_Length() > this->maxInput)
        {
            this->CurrentInput = this->CurrentInput.Substring(this->CurrentInput.get_Length() - this->maxInput);
        }
        if (this->Logging)
        {
            Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(this->CurrentInput)}));
        }
        
        {
            auto tuple2_enumerator = (this->cheats)->GetEnumerator();
            while (tuple2_enumerator->MoveNext())
            {
                auto&& tuple2 = tuple2_enumerator->get_Current();
                
                if (this->CurrentInput.Contains(tuple2->get_Item<0>()))
                {
                    this->CurrentInput = u"";
                    if (tuple2->get_Item<1>() != nullptr)
                    {
                        tuple2->get_Item<1>()();
                    }
                    this->cheats->Remove(tuple2);
                    if (this->Logging)
                    {
                        Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::String(u"Cheat Activated: ") + tuple2->get_Item<0>())}));
                        break;
                    }
                    break;
                }
            }
        }
    }
}

void CheatListener::AddCheat(System::String code, System::Action<> onEntered /* = nullptr*/)
{
    this->cheats->Add(System::MakeObject<System::Tuple<System::String, System::Action<>>>(code, onEntered));
    this->maxInput = System::Math::Max(code.get_Length(), this->maxInput);
}

void CheatListener::AddInput(char16_t id, System::Func<bool> checker)
{
    this->inputs->Add(System::MakeObject<System::Tuple<char16_t, System::Func<bool>>>(id, checker));
}

CheatListener::~CheatListener()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CheatListener::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Entity::GetSharedMembers(result);
    
    result.Add("Monocle::CheatListener::inputs", this->inputs);
    result.Add("Monocle::CheatListener::cheats", this->cheats);
}
#endif

} // namespace Monocle
