#pragma once

#include <system/array.h>
#include <cstdint>

namespace Monocle
{
class Entity;
class EntityList;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Monocle {

// Token: 0x02000116 RID: 278
class TagLists : public System::Object
{
    typedef TagLists ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Scene;
    friend class EntityList;
    
public:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> idx_get(int32_t index);
    
protected:

    TagLists();
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(TagLists, CODEPORTING_ARGS());
    void MarkUnsorted(int32_t index);
    void UpdateLists();
    void EntityAdded(System::SharedPtr<Entity> entity);
    void EntityRemoved(System::SharedPtr<Entity> entity);
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>>> lists;
    System::ArrayPtr<bool> unsorted;
    bool areAnyUnsorted;
    
};

} // namespace Monocle


