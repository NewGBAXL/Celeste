#include "DisplacementRenderer.h"

#include <system/object_ext.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>

#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Component.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "HeatWave.h"
#include "GFX.h"
#include "GameplayBuffers.h"
#include "FakeWall.h"
#include "Distort.h"
#include "DisplacementRenderHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3118282301u, ::Celeste::DisplacementRenderer::Burst, ThisTypeBaseTypesInfo);

DisplacementRenderer::Burst::Burst(System::SharedPtr<Monocle::MTexture> texture, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 origin, float duration)
    : Duration(0), Percent(0), ScaleFrom(0), ScaleTo(1.f), AlphaFrom(1.f), AlphaTo(0), WorldClipPadding(0)
{
    this->Texture = texture;
    this->Position = position;
    this->Origin = origin;
    this->Duration = duration;
}

void DisplacementRenderer::Burst::Update()
{
    this->Percent += Engine::get_DeltaTime() / this->Duration;
}

void DisplacementRenderer::Burst::Render()
{
    Microsoft::Xna::Framework::Vector2 vector = this->Position;
    if (this->Follow != nullptr)
    {
        vector += this->Follow->Position;
    }
    float scale;
    if (this->AlphaEaser != nullptr)
    {
        scale = this->AlphaFrom + (this->AlphaTo - this->AlphaFrom) * this->AlphaEaser(this->Percent);
    }
    else
    {
        scale = this->AlphaFrom + (this->AlphaTo - this->AlphaFrom) * this->Percent;
    }
    float num;
    if (this->ScaleEaser != nullptr)
    {
        num = this->ScaleFrom + (this->ScaleTo - this->ScaleFrom) * this->ScaleEaser(this->Percent);
    }
    else
    {
        num = this->ScaleFrom + (this->ScaleTo - this->ScaleFrom) * this->Percent;
    }
    Microsoft::Xna::Framework::Vector2 origin = this->Origin;
    Microsoft::Xna::Framework::Rectangle clip(0, 0, this->Texture->get_Width(), this->Texture->get_Height());
    if (this->WorldClipCollider != nullptr)
    {
        this->WorldClipRect = System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->WorldClipCollider->get_Bounds());
    }
    if (this->WorldClipRect != nullptr)
    {
        Microsoft::Xna::Framework::Rectangle value = this->WorldClipRect.get_Value();
        value.X -= 1 + this->WorldClipPadding;
        value.Y -= 1 + this->WorldClipPadding;
        value.Width += 1 + this->WorldClipPadding * 2;
        value.Height += 1 + this->WorldClipPadding * 2;
        float num2 = vector.X - origin.X * num;
        if (num2 < (float)value.get_Left())
        {
            int32_t num3 = (int32_t)(((float)value.get_Left() - num2) / num);
            origin.X -= (float)num3;
            clip.X = num3;
            clip.Width -= num3;
        }
        float num4 = vector.Y - origin.Y * num;
        if (num4 < (float)value.get_Top())
        {
            int32_t num5 = (int32_t)(((float)value.get_Top() - num4) / num);
            origin.Y -= (float)num5;
            clip.Y = num5;
            clip.Height -= num5;
        }
        float num6 = vector.X + ((float)this->Texture->get_Width() - origin.X) * num;
        if (num6 > (float)value.get_Right())
        {
            int32_t num7 = (int32_t)((num6 - (float)value.get_Right()) / num);
            clip.Width -= num7;
        }
        float num8 = vector.Y + ((float)this->Texture->get_Height() - origin.Y) * num;
        if (num8 > (float)value.get_Bottom())
        {
            int32_t num9 = (int32_t)((num8 - (float)value.get_Bottom()) / num);
            clip.Height -= num9;
        }
    }
    this->Texture->Draw(vector, origin, Microsoft::Xna::Framework::Color::get_White() * scale, Microsoft::Xna::Framework::Vector2::get_One() * num, 0.f, clip);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DisplacementRenderer::Burst::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::DisplacementRenderer::Burst::Texture", this->Texture);
    result.Add("Celeste::DisplacementRenderer::Burst::Follow", this->Follow);
    result.Add("Celeste::DisplacementRenderer::Burst::Position", this->Position);
    result.Add("Celeste::DisplacementRenderer::Burst::Origin", this->Origin);
    result.Add("Celeste::DisplacementRenderer::Burst::ScaleEaser", this->ScaleEaser);
    result.Add("Celeste::DisplacementRenderer::Burst::AlphaEaser", this->AlphaEaser);
    result.Add("Celeste::DisplacementRenderer::Burst::WorldClipRect", this->WorldClipRect);
    result.Add("Celeste::DisplacementRenderer::Burst::WorldClipCollider", this->WorldClipCollider);
}
#endif


RTTI_INFO_IMPL_HASH(3669084739u, ::Celeste::DisplacementRenderer, ThisTypeBaseTypesInfo);

bool DisplacementRenderer::HasDisplacement(System::SharedPtr<Monocle::Scene> scene)
{
    return this->points->get_Count() > 0 || scene->get_Tracker()->GetComponent<System::SharedPtr<DisplacementRenderHook> >() != nullptr || (System::AsCast<Celeste::Level>(scene))->Foreground->Get<System::SharedPtr<HeatWave> >() != nullptr;
}

System::SharedPtr<DisplacementRenderer::Burst> DisplacementRenderer::Add(System::SharedPtr<DisplacementRenderer::Burst> point)
{
    this->points->Add(point);
    return point;
}

System::SharedPtr<DisplacementRenderer::Burst> DisplacementRenderer::Remove(System::SharedPtr<DisplacementRenderer::Burst> point)
{
    this->points->Remove(point);
    return point;
}

System::SharedPtr<DisplacementRenderer::Burst> DisplacementRenderer::AddBurst(Microsoft::Xna::Framework::Vector2 position, float duration, float radiusFrom, float radiusTo, float alpha /* = 1.f*/, Monocle::Ease::Easer alphaEaser /* = nullptr*/, Monocle::Ease::Easer radiusEaser /* = nullptr*/)
{
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"util/displacementcircle");
    return this->Add([&]{ auto tmp_0 = System::MakeObject<DisplacementRenderer::Burst>(mtexture, position, mtexture->get_Center(), duration); tmp_0->ScaleFrom = radiusFrom / (float)(mtexture->get_Width() / 2); tmp_0->ScaleTo = radiusTo / (float)(mtexture->get_Width() / 2); tmp_0->AlphaFrom = alpha; tmp_0->AlphaTo = 0.f; tmp_0->AlphaEaser = alphaEaser; return tmp_0; }());
}

void DisplacementRenderer::Update(System::SharedPtr<Monocle::Scene> scene)
{
    this->timer += Engine::get_DeltaTime();
    for (int32_t i = this->points->get_Count() - 1; i >= 0; i--)
    {
        if (this->points->idx_get(i)->Percent >= 1.f)
        {
            this->points->RemoveAt(i);
        }
        else
        {
            this->points->idx_get(i)->Update();
        }
    }
}

void DisplacementRenderer::Clear()
{
    this->points->Clear();
}

void DisplacementRenderer::BeforeRender(System::SharedPtr<Monocle::Scene> scene)
{
    Distort::set_WaterSine(this->timer * 16.f);
    Distort::set_WaterCameraY((float)((int32_t)System::Math::Floor(System::ExplicitCast<double>((System::AsCast<Celeste::Level>(scene))->Camera->Y))));
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(scene))->Camera;
    Microsoft::Xna::Framework::Color color(0.5f, 0.5f, 0.f, 1.f);
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(GameplayBuffers::Displacement->Target);
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(color);
    if (this->Enabled)
    {
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::Default, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, camera->get_Matrix());
        System::SharedPtr<HeatWave> heatWave = (System::AsCast<Celeste::Level>(scene))->Foreground->Get<System::SharedPtr<HeatWave> >();
        if (heatWave != nullptr)
        {
            heatWave->RenderDisplacement(System::AsCast<Celeste::Level>(scene));
        }
        
        {
            auto component_enumerator = (scene->get_Tracker()->GetComponents<System::SharedPtr<DisplacementRenderHook> >())->GetEnumerator();
            while (component_enumerator->MoveNext())
            {
                auto&& component = component_enumerator->get_Current();
                
                System::SharedPtr<DisplacementRenderHook> displacementRenderHook = System::ExplicitCast<Celeste::DisplacementRenderHook>(component);
                if (displacementRenderHook->Visible && displacementRenderHook->RenderDisplacement != nullptr)
                {
                    displacementRenderHook->RenderDisplacement();
                }
            }
        }
        
        {
            auto burst_enumerator = (this->points)->GetEnumerator();
            while (burst_enumerator->MoveNext())
            {
                auto&& burst = burst_enumerator->get_Current();
                
                burst->Render();
            }
        }
        
        {
            auto entity_enumerator = (scene->get_Tracker()->GetEntities<System::SharedPtr<FakeWall> >())->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                Draw::Rect(entity->get_X(), entity->get_Y(), entity->get_Width(), entity->get_Height(), color);
            }
        }
        Draw::get_SpriteBatch()->End();
    }
}

DisplacementRenderer::DisplacementRenderer() : Enabled(true), timer(0)
    , points(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<DisplacementRenderer::Burst>>>())
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DisplacementRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Renderer::GetSharedMembers(result);
    
    result.Add("Celeste::DisplacementRenderer::points", this->points);
}
#endif

} // namespace Celeste
