#pragma once

#include <system/array.h>
#include <cstdint>

namespace System
{
namespace Xml
{
class XmlElement;
} // namespace Xml
} // namespace System

namespace Monocle {

// Token: 0x02000137 RID: 311
class AutotileData : public System::Object
{
    typedef AutotileData ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::ArrayPtr<int32_t> Center;
    System::ArrayPtr<int32_t> Single;
    System::ArrayPtr<int32_t> SingleHorizontalLeft;
    System::ArrayPtr<int32_t> SingleHorizontalCenter;
    System::ArrayPtr<int32_t> SingleHorizontalRight;
    System::ArrayPtr<int32_t> SingleVerticalTop;
    System::ArrayPtr<int32_t> SingleVerticalCenter;
    System::ArrayPtr<int32_t> SingleVerticalBottom;
    System::ArrayPtr<int32_t> Top;
    System::ArrayPtr<int32_t> Bottom;
    System::ArrayPtr<int32_t> Left;
    System::ArrayPtr<int32_t> Right;
    System::ArrayPtr<int32_t> TopLeft;
    System::ArrayPtr<int32_t> TopRight;
    System::ArrayPtr<int32_t> BottomLeft;
    System::ArrayPtr<int32_t> BottomRight;
    System::ArrayPtr<int32_t> InsideTopLeft;
    System::ArrayPtr<int32_t> InsideTopRight;
    System::ArrayPtr<int32_t> InsideBottomLeft;
    System::ArrayPtr<int32_t> InsideBottomRight;
    
    AutotileData(System::SharedPtr<System::Xml::XmlElement> xml);
    
    int32_t TileHandler();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t GetTileID(System::ArrayPtr<int32_t> choices);
    
};

} // namespace Monocle


