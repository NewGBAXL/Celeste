#pragma once

#include <system/array.h>
#include <cstdint>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
class Matrix;
class Vector3;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class MTexture;
class VirtualTexture;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000252 RID: 594
class Skybox : public System::Object
{
    typedef Skybox ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> Verts;
    System::SharedPtr<Monocle::VirtualTexture> Texture;
    
    Skybox(System::SharedPtr<Monocle::VirtualTexture> texture, float size = 25.f);
    
    void Draw(Microsoft::Xna::Framework::Matrix matrix, Microsoft::Xna::Framework::Color color);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    void AddFace(System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> verts, int32_t face, System::SharedPtr<Monocle::MTexture> tex, Microsoft::Xna::Framework::Vector3 a, Microsoft::Xna::Framework::Vector3 b, Microsoft::Xna::Framework::Vector3 c, Microsoft::Xna::Framework::Vector3 d);
    
};

} // namespace Celeste


