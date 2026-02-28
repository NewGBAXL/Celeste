#include "Poem.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "Tags.h"
#include "OVR.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/PixelFontSize.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "MagicGlow.h"
#include "GFX.h"
#include "GaussianBlur.h"
#include "BeforeRenderHook.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(553189366u, ::Celeste::Poem::Particle, ThisTypeBaseTypesInfo);

void Poem::Particle::Reset(float percent)
{
    (*this).Direction = Calc::AngleToVector(Calc::NextFloat(Calc::Random, 6.2831855f), 1.f);
    (*this).Percent = percent;
    (*this).Duration = 0.5f + Calc::NextFloat(Calc::Random) * 0.5f;
}

Poem::Particle::Particle() : Percent(0), Duration(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Poem::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Poem::Particle::Direction", this->Direction);
}
#endif


RTTI_INFO_IMPL_HASH(1434545200u, ::Celeste::Poem, ThisTypeBaseTypesInfo);

const float Poem::textScale = 1.5f;
System::ArrayPtr<Microsoft::Xna::Framework::Color> Poem::colors;

Poem::__StaticConstructor__ Poem::s_constructor__;

Microsoft::Xna::Framework::Color Poem::get_Color()
{
    return pr_Color;
}

void Poem::set_Color(Microsoft::Xna::Framework::Color value)
{
    pr_Color = value;
}

Poem::Poem(System::String text, int32_t heartIndex, float heartAlpha) : Alpha(1.f), TextAlpha(1.f), ParticleSpeed(1.f)
    , Shake(0), timer(0), disposed(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<Celeste::Poem::Particle>(80);
    
    if (text != nullptr)
    {
        this->text = ActiveFont::get_FontSize()->AutoNewline(text, 1024);
    }
    this->set_Color(Poem::colors[heartIndex]);
    this->Heart = GFX::GuiSpriteBank->Create(System::String(u"heartgem") + heartIndex);
    this->Heart->Play(u"spin", false, false);
    this->Heart->Position = Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) * 0.5f;
    this->Heart->Color = Microsoft::Xna::Framework::Color::get_White() * heartAlpha;
    int32_t num = System::Math::Min(1920, Engine::get_ViewWidth());
    int32_t num2 = System::Math::Min(1080, Engine::get_ViewHeight());
    this->poem = VirtualContent::CreateRenderTarget(u"poem-a", num, num2, false, true, 0);
    this->smoke = VirtualContent::CreateRenderTarget(u"poem-b", num / 2, num2 / 2, false, true, 0);
    this->temp = VirtualContent::CreateRenderTarget(u"poem-c", num / 2, num2 / 2, false, true, 0);
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::FrozenUpdate)));
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&Poem::BeforeRender, this))));
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->particles[i].Reset(Calc::NextFloat(Calc::Random));
    }
}

void Poem::Dispose()
{
    if (!this->disposed)
    {
        this->poem->Dispose();
        this->smoke->Dispose();
        this->temp->Dispose();
        Monocle::Entity::RemoveSelf();
        this->disposed = true;
    }
}

void Poem::DrawPoem(Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Color color)
{
    System::SharedPtr<MTexture> mtexture = GFX::Gui->idx_get(u"poemside");
    float num = ActiveFont::Measure(this->text).X * 1.5f;
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2(960.f, 540.f) + offset;
    mtexture->DrawCentered(vector - Microsoft::Xna::Framework::Vector2::get_UnitX() * (num / 2.f + 64.f), color);
    ActiveFont::Draw(this->text, vector, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 1.5f, color);
    mtexture->DrawCentered(vector + Microsoft::Xna::Framework::Vector2::get_UnitX() * (num / 2.f + 64.f), color);
}

void Poem::Update()
{
    this->timer += Engine::get_DeltaTime();
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        System::ArrayPtr<Poem::Particle> array = this->particles;
        int32_t num = i;
        array[num].Percent = array[num].Percent + Engine::get_DeltaTime() / this->particles[i].Duration * this->ParticleSpeed;
        if (this->particles[i].Percent > 1.f)
        {
            this->particles[i].Reset(0.f);
        }
    }
    this->Heart->Update();
}

void Poem::BeforeRender()
{
    if (this->disposed)
    {
        return;
    }
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->poem));
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
    Microsoft::Xna::Framework::Matrix transformMatrix = Microsoft::Xna::Framework::Matrix::CreateScale((float)this->poem->get_Width() / 1920.f);
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr, nullptr, transformMatrix);
    this->Heart->Position = this->Offset + Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) * 0.5f;
    this->Heart->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + this->Shake * 0.1f);
    System::SharedPtr<MTexture> mtexture = OVR::Atlas->idx_get(u"snow");
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        Poem::Particle particle = this->particles[i];
        float num = Ease::SineIn(particle.Percent);
        Microsoft::Xna::Framework::Vector2 position = this->Heart->Position + particle.Direction * (1.f - num) * 1920.f;
        float x = 1.f + num * 2.f;
        float y = 0.25f * (0.25f + (1.f - num) * 0.75f);
        float scale = 1.f - num;
        mtexture->DrawCentered(position, this->get_Color() * scale, Microsoft::Xna::Framework::Vector2(x, y), Calc::Angle((-particle.Direction)));
    }
    this->Heart->Position += Microsoft::Xna::Framework::Vector2(Calc::Range(Calc::Random, -1.f, 1.f), Calc::Range(Calc::Random, -1.f, 1.f)) * 16.f * this->Shake;
    this->Heart->Render();
    if (!System::String::IsNullOrEmpty(this->text))
    {
        this->DrawPoem(this->Offset + Microsoft::Xna::Framework::Vector2(-2.f, 0.f), Microsoft::Xna::Framework::Color::get_Black() * this->TextAlpha);
        this->DrawPoem(this->Offset + Microsoft::Xna::Framework::Vector2(2.f, 0.f), Microsoft::Xna::Framework::Color::get_Black() * this->TextAlpha);
        this->DrawPoem(this->Offset + Microsoft::Xna::Framework::Vector2(0.f, -2.f), Microsoft::Xna::Framework::Color::get_Black() * this->TextAlpha);
        this->DrawPoem(this->Offset + Microsoft::Xna::Framework::Vector2(0.f, 2.f), Microsoft::Xna::Framework::Color::get_Black() * this->TextAlpha);
        this->DrawPoem(this->Offset + Microsoft::Xna::Framework::Vector2::get_Zero(), this->get_Color() * this->TextAlpha);
    }
    Draw::get_SpriteBatch()->End();
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->smoke));
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
    MagicGlow::Render(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->poem)), this->timer, -1.f, Microsoft::Xna::Framework::Matrix::CreateScale(0.5f));
    GaussianBlur::Blur(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->smoke)), this->temp, this->smoke, 0.f, true, Celeste::GaussianBlur::Samples::Nine, 1.f, Celeste::GaussianBlur::Direction::Both, 1.f);
}

void Poem::Render()
{
    if (this->disposed || Monocle::Entity::get_Scene()->Paused)
    {
        return;
    }
    float num = 1920.f / (float)this->poem->get_Width();
    Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->smoke)), Microsoft::Xna::Framework::Vector2::get_Zero(), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->smoke->get_Bounds()), Microsoft::Xna::Framework::Color::get_White() * 0.3f * this->Alpha, 0.f, Microsoft::Xna::Framework::Vector2::get_Zero(), num * 2.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
    Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->poem)), Microsoft::Xna::Framework::Vector2::get_Zero(), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->poem->get_Bounds()), Microsoft::Xna::Framework::Color::get_White() * this->Alpha, 0.f, Microsoft::Xna::Framework::Vector2::get_Zero(), num, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
}

void Poem::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    this->Dispose();
}

void Poem::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::SceneEnd(scene);
    this->Dispose();
}

Poem::__StaticConstructor__::__StaticConstructor__()
{
    colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"8cc7fa"), Calc::HexToColor(u"ff668a"), Calc::HexToColor(u"fffc24"), Calc::HexToColor(u"ffffff")});
}

Poem::~Poem()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Poem::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Poem::Offset", this->Offset);
    result.Add("Celeste::Poem::Heart", this->Heart);
    result.Add("Celeste::Poem::pr_Color", this->pr_Color);
    result.Add("Celeste::Poem::poem", this->poem);
    result.Add("Celeste::Poem::smoke", this->smoke);
    result.Add("Celeste::Poem::temp", this->temp);
    result.Add("Celeste::Poem::particles", this->particles);
}
#endif

} // namespace Celeste
