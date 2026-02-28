#pragma once

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/multi_array.h>
#include <system/details/pointer_collection_helpers.h>
#include <system/default.h>
#include <system/array.h>
#include <cstdint>

namespace Monocle {

// Token: 0x0200013E RID: 318
template<typename T>
class VirtualMap : public System::Object
{
    typedef VirtualMap<T> ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_TEMPLATE_CLASS(ThisType, ThisTypeBaseTypesInfo);
    
    template<typename FT0> friend class VirtualMap;
    
public:

    static const int32_t SegmentSize;
    int32_t Columns;
    int32_t Rows;
    int32_t SegmentColumns;
    int32_t SegmentRows;
    T EmptyValue;
    
    VirtualMap(int32_t columns, int32_t rows, T emptyValue = System::Default<T>()) : Columns(0), Rows(0)
        , SegmentColumns(0), SegmentRows(0), EmptyValue(T())
    {
        this->Columns = columns;
        this->Rows = rows;
        this->SegmentColumns = columns / 50 + 1;
        this->SegmentRows = rows / 50 + 1;
        this->segments = System::MakeArray<std::vector<System::ArrayPtr<std::vector<T>>>>(this->SegmentColumns);
        RESIZE_MARRAY(i1, this->segments->data(), this->SegmentRows)
        RESIZE_MARRAY_END()
        
        this->EmptyValue = emptyValue;
    }
    
    VirtualMap(System::ArrayPtr<std::vector<T>> map, T emptyValue = System::Default<T>())
        : VirtualMap(map->GetLength(0), map->GetLength(1), emptyValue)
    {
        //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
        System::Details::ThisProtector __local_self_ref(this);
        //---------------------------------------------------------Self Reference
        
        for (int32_t i = 0; i < this->Columns; i++)
        {
            for (int32_t j = 0; j < this->Rows; j++)
            {
                this->idx_set(i, j, map[i][j]);
            }
        }
    }
    
    bool AnyInSegmentAtTile(int32_t x, int32_t y)
    {
        int32_t num = x / 50;
        int32_t num2 = y / 50;
        return this->segments[num][num2] != nullptr;
    }
    
    bool AnyInSegment(int32_t segmentX, int32_t segmentY)
    {
        return this->segments[segmentX][segmentY] != nullptr;
    }
    
    T InSegment(int32_t segmentX, int32_t segmentY, int32_t x, int32_t y)
    {
        return this->segments[segmentX][segmentY][x][y];
    }
    
    System::ArrayPtr<std::vector<T>> GetSegment(int32_t segmentX, int32_t segmentY)
    {
        return this->segments[segmentX][segmentY];
    }
    
    T SafeCheck(int32_t x, int32_t y)
    {
        if (x >= 0 && y >= 0 && x < this->Columns && y < this->Rows)
        {
            return this->idx_get(x, y);
        }
        return this->EmptyValue;
    }
    
    T idx_get(int32_t x, int32_t y)
    {
        int32_t num = x / 50;
        int32_t num2 = y / 50;
        System::ArrayPtr<std::vector<T>> array = this->segments[num][num2];
        if (array == nullptr)
        {
            return this->EmptyValue;
        }
        return array[x - num * 50][y - num2 * 50];
    }
    
    void idx_set(int32_t x, int32_t y, T value)
    {
        int32_t num = x / 50;
        int32_t num2 = y / 50;
        if (this->segments[num][num2] == nullptr)
        {
            this->segments[num][num2] = System::MakeArray<std::vector<T>>(50);
            RESIZE_MARRAY(i1, this->segments[num][num2]->data(), 50)
            RESIZE_MARRAY_END()
            
            if (!System::ObjectExt::UnknownIsNull(this->EmptyValue))
            {
                T emptyValue = this->EmptyValue;
                if (!System::ObjectExt::Equals(emptyValue, System::Default<T>()))
                {
                    for (int32_t i = 0; i < 50; i++)
                    {
                        for (int32_t j = 0; j < 50; j++)
                        {
                            this->segments[num][num2][i][j] = this->EmptyValue;
                        }
                    }
                }
            }
        }
        this->segments[num][num2][x - num * 50][y - num2 * 50] = value;
    }
    
    System::ArrayPtr<std::vector<T>> ToArray()
    {
        System::ArrayPtr<std::vector<T>> array = System::MakeArray<std::vector<T>>(this->Columns);
        RESIZE_MARRAY(i1, array->data(), this->Rows)
        RESIZE_MARRAY_END()
        
        for (int32_t i = 0; i < this->Columns; i++)
        {
            for (int32_t j = 0; j < this->Rows; j++)
            {
                array[i][j] = this->idx_get(i, j);
            }
        }
        return array;
    }
    
    System::SharedPtr<VirtualMap<T>> Clone()
    {
        System::SharedPtr<VirtualMap<T>> virtualMap = System::MakeObject<VirtualMap<T>>(this->Columns, this->Rows, this->EmptyValue);
        for (int32_t i = 0; i < this->Columns; i++)
        {
            for (int32_t j = 0; j < this->Rows; j++)
            {
                virtualMap->idx_set(i, j, this->idx_get(i, j));
            }
        }
        return virtualMap;
    }
    
    void SetTemplateWeakPtr(uint32_t argument) override
    {
        switch (argument)
        {
            case 0:
                System::Details::CollectionHelpers::SetWeakPointer(EmptyValue);
                break;
                
        }
    }
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override
    {
        System::Object::GetSharedMembers(result);
        
        result.Add("Monocle::VirtualMap::EmptyValue", this->EmptyValue);
        result.Add("Monocle::VirtualMap::segments", this->segments);
    }
    #endif
    
    
    
private:

    System::ArrayPtr<std::vector<System::ArrayPtr<std::vector<T>>>> segments;
    
};

template<typename T>
const int32_t VirtualMap<T>::SegmentSize = 50;

} // namespace Monocle


