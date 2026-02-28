#pragma once

#include <system/array.h>
#include <cstdint>

namespace Monocle
{
class Entity;
class Scene;
class TagLists;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Monocle {

// Token: 0x0200011F RID: 287
class BitTag : public System::Object
{
    typedef BitTag ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Entity;
    friend class Scene;
    friend class TagLists;
    
public:

    int32_t ID;
    int32_t Value;
    System::String Name;
    
    static System::SharedPtr<BitTag> Get(System::String name);
    
    BitTag(System::String name);
    
    static int32_t to_Int32(System::SharedPtr<BitTag> tag);
    
protected:

    static int32_t TotalTags;
    static System::ArrayPtr<System::SharedPtr<BitTag>> byID;
    
    virtual ~BitTag();
    
private:

    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<BitTag>>> byName;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Monocle


