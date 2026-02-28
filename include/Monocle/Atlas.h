#pragma once

#include <system/array.h>
#include <cstdint>

namespace Monocle
{
class MTexture;
class VirtualTexture;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Monocle {

// Token: 0x02000107 RID: 263
class Atlas : public System::Object
{
    typedef Atlas ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class AtlasDataFormat
    {
        TexturePacker_Sparrow,
        CrunchXml,
        CrunchBinary,
        CrunchXmlOrBinary,
        CrunchBinaryNoAtlas,
        Packer,
        PackerNoAtlas
    };
    
    
public:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<VirtualTexture>>> Sources;
    
    static System::SharedPtr<Atlas> FromAtlas(System::String path, Atlas::AtlasDataFormat format);
    static System::SharedPtr<Atlas> FromMultiAtlas(System::String rootPath, System::ArrayPtr<System::String> dataPath, Atlas::AtlasDataFormat format);
    static System::SharedPtr<Atlas> FromMultiAtlas(System::String rootPath, System::String filename, Atlas::AtlasDataFormat format);
    static System::SharedPtr<Atlas> FromDirectory(System::String path);
    
    System::SharedPtr<MTexture> idx_get(System::String id);
    void idx_set(System::String id, System::SharedPtr<MTexture> value);
    
    bool Has(System::String id);
    System::SharedPtr<MTexture> GetOrDefault(System::String id, System::SharedPtr<MTexture> defaultTexture);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> GetAtlasSubtextures(System::String key);
    System::SharedPtr<MTexture> GetAtlasSubtexturesAt(System::String key, int32_t index);
    System::SharedPtr<MTexture> GetLinkedTexture(System::String key);
    void Dispose();
    
    Atlas();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<MTexture>>> textures;
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>>>> orderedTexturesCache;
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::String>> links;
    
    static void ReadAtlasData(System::SharedPtr<Atlas> atlas, System::String path, Atlas::AtlasDataFormat format);
    System::SharedPtr<MTexture> GetAtlasSubtextureFromCacheAt(System::String key, int32_t index);
    System::SharedPtr<MTexture> GetAtlasSubtextureFromAtlasAt(System::String key, int32_t index);
    
};

} // namespace Monocle


