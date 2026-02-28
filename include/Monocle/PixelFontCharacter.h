#pragma once

#include <system/object.h>
#include <cstdint>

namespace Monocle
{
class MTexture;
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
namespace Xml
{
class XmlElement;
} // namespace Xml
} // namespace System

namespace Monocle {

// Token: 0x0200012D RID: 301
class PixelFontCharacter : public System::Object
{
    typedef PixelFontCharacter ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t Character;
    System::SharedPtr<MTexture> Texture;
    int32_t XOffset;
    int32_t YOffset;
    int32_t XAdvance;
    System::SharedPtr<System::Collections::Generic::Dictionary<int32_t, int32_t>> Kerning;
    
    PixelFontCharacter(int32_t character, System::SharedPtr<MTexture> texture, System::SharedPtr<System::Xml::XmlElement> xml);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Monocle


