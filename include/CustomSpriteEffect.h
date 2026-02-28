#pragma once

#include <system/shared_ptr.h>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class EffectParameter;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft

namespace Celeste {

// Token: 0x0200021C RID: 540
class CustomSpriteEffect : public Microsoft::Xna::Framework::Graphics::Effect
{
    typedef CustomSpriteEffect ThisType;
    typedef Microsoft::Xna::Framework::Graphics::Effect BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CustomSpriteEffect(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> effect);
    
protected:

    void OnApply() override;
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Microsoft::Xna::Framework::Graphics::EffectParameter> matrixParam;
    
};

} // namespace Celeste


