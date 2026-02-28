#pragma once

#include <system/string.h>

namespace Monocle
{
class Atlas;
class Sprite;
class SpriteData;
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
class XmlDocument;
} // namespace Xml
} // namespace System

namespace Monocle {

// Token: 0x02000109 RID: 265
class SpriteBank : public System::Object
{
    typedef SpriteBank ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::Atlas> Atlas;
    System::SharedPtr<System::Xml::XmlDocument> XML;
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Monocle::SpriteData>>> SpriteData;
    
    SpriteBank(System::SharedPtr<Monocle::Atlas> atlas, System::SharedPtr<System::Xml::XmlDocument> xml);
    SpriteBank(System::SharedPtr<Monocle::Atlas> atlas, System::String xmlPath);
    
    bool Has(System::String id);
    System::SharedPtr<Sprite> Create(System::String id);
    System::SharedPtr<Sprite> CreateOn(System::SharedPtr<Sprite> sprite, System::String id);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Monocle


