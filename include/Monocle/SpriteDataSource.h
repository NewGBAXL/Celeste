#pragma once

#include <system/string.h>

namespace System
{
namespace Xml
{
class XmlElement;
} // namespace Xml
} // namespace System

namespace Monocle {

// Token: 0x0200010A RID: 266
class SpriteDataSource : public System::Object
{
    typedef SpriteDataSource ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<System::Xml::XmlElement> XML;
    System::String Path;
    System::String OverridePath;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Monocle


