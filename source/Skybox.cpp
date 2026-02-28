#include "Skybox.h"

#include <system/scope_guard.h>

#include "MountainModel.h"
#include "Monocle/VirtualTexture.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3146693651u, ::Celeste::Skybox, ThisTypeBaseTypesInfo);

Skybox::Skybox(System::SharedPtr<Monocle::VirtualTexture> texture, float size /* = 25.f*/)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Texture = texture;
    this->Verts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(30);
    Microsoft::Xna::Framework::Vector3 vector(-size, size, -size);
    Microsoft::Xna::Framework::Vector3 vector2(size, size, -size);
    Microsoft::Xna::Framework::Vector3 vector3(size, size, size);
    Microsoft::Xna::Framework::Vector3 vector4(-size, size, size);
    Microsoft::Xna::Framework::Vector3 vector5(-size, -size, -size);
    Microsoft::Xna::Framework::Vector3 vector6(size, -size, -size);
    Microsoft::Xna::Framework::Vector3 vector7(size, -size, size);
    Microsoft::Xna::Framework::Vector3 vector8(-size, -size, size);
    System::SharedPtr<MTexture> mtexture = System::MakeObject<MTexture>(texture);
    System::SharedPtr<MTexture> subtexture = mtexture->GetSubtexture(0, 0, 820, 820, nullptr);
    System::SharedPtr<MTexture> subtexture2 = mtexture->GetSubtexture(820, 0, 820, 820, nullptr);
    System::SharedPtr<MTexture> subtexture3 = mtexture->GetSubtexture(2460, 0, 820, 820, nullptr);
    System::SharedPtr<MTexture> subtexture4 = mtexture->GetSubtexture(1640, 0, 820, 820, nullptr);
    System::SharedPtr<MTexture> subtexture5 = mtexture->GetSubtexture(3280, 0, 819, 820, nullptr);
    this->AddFace(this->Verts, 0, subtexture, vector, vector2, vector3, vector4);
    this->AddFace(this->Verts, 1, subtexture3, vector2, vector, vector5, vector6);
    this->AddFace(this->Verts, 2, subtexture2, vector4, vector3, vector7, vector8);
    this->AddFace(this->Verts, 3, subtexture5, vector3, vector2, vector6, vector7);
    this->AddFace(this->Verts, 4, subtexture4, vector, vector4, vector8, vector5);
}

void Skybox::AddFace(System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> verts, int32_t face, System::SharedPtr<Monocle::MTexture> tex, Microsoft::Xna::Framework::Vector3 a, Microsoft::Xna::Framework::Vector3 b, Microsoft::Xna::Framework::Vector3 c, Microsoft::Xna::Framework::Vector3 d)
{
    float x = (float)(tex->get_ClipRect().get_Left() + 1) / (float)tex->get_Texture()->get_Width();
    float y = (float)(tex->get_ClipRect().get_Top() + 1) / (float)tex->get_Texture()->get_Height();
    float x2 = (float)(tex->get_ClipRect().get_Right() - 1) / (float)tex->get_Texture()->get_Width();
    float y2 = (float)(tex->get_ClipRect().get_Bottom() - 1) / (float)tex->get_Texture()->get_Height();
    int32_t num = face * 6;
    verts[num++] = Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture(a, Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(x, y));
    verts[num++] = Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture(b, Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(x2, y));
    verts[num++] = Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture(c, Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(x2, y2));
    verts[num++] = Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture(a, Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(x, y));
    verts[num++] = Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture(c, Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(x2, y2));
    verts[num++] = Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture(d, Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(x, y2));
}

void Skybox::Draw(Microsoft::Xna::Framework::Matrix matrix, Microsoft::Xna::Framework::Color color)
{
    Engine::get_Graphics()->get_GraphicsDevice()->set_RasterizerState(MountainModel::CullNoneRasterizer);
    Engine::get_Graphics()->get_GraphicsDevice()->get_SamplerStates()->idx_set(0, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp);
    Engine::get_Graphics()->get_GraphicsDevice()->set_BlendState(Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend);
    Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(0, this->Texture->Texture);
    for (int32_t i = 0; i < this->Verts->get_Length(); i++)
    {
        this->Verts[i].Color = color;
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
void Skybox::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Skybox::Verts", this->Verts);
    result.Add("Celeste::Skybox::Texture", this->Texture);
}
#endif

} // namespace Celeste
