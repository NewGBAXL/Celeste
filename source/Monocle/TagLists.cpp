#include "Monocle/TagLists.h"

#include <system/comparison.h>
#include <system/collections/list.h>

#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/BitTag.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3252674228u, ::Monocle::TagLists, ThisTypeBaseTypesInfo);

TagLists::TagLists() : areAnyUnsorted(false)
{
    this->lists = System::MakeArray<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>>>(BitTag::TotalTags);
    this->unsorted = System::MakeArray<bool>(BitTag::TotalTags, false);
    for (int32_t i = 0; i < this->lists->get_Length(); i++)
    {
        this->lists[i] = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>();
    }
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(TagLists, CODEPORTING_ARGS(), CODEPORTING_ARGS());

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> TagLists::idx_get(int32_t index)
{
    return this->lists[index];
}

void TagLists::MarkUnsorted(int32_t index)
{
    this->areAnyUnsorted = true;
    this->unsorted[index] = true;
}

void TagLists::UpdateLists()
{
    if (this->areAnyUnsorted)
    {
        for (int32_t i = 0; i < this->lists->get_Length(); i++)
        {
            if (this->unsorted[i])
            {
                this->lists[i]->Sort(EntityList::CompareDepth, true);
                this->unsorted[i] = false;
            }
        }
        this->areAnyUnsorted = false;
    }
}

void TagLists::EntityAdded(System::SharedPtr<Entity> entity)
{
    for (int32_t i = 0; i < BitTag::TotalTags; i++)
    {
        if (entity->TagCheck(static_cast<int32_t>(1 << i)))
        {
            this->idx_get(i)->Add(entity);
            this->areAnyUnsorted = true;
            this->unsorted[i] = true;
        }
    }
}

void TagLists::EntityRemoved(System::SharedPtr<Entity> entity)
{
    for (int32_t i = 0; i < BitTag::TotalTags; i++)
    {
        if (entity->TagCheck(static_cast<int32_t>(1 << i)))
        {
            this->lists[i]->Remove(entity);
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TagLists::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::TagLists::lists", this->lists);
    result.Add("Monocle::TagLists::unsorted", this->unsorted);
}
#endif

} // namespace Monocle
