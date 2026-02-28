#pragma once

#include <system/shared_ptr.h>

#include "Monocle/GraphicsComponent.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class MTexture;
class Sprite;
template <typename> class Spritesheet;
} // namespace Monocle

namespace Monocle {

// Token: 0x020000F2 RID: 242
class Image : public GraphicsComponent
{
    typedef Image ThisType;
    typedef GraphicsComponent BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Sprite;
    template<typename FT0> friend class Spritesheet;
    
public:

    virtual float get_Width();
    virtual float get_Height();
    
    System::SharedPtr<MTexture> Texture;
    bool TEST;
    
    Image(System::SharedPtr<MTexture> texture);
    
    void Render() override;
    System::SharedPtr<Image> SetOrigin(float x, float y);
    System::SharedPtr<Image> CenterOrigin();
    System::SharedPtr<Image> JustifyOrigin(Microsoft::Xna::Framework::Vector2 at);
    System::SharedPtr<Image> JustifyOrigin(float x, float y);
    System::SharedPtr<Image> SetColor(Microsoft::Xna::Framework::Color color);
    
protected:

    Image(System::SharedPtr<MTexture> texture, bool active);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(Image, CODEPORTING_ARGS(System::SharedPtr<MTexture> texture, bool active));
    
    virtual ~Image();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Monocle


