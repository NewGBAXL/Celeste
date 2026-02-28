#include "StarfieldWipe.h"

#include <system/scope_guard.h>

#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "GFX.h"
#include "Celeste.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2455751768u, ::Celeste::StarfieldWipe::Star, ThisTypeBaseTypesInfo);

StarfieldWipe::Star::Star(float scale) : X(0), Y(0), Sine(0), SineDistance(0), Speed(0), Scale(0), Rotation(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    (*this).Scale = scale;
    float num = 1.f - scale;
    (*this).X = (float)Calc::Range(Calc::Random, 0, 2920);
    (*this).Y = 1080.f * (0.5f + (float)Calc::Choose(Calc::Random, -1, 1) * num * Calc::Range(Calc::Random, 0.25f, 0.5f));
    (*this).Sine = Calc::NextFloat(Calc::Random, 6.2831855f);
    (*this).SineDistance = scale * 1080.f * 0.05f;
    (*this).Speed = (0.5f + (1.f - (*this).Scale) * 0.5f) * 1920.f * 0.05f;
    (*this).Rotation = Calc::NextFloat(Calc::Random, 6.2831855f);
}

void StarfieldWipe::Star::Update()
{
    (*this).X += (*this).Speed * Engine::get_DeltaTime();
    (*this).Sine += (1.f - (*this).Scale) * 8.f * Engine::get_DeltaTime();
    (*this).Rotation += (1.f - (*this).Scale) * Engine::get_DeltaTime();
}

StarfieldWipe::Star::Star() : X(0), Y(0), Sine(0), SineDistance(0), Speed(0), Scale(0), Rotation(0)
{
}


RTTI_INFO_IMPL_HASH(2396916262u, ::Celeste::StarfieldWipe, ThisTypeBaseTypesInfo);

System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> StarfieldWipe::SubtractBlendmode;

StarfieldWipe::__StaticConstructor__ StarfieldWipe::s_constructor__;

StarfieldWipe::StarfieldWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete /* = nullptr*/)
    : ScreenWipe(scene, wipeIn, onComplete), hasDrawn(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->stars = System::MakeArray<Celeste::StarfieldWipe::Star>(64);
    this->verts = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(1536);
    this->starShape = System::MakeArray<Microsoft::Xna::Framework::Vector2>(5);
    
    for (int32_t i = 0; i < 5; i++)
    {
        this->starShape[i] = Calc::AngleToVector((float)i / 5.f * 6.2831855f, 1.f);
    }
    for (int32_t j = 0; j < this->stars->get_Length(); j++)
    {
        this->stars[j] = StarfieldWipe::Star((float)System::Math::Pow((double)((float)j / (float)this->stars->get_Length()), 5.0));
    }
    for (int32_t k = 0; k < this->verts->get_Length(); k++)
    {
        this->verts[k].Color = (this->WipeIn ? Microsoft::Xna::Framework::Color::get_Black() : Microsoft::Xna::Framework::Color::get_White());
    }
}

void StarfieldWipe::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::ScreenWipe::Update(scene);
    for (int32_t i = 0; i < this->stars->get_Length(); i++)
    {
        this->stars[i].Update();
    }
}

void StarfieldWipe::BeforeRender(System::SharedPtr<Monocle::Scene> scene)
{
    this->hasDrawn = true;
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(Celeste::Celeste::WipeTarget));
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(this->WipeIn ? Microsoft::Xna::Framework::Color::get_White() : Microsoft::Xna::Framework::Color::get_Black());
    if (this->Percent > 0.8f)
    {
        float num = Calc::Map(this->Percent, 0.8f, 1.f, 0.f, 1.f) * 1082.f;
        Draw::get_SpriteBatch()->Begin();
        Draw::Rect(-1.f, (1080.f - num) * 0.5f, 1922.f, num, (!this->WipeIn) ? Microsoft::Xna::Framework::Color::get_White() : Microsoft::Xna::Framework::Color::get_Black());
        Draw::get_SpriteBatch()->End();
    }
    int32_t num2 = 0;
    for (int32_t i = 0; i < this->stars->get_Length(); i++)
    {
        float xPosition = -500.f + System::Math::Modulus(this->stars[i].X,2920.f);
        float yPosition = (float)((double)this->stars[i].Y + System::Math::Sin((double)this->stars[i].Sine) * (double)this->stars[i].SineDistance);
        float scale = (0.1f + this->stars[i].Scale * 0.9f) * 1080.f * 0.8f * Ease::CubeIn(this->Percent);
        this->DrawStar(System::Ref(num2), Microsoft::Xna::Framework::Matrix::CreateRotationZ(this->stars[i].Rotation) * Microsoft::Xna::Framework::Matrix::CreateScale(scale) * Microsoft::Xna::Framework::Matrix::CreateTranslation(xPosition, yPosition, 0.f));
    }
    GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Matrix::get_Identity(), this->verts, this->verts->get_Length(), nullptr, nullptr);
}

void StarfieldWipe::DrawStar(int32_t& index, Microsoft::Xna::Framework::Matrix matrix)
{
    int32_t num = index;
    for (int32_t i = 1; i < this->starShape->get_Length() - 1; i++)
    {
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array = this->verts;
        int32_t num2 = index;
        index = num2 + 1;
        array[num2].Position = Microsoft::Xna::Framework::Vector3(this->starShape[0], 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array2 = this->verts;
        num2 = index;
        index = num2 + 1;
        array2[num2].Position = Microsoft::Xna::Framework::Vector3(this->starShape[i], 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array3 = this->verts;
        num2 = index;
        index = num2 + 1;
        array3[num2].Position = Microsoft::Xna::Framework::Vector3(this->starShape[i + 1], 0.f);
    }
    for (int32_t j = 0; j < 5; j++)
    {
        Microsoft::Xna::Framework::Vector2 vector = this->starShape[j];
        Microsoft::Xna::Framework::Vector2 vector2 = this->starShape[(j + 1) % 5];
        Microsoft::Xna::Framework::Vector2 value = (vector + vector2) * 0.5f + Calc::TurnRight(Calc::SafeNormalize((vector - vector2)));
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array4 = this->verts;
        int32_t num2 = index;
        index = num2 + 1;
        array4[num2].Position = Microsoft::Xna::Framework::Vector3(vector, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array5 = this->verts;
        num2 = index;
        index = num2 + 1;
        array5[num2].Position = Microsoft::Xna::Framework::Vector3(value, 0.f);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array6 = this->verts;
        num2 = index;
        index = num2 + 1;
        array6[num2].Position = Microsoft::Xna::Framework::Vector3(vector2, 0.f);
    }
    for (int32_t k = num; k < num + 24; k++)
    {
        this->verts[k].Position = Microsoft::Xna::Framework::Vector3::Transform(this->verts[k].Position, matrix);
    }
}

void StarfieldWipe::Render(System::SharedPtr<Monocle::Scene> scene)
{
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, StarfieldWipe::SubtractBlendmode, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr, nullptr, Engine::ScreenMatrix);
    if ((this->WipeIn && this->Percent <= 0.01f) || (!this->WipeIn && this->Percent >= 0.99f))
    {
        Draw::Rect(-1.f, -1.f, 1922.f, 1082.f, Microsoft::Xna::Framework::Color::get_White());
    }
    else if (this->hasDrawn)
    {
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(Celeste::Celeste::WipeTarget)), Microsoft::Xna::Framework::Vector2(-1.f, -1.f), Microsoft::Xna::Framework::Color::get_White());
    }
    Draw::get_SpriteBatch()->End();
}

StarfieldWipe::__StaticConstructor__::__StaticConstructor__()
{
    SubtractBlendmode = [&]{ auto tmp_0 = System::MakeObject<Microsoft::Xna::Framework::Graphics::BlendState>(); tmp_0->set_ColorSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_ColorDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_ColorBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::ReverseSubtract); tmp_0->set_AlphaSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_AlphaDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_AlphaBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Add); return tmp_0; }();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StarfieldWipe::GetSharedMembers(System::Object::shared_members_type& result) const
{
    ScreenWipe::GetSharedMembers(result);
    
    result.Add("Celeste::StarfieldWipe::stars", this->stars);
    result.Add("Celeste::StarfieldWipe::verts", this->verts);
    result.Add("Celeste::StarfieldWipe::starShape", this->starShape);
}
#endif

} // namespace Celeste
