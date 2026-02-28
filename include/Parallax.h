#pragma once

#include <system/shared_ptr.h>

#include "Backdrop.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class BlendState;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class MTexture;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200036B RID: 875
class Parallax : public Backdrop
{
    typedef Parallax ThisType;
    typedef Backdrop BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 CameraOffset;
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> BlendState;
    System::SharedPtr<Monocle::MTexture> Texture;
    bool DoFadeIn;
    float Alpha;
    
    Parallax(System::SharedPtr<Monocle::MTexture> texture);
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float fadeIn;
    
};

} // namespace Celeste


