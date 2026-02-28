#pragma once

#include <system/array.h>

#include "Monocle/VirtualAsset.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class Texture2D;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class VirtualContent;
} // namespace Monocle

namespace Monocle {

// Token: 0x0200013B RID: 315
class VirtualTexture : public VirtualAsset
{
    typedef VirtualTexture ThisType;
    typedef VirtualAsset BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class VirtualContent;
    
public:

    System::String get_Path();
    bool get_IsDisposed();
    
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> Texture;
    
    void Dispose() override;
    
protected:

    static System::ArrayPtr<uint8_t> buffer;
    static System::ArrayPtr<uint8_t> bytes;
    
    VirtualTexture(System::String path);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(VirtualTexture, CODEPORTING_ARGS(System::String path));
    
    VirtualTexture(System::String name, int32_t width, int32_t height, Microsoft::Xna::Framework::Color color);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(VirtualTexture, CODEPORTING_ARGS(System::String name, int32_t width, int32_t height, Microsoft::Xna::Framework::Color color));
    void Unload() override;
    void Reload() override;
    
    virtual ~VirtualTexture();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::String pr_Path;
    
    void set_Path(System::String value);
    
    static const int32_t ByteArraySize;
    static const int32_t ByteArrayCheckSize;
    Microsoft::Xna::Framework::Color color;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Monocle


