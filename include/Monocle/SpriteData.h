#pragma once

#include <system/array.h>
#include <cstdint>

namespace Monocle
{
class Atlas;
class Sprite;
class SpriteDataSource;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
} // namespace Collections
namespace Xml
{
class XmlElement;
} // namespace Xml
} // namespace System

namespace Monocle {

// Token: 0x0200010B RID: 267
class SpriteData : public System::Object
{
    typedef SpriteData ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<SpriteDataSource>>> Sources;
    System::SharedPtr<Monocle::Sprite> Sprite;
    System::SharedPtr<Monocle::Atlas> Atlas;
    
    SpriteData(System::SharedPtr<Monocle::Atlas> atlas);
    
    void Add(System::SharedPtr<System::Xml::XmlElement> xml, System::String overridePath = nullptr);
    System::SharedPtr<Monocle::Sprite> Create();
    System::SharedPtr<Monocle::Sprite> CreateOn(System::SharedPtr<Monocle::Sprite> sprite);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool HasFrames(System::SharedPtr<Monocle::Atlas> atlas, System::String path, System::ArrayPtr<int32_t> frames = nullptr);
    void CheckAnimXML(System::SharedPtr<System::Xml::XmlElement> xml, System::String prefix, System::SharedPtr<System::Collections::Generic::HashSet<System::String>> ids);
    
};

} // namespace Monocle


