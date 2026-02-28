#include "EntityData.h"

#include <system/primitive_types.h>
#include <system/globalization/number_styles.h>
#include <system/globalization/culture_info.h>
#include <system/enum_helpers.h>
#include <system/char.h>

#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3205637430u, ::Celeste::EntityData, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Vector2> EntityData::NodesOffset(Microsoft::Xna::Framework::Vector2 offset)
{
    if (this->Nodes == nullptr)
    {
        return nullptr;
    }
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array = System::MakeArray<Microsoft::Xna::Framework::Vector2>(this->Nodes->get_Length());
    for (int32_t i = 0; i < this->Nodes->get_Length(); i++)
    {
        array[i] = this->Nodes[i] + offset;
    }
    return array;
}

System::ArrayPtr<Microsoft::Xna::Framework::Vector2> EntityData::NodesWithPosition(Microsoft::Xna::Framework::Vector2 offset)
{
    if (this->Nodes == nullptr)
    {
        return System::MakeArray<Microsoft::Xna::Framework::Vector2>({this->Position + offset});
    }
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array = System::MakeArray<Microsoft::Xna::Framework::Vector2>(this->Nodes->get_Length() + 1);
    array[0] = this->Position + offset;
    for (int32_t i = 0; i < this->Nodes->get_Length(); i++)
    {
        array[i + 1] = this->Nodes[i] + offset;
    }
    return array;
}

bool EntityData::Has(System::String key)
{
    return this->Values->ContainsKey(key);
}

System::String EntityData::Attr(System::String key, System::String defaultValue /* = u""*/)
{
    System::SharedPtr<System::Object> obj;
    if (this->Values != nullptr && this->Values->TryGetValue(key, obj))
    {
        return System::ObjectExt::ToString(obj);
    }
    return defaultValue;
}

float EntityData::Float(System::String key, float defaultValue /* = 0.f*/)
{
    System::SharedPtr<System::Object> obj;
    if (this->Values != nullptr && this->Values->TryGetValue(key, obj))
    {
        if (System::ObjectExt::Is<float>(obj))
        {
            return System::ExplicitCast<float>(obj);
        }
        float result;
        if (System::Single::TryParse(System::ObjectExt::ToString(obj), System::Globalization::NumberStyles::Float, System::Globalization::CultureInfo::get_InvariantCulture(), result))
        {
            return result;
        }
    }
    return defaultValue;
}

bool EntityData::Bool(System::String key, bool defaultValue /* = false*/)
{
    System::SharedPtr<System::Object> obj;
    if (this->Values != nullptr && this->Values->TryGetValue(key, obj))
    {
        if (System::ObjectExt::Is<bool>(obj))
        {
            return System::ExplicitCast<bool>(obj);
        }
        bool result;
        if (System::Boolean::TryParse(System::ObjectExt::ToString(obj), result))
        {
            return result;
        }
    }
    return defaultValue;
}

int32_t EntityData::Int(System::String key, int32_t defaultValue /* = 0*/)
{
    System::SharedPtr<System::Object> obj;
    if (this->Values != nullptr && this->Values->TryGetValue(key, obj))
    {
        if (System::ObjectExt::Is<int32_t>(obj))
        {
            return System::ExplicitCast<int32_t>(obj);
        }
        int32_t result;
        if (System::Int32::TryParse(System::ObjectExt::ToString(obj), result))
        {
            return result;
        }
    }
    return defaultValue;
}

char16_t EntityData::Char(System::String key, char16_t defaultValue /* = u'\0'*/)
{
    System::SharedPtr<System::Object> obj;
    char16_t result;
    if (this->Values != nullptr && this->Values->TryGetValue(key, obj) && System::Char::TryParse(System::ObjectExt::ToString(obj), result))
    {
        return result;
    }
    return defaultValue;
}

System::Nullable<Microsoft::Xna::Framework::Vector2> EntityData::FirstNodeNullable(System::Nullable<Microsoft::Xna::Framework::Vector2> offset /* = nullptr*/)
{
    if (this->Nodes == nullptr || this->Nodes->get_Length() == 0)
    {
        return nullptr;
    }
    if (offset != nullptr)
    {
        return System::Nullable<Microsoft::Xna::Framework::Vector2>(this->Nodes[0] + offset.get_Value());
    }
    return System::Nullable<Microsoft::Xna::Framework::Vector2>(this->Nodes[0]);
}

Microsoft::Xna::Framework::Color EntityData::HexColor(System::String key, Microsoft::Xna::Framework::Color defaultValue /* = System::Default<Microsoft::Xna::Framework::Color>()*/)
{
    System::SharedPtr<System::Object> obj;
    if (this->Values->TryGetValue(key, obj))
    {
        System::String text = System::ObjectExt::ToString(obj);
        if (text.get_Length() == 6)
        {
            return Calc::HexToColor(text);
        }
    }
    return defaultValue;
}

EntityData::EntityData() : ID(0), Width(0), Height(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void EntityData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::EntityData::Level", this->Level);
    result.Add("Celeste::EntityData::Position", this->Position);
    result.Add("Celeste::EntityData::Origin", this->Origin);
    result.Add("Celeste::EntityData::Nodes", this->Nodes);
    result.Add("Celeste::EntityData::Values", this->Values);
}
#endif

} // namespace Celeste
