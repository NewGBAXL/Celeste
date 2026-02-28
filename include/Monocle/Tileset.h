#pragma once

#include <system/array.h>
#include <cstdint>

namespace Monocle
{
class MTexture;
} // namespace Monocle

namespace Monocle {

// Token: 0x0200010C RID: 268
class Tileset : public System::Object
{
    typedef Tileset ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<MTexture> get_Texture();
    int32_t get_TileWidth();
    int32_t get_TileHeight();
    
    Tileset(System::SharedPtr<MTexture> texture, int32_t tileWidth, int32_t tileHeight);
    
    System::SharedPtr<MTexture> idx_get(int32_t x, int32_t y);
    System::SharedPtr<MTexture> idx_get(int32_t index);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<MTexture> pr_Texture;
    
    void set_Texture(System::SharedPtr<MTexture> value);
    
    int32_t pr_TileWidth;
    
    void set_TileWidth(int32_t value);
    
    int32_t pr_TileHeight;
    
    void set_TileHeight(int32_t value);
    
    System::ArrayPtr<std::vector<System::SharedPtr<MTexture>>> tiles;
    
};

} // namespace Monocle


