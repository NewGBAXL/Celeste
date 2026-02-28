#include "CustomSpriteEffect.h"

#include <system/scope_guard.h>
#include <cstdint>

namespace Celeste {

RTTI_INFO_IMPL_HASH(3470304304u, ::Celeste::CustomSpriteEffect, ThisTypeBaseTypesInfo);

CustomSpriteEffect::CustomSpriteEffect(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> effect)
    : Microsoft::Xna::Framework::Graphics::Effect(effect)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->matrixParam = Microsoft::Xna::Framework::Graphics::Effect::get_Parameters()->idx_get(u"MatrixTransform");
}

void CustomSpriteEffect::OnApply()
{
    Microsoft::Xna::Framework::Graphics::Viewport viewport = Microsoft::Xna::Framework::Graphics::Effect::get_GraphicsDevice()->get_Viewport();
    Microsoft::Xna::Framework::Matrix matrix = Microsoft::Xna::Framework::Matrix::CreateOrthographicOffCenter(0.f, (float)viewport.get_Width(), (float)viewport.get_Height(), 0.f, 0.f, 1.f);
    Microsoft::Xna::Framework::Matrix matrix2 = Microsoft::Xna::Framework::Matrix::CreateTranslation(-0.5f, -0.5f, 0.f);
    this->matrixParam->SetValue(matrix2 * matrix);
    Microsoft::Xna::Framework::Graphics::Effect::OnApply();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CustomSpriteEffect::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Microsoft::Xna::Framework::Graphics::Effect::GetSharedMembers(result);
    
    result.Add("Celeste::CustomSpriteEffect::matrixParam", this->matrixParam);
}
#endif

} // namespace Celeste
