#pragma once

#include <system/array.h>
#include <cstdint>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class RasterizerState;
} // namespace Graphics
class Matrix;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class VirtualTexture;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000253 RID: 595
class Ring : public System::Object
{
    typedef Ring ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> Verts;
    System::SharedPtr<Monocle::VirtualTexture> Texture;
    Microsoft::Xna::Framework::Color TopColor;
    Microsoft::Xna::Framework::Color BotColor;
    
    Ring(float top, float bottom, float distance, float wavy, int32_t steps, Microsoft::Xna::Framework::Color color, System::SharedPtr<Monocle::VirtualTexture> texture, float texScale = 1.f);
    Ring(float top, float bottom, float distance, float wavy, int32_t steps, Microsoft::Xna::Framework::Color topColor, Microsoft::Xna::Framework::Color botColor, System::SharedPtr<Monocle::VirtualTexture> texture, float texScale = 1.f);
    
    void Rotate(float amount);
    void Draw(Microsoft::Xna::Framework::Matrix matrix, System::SharedPtr<Microsoft::Xna::Framework::Graphics::RasterizerState> rstate = nullptr, float alpha = 1.f);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


