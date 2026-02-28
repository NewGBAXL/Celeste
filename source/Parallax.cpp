#include "Parallax.h"

#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3123339424u, ::Celeste::Parallax, ThisTypeBaseTypesInfo);

Parallax::Parallax(System::SharedPtr<Monocle::MTexture> texture)
    : CameraOffset(Microsoft::Xna::Framework::Vector2::get_Zero())
    , BlendState(Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend), DoFadeIn(false), Alpha(1.f)
    , fadeIn(1.f)
{
    this->Name = texture->AtlasPath;
    this->Texture = texture;
}

void Parallax::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Backdrop::Update(scene);
    this->Position += this->Speed * Engine::get_DeltaTime();
    this->Position += this->WindMultiplier * (System::AsCast<Celeste::Level>(scene))->Wind * Engine::get_DeltaTime();
    if (this->DoFadeIn)
    {
        this->fadeIn = Calc::Approach(this->fadeIn, (float)(this->Visible ? 1 : 0), Engine::get_DeltaTime());
        return;
    }
    this->fadeIn = (float)(this->Visible ? 1 : 0);
}

void Parallax::Render(System::SharedPtr<Monocle::Scene> scene)
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::Floor(((System::AsCast<Celeste::Level>(scene))->Camera->Position + this->CameraOffset));
    Microsoft::Xna::Framework::Vector2 vector2 = Calc::Floor((this->Position - vector * this->Scroll));
    float num = this->fadeIn * this->Alpha * this->FadeAlphaMultiplier;
    if (this->FadeX != nullptr)
    {
        num *= this->FadeX->Value(vector.X + 160.f);
    }
    if (this->FadeY != nullptr)
    {
        num *= this->FadeY->Value(vector.Y + 90.f);
    }
    Microsoft::Xna::Framework::Color color = this->Color;
    if (num < 1.f)
    {
        color *= num;
    }
    if (color.get_A() > 1)
    {
        if (this->LoopX)
        {
            while (vector2.X < 0.f)
            {
                vector2.X += (float)this->Texture->get_Width();
            }
            while (vector2.X > 0.f)
            {
                vector2.X -= (float)this->Texture->get_Width();
            }
        }
        if (this->LoopY)
        {
            while (vector2.Y < 0.f)
            {
                vector2.Y += (float)this->Texture->get_Height();
            }
            while (vector2.Y > 0.f)
            {
                vector2.Y -= (float)this->Texture->get_Height();
            }
        }
        Microsoft::Xna::Framework::Graphics::SpriteEffects flip = Microsoft::Xna::Framework::Graphics::SpriteEffects::None;
        if (this->FlipX && this->FlipY)
        {
            flip = (Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipHorizontally | Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipVertically);
        }
        else if (this->FlipX)
        {
            flip = Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipHorizontally;
        }
        else if (this->FlipY)
        {
            flip = Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipVertically;
        }
        for (float num2 = vector2.X; num2 < 320.f; num2 += (float)this->Texture->get_Width())
        {
            for (float num3 = vector2.Y; num3 < 180.f; num3 += (float)this->Texture->get_Height())
            {
                this->Texture->Draw(Microsoft::Xna::Framework::Vector2(num2, num3), Microsoft::Xna::Framework::Vector2::get_Zero(), color, 1.f, 0.f, flip);
                if (!this->LoopY)
                {
                    break;
                }
            }
            if (!this->LoopX)
            {
                break;
            }
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Parallax::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Backdrop::GetSharedMembers(result);
    
    result.Add("Celeste::Parallax::CameraOffset", this->CameraOffset);
    result.Add("Celeste::Parallax::BlendState", this->BlendState);
    result.Add("Celeste::Parallax::Texture", this->Texture);
}
#endif

} // namespace Celeste
