#include "Ring.h"

#include <system/scope_guard.h>

#include "MountainModel.h"
#include "Monocle/VirtualTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2946740953u, ::Celeste::Ring, ThisTypeBaseTypesInfo);

Ring::Ring(float top, float bottom, float distance, float wavy, int32_t steps, Microsoft::Xna::Framework::Color color, System::SharedPtr<Monocle::VirtualTexture> texture, float texScale /* = 1.f*/)
    : Ring(top, bottom, distance, wavy, steps, color, color, texture, texScale)
{
}

Ring::Ring(float top, float bottom, float distance, float wavy, int32_t steps, Microsoft::Xna::Framework::Color topColor, Microsoft::Xna::Framework::Color botColor, System::SharedPtr<Monocle::VirtualTexture> texture, float texScale /* = 1.f*/)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Texture = texture;
    this->TopColor = topColor;
    this->BotColor = botColor;
    this->Verts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(steps * 24);
    float y = (1.f - texScale) * 0.5f + 0.01f;
    float y2 = 1.f - (1.f - texScale) * 0.5f;
    for (int32_t i = 0; i < steps; i++)
    {
        float num = (float)(i - 1) / (float)steps;
        float num2 = (float)i / (float)steps;
        Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(num * 6.2831855f, distance);
        Microsoft::Xna::Framework::Vector2 vector2 = Calc::AngleToVector(num2 * 6.2831855f, distance);
        float num3 = 0.f;
        float num4 = 0.f;
        if (wavy > 0.f)
        {
            num3 = (float)System::Math::Sin((double)(num * 6.2831855f * 3.f + wavy)) * System::Math::Abs(top - bottom) * 0.4f;
            num4 = (float)System::Math::Sin((double)(num2 * 6.2831855f * 3.f + wavy)) * System::Math::Abs(top - bottom) * 0.4f;
        }
        int32_t num5 = i * 6;
        this->Verts[num5].Color = topColor;
        this->Verts[num5].TextureCoordinate = Microsoft::Xna::Framework::Vector2(num * texScale, y);
        this->Verts[num5].Position = Microsoft::Xna::Framework::Vector3(vector.X, top + num3, vector.Y);
        this->Verts[num5 + 1].Color = topColor;
        this->Verts[num5 + 1].TextureCoordinate = Microsoft::Xna::Framework::Vector2(num2 * texScale, y);
        this->Verts[num5 + 1].Position = Microsoft::Xna::Framework::Vector3(vector2.X, top + num4, vector2.Y);
        this->Verts[num5 + 2].Color = botColor;
        this->Verts[num5 + 2].TextureCoordinate = Microsoft::Xna::Framework::Vector2(num2 * texScale, y2);
        this->Verts[num5 + 2].Position = Microsoft::Xna::Framework::Vector3(vector2.X, bottom + num4, vector2.Y);
        this->Verts[num5 + 3].Color = topColor;
        this->Verts[num5 + 3].TextureCoordinate = Microsoft::Xna::Framework::Vector2(num * texScale, y);
        this->Verts[num5 + 3].Position = Microsoft::Xna::Framework::Vector3(vector.X, top + num3, vector.Y);
        this->Verts[num5 + 4].Color = botColor;
        this->Verts[num5 + 4].TextureCoordinate = Microsoft::Xna::Framework::Vector2(num2 * texScale, y2);
        this->Verts[num5 + 4].Position = Microsoft::Xna::Framework::Vector3(vector2.X, bottom + num4, vector2.Y);
        this->Verts[num5 + 5].Color = botColor;
        this->Verts[num5 + 5].TextureCoordinate = Microsoft::Xna::Framework::Vector2(num * texScale, y2);
        this->Verts[num5 + 5].Position = Microsoft::Xna::Framework::Vector3(vector.X, bottom + num3, vector.Y);
    }
}

void Ring::Rotate(float amount)
{
    for (int32_t i = 0; i < this->Verts->get_Length(); i++)
    {
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> verts = this->Verts;
        int32_t num = i;
        verts[num].TextureCoordinate.X = verts[num].TextureCoordinate.X + amount;
    }
}

void Ring::Draw(Microsoft::Xna::Framework::Matrix matrix, System::SharedPtr<Microsoft::Xna::Framework::Graphics::RasterizerState> rstate /* = nullptr*/, float alpha /* = 1.f*/)
{
    Engine::get_Graphics()->get_GraphicsDevice()->set_DepthStencilState(Microsoft::Xna::Framework::Graphics::DepthStencilState::Default);
    Engine::get_Graphics()->get_GraphicsDevice()->set_RasterizerState(((rstate == nullptr) ? MountainModel::CullCCRasterizer : rstate));
    Engine::get_Graphics()->get_GraphicsDevice()->get_SamplerStates()->idx_set(0, Microsoft::Xna::Framework::Graphics::SamplerState::LinearWrap);
    Engine::get_Graphics()->get_GraphicsDevice()->set_BlendState(Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend);
    Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(0, this->Texture->Texture);
    Microsoft::Xna::Framework::Color color = this->TopColor * alpha;
    Microsoft::Xna::Framework::Color color2 = this->BotColor * alpha;
    for (int32_t i = 0; i < this->Verts->get_Length(); i += 6)
    {
        this->Verts[i].Color = color;
        this->Verts[i + 1].Color = color;
        this->Verts[i + 2].Color = color2;
        this->Verts[i + 3].Color = color;
        this->Verts[i + 4].Color = color2;
        this->Verts[i + 5].Color = color2;
    }
    GFX::FxTexture->get_Parameters()->idx_get(u"World")->SetValue(matrix);
    
    {
        auto effectPass_enumerator = (GFX::FxTexture->get_CurrentTechnique()->get_Passes())->GetEnumerator();
        while (effectPass_enumerator->MoveNext())
        {
            auto&& effectPass = effectPass_enumerator->get_Current();
            
            effectPass->Apply();
            Engine::get_Graphics()->get_GraphicsDevice()->DrawUserPrimitives<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(Microsoft::Xna::Framework::Graphics::PrimitiveType::TriangleList, this->Verts, 0, this->Verts->get_Length() / 3);
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Ring::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Ring::Verts", this->Verts);
    result.Add("Celeste::Ring::Texture", this->Texture);
    result.Add("Celeste::Ring::TopColor", this->TopColor);
    result.Add("Celeste::Ring::BotColor", this->BotColor);
}
#endif

} // namespace Celeste
