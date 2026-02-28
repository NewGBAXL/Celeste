#pragma once

#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/enum.h>
#include <system/default.h>
#include <system/constraints.h>
#include <system/collections/dictionary.h>
#include <system/array.h>
#include <cstdint>

namespace Celeste
{
class LevelData;
} // namespace Celeste

namespace Celeste {

// Token: 0x0200036F RID: 879
class EntityData : public System::Object
{
    typedef EntityData ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t ID;
    System::String Name;
    System::SharedPtr<LevelData> Level;
    Microsoft::Xna::Framework::Vector2 Position;
    Microsoft::Xna::Framework::Vector2 Origin;
    int32_t Width;
    int32_t Height;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> Nodes;
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Object>>> Values;
    
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> NodesOffset(Microsoft::Xna::Framework::Vector2 offset);
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> NodesWithPosition(Microsoft::Xna::Framework::Vector2 offset);
    bool Has(System::String key);
    System::String Attr(System::String key, System::String defaultValue = u"");
    float Float(System::String key, float defaultValue = 0.f);
    bool Bool(System::String key, bool defaultValue = false);
    int32_t Int(System::String key, int32_t defaultValue = 0);
    char16_t Char(System::String key, char16_t defaultValue = u'\0');
    System::Nullable<Microsoft::Xna::Framework::Vector2> FirstNodeNullable(System::Nullable<Microsoft::Xna::Framework::Vector2> offset = nullptr);
    template <typename T>
    T Enum(System::String key, T defaultValue = System::Default<T>())
    {
        assert_is_cs_struct(T);
        
        System::SharedPtr<System::Object> obj;
        T result;
        if (this->Values != nullptr && this->Values->TryGetValue(key, obj) && System::Enum<T>::TryParse(System::ObjectExt::ToString(obj),true,result))
        {
            return result;
        }
        return defaultValue;
    }
    
    Microsoft::Xna::Framework::Color HexColor(System::String key, Microsoft::Xna::Framework::Color defaultValue = System::Default<Microsoft::Xna::Framework::Color>());
    
    EntityData();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


