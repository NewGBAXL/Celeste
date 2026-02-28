#include "NorthernLights.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/collections/list.h>

#include "Monocle/VirtualTexture.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "GaussianBlur.h"
#include "GameplayBuffers.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2620149128u, ::Celeste::NorthernLights::Strand, ThisTypeBaseTypesInfo);

NorthernLights::Strand::Strand()
    : Nodes(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<NorthernLights::Node>>>())
    , Duration(0), Percent(0), Alpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Reset(Calc::NextFloat(Calc::Random));
}

void NorthernLights::Strand::Reset(float startPercent)
{
    this->Percent = startPercent;
    this->Duration = Calc::Range(Calc::Random, 12.f, 32.f);
    this->Alpha = 0.f;
    this->Nodes->Clear();
    Microsoft::Xna::Framework::Vector2 vector((float)Calc::Range(Calc::Random, -40, 60), (float)Calc::Range(Calc::Random, 40, 90));
    float num = Calc::NextFloat(Calc::Random);
    Microsoft::Xna::Framework::Color value = Calc::Choose(Calc::Random, NorthernLights::colors);
    for (int32_t i = 0; i < 40; i++)
    {
        System::SharedPtr<NorthernLights::Node> item = System::MakeObject<NorthernLights::Node>();
        item->Position = vector;
        item->TextureOffset = num;
        item->Height = (float)Calc::Range(Calc::Random, 10, 80);
        item->TopAlpha = Calc::Range(Calc::Random, 0.3f, 0.8f);
        item->BottomAlpha = Calc::Range(Calc::Random, 0.5f, 1.f);
        item->SineOffset = Calc::NextFloat(Calc::Random) * 6.2831855f;
        item->Color = Microsoft::Xna::Framework::Color::Lerp(value, Calc::Choose(Calc::Random, NorthernLights::colors), Calc::Range(Calc::Random, 0.f, 0.3f));
        num += Calc::Range(Calc::Random, 0.02f, 0.2f);
        vector += Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, 4, 20), (float)Calc::Range(Calc::Random, -15, 15));
        this->Nodes->Add(item);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NorthernLights::Strand::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::NorthernLights::Strand::Nodes", this->Nodes);
}
#endif

RTTI_INFO_IMPL_HASH(3008902756u, ::Celeste::NorthernLights::Node, ThisTypeBaseTypesInfo);

NorthernLights::Node::Node() : TextureOffset(0), Height(0), TopAlpha(0), BottomAlpha(0), SineOffset(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NorthernLights::Node::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::NorthernLights::Node::Position", this->Position);
    result.Add("Celeste::NorthernLights::Node::Color", this->Color);
}
#endif

RTTI_INFO_IMPL_HASH(3342878088u, ::Celeste::NorthernLights::Particle, ThisTypeBaseTypesInfo);

NorthernLights::Particle::Particle() : Speed(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NorthernLights::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::NorthernLights::Particle::Position", this->Position);
    result.Add("Celeste::NorthernLights::Particle::Color", this->Color);
}
#endif


RTTI_INFO_IMPL_HASH(4289756866u, ::Celeste::NorthernLights, ThisTypeBaseTypesInfo);

System::ArrayPtr<Microsoft::Xna::Framework::Color> NorthernLights::colors;

NorthernLights::__StaticConstructor__ NorthernLights::s_constructor__;

NorthernLights::NorthernLights() : OffsetY(0), NorthernLightsAlpha(1.f)
    , strands(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<NorthernLights::Strand>>>())
    , timer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Celeste::NorthernLights::Particle>(50);
    this->verts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(1024);
    this->gradient = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(6);
    
    for (int32_t i = 0; i < 3; i++)
    {
        this->strands->Add(System::MakeObject<NorthernLights::Strand>());
    }
    for (int32_t j = 0; j < this->particles->get_Length(); j++)
    {
        this->particles[j].Position = Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, 0, 320), (float)Calc::Range(Calc::Random, 0, 180));
        this->particles[j].Speed = (float)Calc::Range(Calc::Random, 4, 14);
        this->particles[j].Color = Calc::Choose(Calc::Random, NorthernLights::colors);
    }
    Microsoft::Xna::Framework::Color color = Calc::HexToColor(u"020825");
    Microsoft::Xna::Framework::Color color2 = Calc::HexToColor(u"170c2f");
    this->gradient[0] = Microsoft::Xna::Framework::Graphics::VertexPositionColor(Microsoft::Xna::Framework::Vector3(0.f, 0.f, 0.f), color);
    this->gradient[1] = Microsoft::Xna::Framework::Graphics::VertexPositionColor(Microsoft::Xna::Framework::Vector3(320.f, 0.f, 0.f), color);
    this->gradient[2] = Microsoft::Xna::Framework::Graphics::VertexPositionColor(Microsoft::Xna::Framework::Vector3(320.f, 180.f, 0.f), color2);
    this->gradient[3] = Microsoft::Xna::Framework::Graphics::VertexPositionColor(Microsoft::Xna::Framework::Vector3(0.f, 0.f, 0.f), color);
    this->gradient[4] = Microsoft::Xna::Framework::Graphics::VertexPositionColor(Microsoft::Xna::Framework::Vector3(320.f, 180.f, 0.f), color2);
    this->gradient[5] = Microsoft::Xna::Framework::Graphics::VertexPositionColor(Microsoft::Xna::Framework::Vector3(0.f, 180.f, 0.f), color2);
}

void NorthernLights::Update(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->Visible)
    {
        this->timer += Engine::get_DeltaTime();
        
        {
            auto strand_enumerator = (this->strands)->GetEnumerator();
            while (strand_enumerator->MoveNext())
            {
                auto&& strand = strand_enumerator->get_Current();
                
                strand->Percent += Engine::get_DeltaTime() / strand->Duration;
                strand->Alpha = Calc::Approach(strand->Alpha, (float)((strand->Percent < 1.f) ? 1 : 0), Engine::get_DeltaTime());
                if (strand->Alpha <= 0.f && strand->Percent >= 1.f)
                {
                    strand->Reset(0.f);
                }
                
                {
                    auto node_enumerator = (strand->Nodes)->GetEnumerator();
                    while (node_enumerator->MoveNext())
                    {
                        auto&& node = node_enumerator->get_Current();
                        
                        node->SineOffset += Engine::get_DeltaTime();
                    }
                }
            }
        }
        for (int32_t i = 0; i < this->particles->get_Length(); i++)
        {
            System::ArrayPtr<NorthernLights::Particle> array = this->particles;
            int32_t num = i;
            array[num].Position.Y = array[num].Position.Y + this->particles[i].Speed * Engine::get_DeltaTime();
        }
    }
    Celeste::Backdrop::Update(scene);
}

void NorthernLights::BeforeRender(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->buffer == nullptr)
    {
        this->buffer = VirtualContent::CreateRenderTarget(u"northern-lights", 320, 180, false, true, 0);
    }
    int32_t vertexCount = 0;
    
    {
        auto strand_enumerator = (this->strands)->GetEnumerator();
        while (strand_enumerator->MoveNext())
        {
            auto&& strand = strand_enumerator->get_Current();
            
            System::SharedPtr<NorthernLights::Node> node = strand->Nodes->idx_get(0);
            for (int32_t i = 1; i < strand->Nodes->get_Count(); i++)
            {
                System::SharedPtr<NorthernLights::Node> node2 = strand->Nodes->idx_get(i);
                float num = System::Math::Min(1.f, (float)i / 4.f) * this->NorthernLightsAlpha;
                float num2 = System::Math::Min(1.f, (float)(strand->Nodes->get_Count() - i) / 4.f) * this->NorthernLightsAlpha;
                float num3 = this->OffsetY + (float)System::Math::Sin((double)node->SineOffset) * 3.f;
                float num4 = this->OffsetY + (float)System::Math::Sin((double)node2->SineOffset) * 3.f;
                this->Set(System::Ref(vertexCount), node->Position.X, node->Position.Y + num3, node->TextureOffset, 1.f, node->Color * (node->BottomAlpha * strand->Alpha * num));
                this->Set(System::Ref(vertexCount), node->Position.X, node->Position.Y - node->Height + num3, node->TextureOffset, 0.05f, node->Color * (node->TopAlpha * strand->Alpha * num));
                this->Set(System::Ref(vertexCount), node2->Position.X, node2->Position.Y - node2->Height + num4, node2->TextureOffset, 0.05f, node2->Color * (node2->TopAlpha * strand->Alpha * num2));
                this->Set(System::Ref(vertexCount), node->Position.X, node->Position.Y + num3, node->TextureOffset, 1.f, node->Color * (node->BottomAlpha * strand->Alpha * num));
                this->Set(System::Ref(vertexCount), node2->Position.X, node2->Position.Y - node2->Height + num4, node2->TextureOffset, 0.05f, node2->Color * (node2->TopAlpha * strand->Alpha * num2));
                this->Set(System::Ref(vertexCount), node2->Position.X, node2->Position.Y + num4, node2->TextureOffset, 1.f, node2->Color * (node2->BottomAlpha * strand->Alpha * num2));
                node = node2;
            }
        }
    }
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->buffer));
    GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Matrix::get_Identity(), this->gradient, this->gradient->get_Length(), nullptr, nullptr);
    Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(0, GFX::Misc->idx_get(u"northernlights")->get_Texture()->Texture);
    Engine::get_Graphics()->get_GraphicsDevice()->get_SamplerStates()->idx_set(0, Microsoft::Xna::Framework::Graphics::SamplerState::LinearWrap);
    GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(Microsoft::Xna::Framework::Matrix::get_Identity(), this->verts, vertexCount, GFX::FxTexture, nullptr);
    bool clear = false;
    GaussianBlur::Blur(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->buffer)), GameplayBuffers::TempA, this->buffer, 0.f, clear, Celeste::GaussianBlur::Samples::Five, 0.25f, Celeste::GaussianBlur::Direction::Vertical, 1.f);
    Draw::get_SpriteBatch()->Begin();
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(scene))->Camera;
    for (int32_t j = 0; j < this->particles->get_Length(); j++)
    {
        Draw::Rect([&]{ auto tmp_0 = Microsoft::Xna::Framework::Vector2(); tmp_0.X = this->mod(this->particles[j].Position.X - camera->get_X() * 0.2f, 320.f); tmp_0.Y = this->mod(this->particles[j].Position.Y - camera->get_Y() * 0.2f, 180.f); return tmp_0; }(), 1.f, 1.f, this->particles[j].Color);
    }
    Draw::get_SpriteBatch()->End();
}

void NorthernLights::Ended(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->buffer != nullptr)
    {
        this->buffer->Dispose();
    }
    this->buffer.reset();
    Celeste::Backdrop::Ended(scene);
}

void NorthernLights::Set(int32_t& vert, float px, float py, float tx, float ty, Microsoft::Xna::Framework::Color color)
{
    this->verts[vert].Color = color;
    this->verts[vert].Position.X = px;
    this->verts[vert].Position.Y = py;
    this->verts[vert].TextureCoordinate.X = tx;
    this->verts[vert].TextureCoordinate.Y = ty;
    vert++;
}

void NorthernLights::Render(System::SharedPtr<Monocle::Scene> scene)
{
    Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->buffer)), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
}

float NorthernLights::mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

NorthernLights::__StaticConstructor__::__StaticConstructor__()
{
    colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"2de079"), Calc::HexToColor(u"62f4f6"), Calc::HexToColor(u"45bc2e"), Calc::HexToColor(u"3856f0")});
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NorthernLights::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::NorthernLights::strands", this->strands);
    result.Add("Celeste::NorthernLights::particles", this->particles);
    result.Add("Celeste::NorthernLights::verts", this->verts);
    result.Add("Celeste::NorthernLights::gradient", this->gradient);
    result.Add("Celeste::NorthernLights::buffer", this->buffer);
}
#endif

} // namespace Celeste
