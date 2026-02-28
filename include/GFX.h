#pragma once

#include <system/constraints.h>
#include <system/collections/ienumerator.h>
#include <system/array.h>
#include <cstdint>

#include "Monocle/Engine.h"

namespace Celeste
{
class AnimatedTilesBank;
class Autotiler;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class BasicEffect;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Atlas;
class Engine;
class SpriteBank;
class Tileset;
class VirtualTexture;
} // namespace Monocle
namespace System
{
namespace Xml
{
class XmlDocument;
} // namespace Xml
} // namespace System

namespace Celeste {

// Token: 0x0200035B RID: 859
class GFX
{
    typedef GFX ThisType;
    
public:

    static bool get_Loaded();
    static bool get_DataLoaded();
    
    static System::SharedPtr<Monocle::Atlas> Game;
    static System::SharedPtr<Monocle::Atlas> Gui;
    static System::SharedPtr<Monocle::Atlas> Opening;
    static System::SharedPtr<Monocle::Atlas> Misc;
    static System::SharedPtr<Monocle::Atlas> Portraits;
    static System::SharedPtr<Monocle::Atlas> ColorGrades;
    static System::SharedPtr<Monocle::VirtualTexture> SplashScreen;
    static System::SharedPtr<Monocle::VirtualTexture> MagicGlowNoise;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxMountain;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxDistort;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxGlitch;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxGaussianBlur;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxPrimitive;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxDust;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxDither;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxMagicGlow;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxMirrors;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxColorGrading;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::BasicEffect> FxDebug;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxTexture;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> FxLighting;
    static System::SharedPtr<Monocle::SpriteBank> SpriteBank;
    static System::SharedPtr<Monocle::SpriteBank> GuiSpriteBank;
    static System::SharedPtr<Monocle::SpriteBank> PortraitsSpriteBank;
    static System::SharedPtr<System::Xml::XmlDocument> CompleteScreensXml;
    static System::SharedPtr<Celeste::AnimatedTilesBank> AnimatedTilesBank;
    static System::SharedPtr<Monocle::Tileset> SceneryTiles;
    static System::SharedPtr<Autotiler> BGAutotiler;
    static System::SharedPtr<Autotiler> FGAutotiler;
    static const float PortraitSize;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> Subtract;
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> DestinationTransparencySubtract;
    
    static void Load();
    static void LoadData();
    static void Unload();
    static void UnloadData();
    static void LoadEffects();
    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> LoadFx(System::String name);
    template <typename T>
    static void DrawVertices(Microsoft::Xna::Framework::Matrix matrix, System::ArrayPtr<T> vertices, int32_t vertexCount, System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> effect = nullptr, System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> blendState = nullptr)
    {
        assert_is_cs_struct(T);
        typedef Microsoft::Xna::Framework::Graphics::IVertexType BaseT_IVertexType;
        assert_is_base_of(BaseT_IVertexType, T);
        
        System::SharedPtr<System::Object> obj = (effect != nullptr) ? effect : GFX::FxPrimitive;
        System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> blendState2 = (blendState != nullptr) ? blendState : Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend;
        Microsoft::Xna::Framework::Vector2 vector((float)Monocle::Engine::get_Graphics()->get_GraphicsDevice()->get_Viewport().get_Width(), (float)Monocle::Engine::get_Graphics()->get_GraphicsDevice()->get_Viewport().get_Height());
        matrix *= Microsoft::Xna::Framework::Matrix::CreateScale(1.f / vector.X * 2.f, -(1.f / vector.Y) * 2.f, 1.f);
        matrix *= Microsoft::Xna::Framework::Matrix::CreateTranslation(-1.f, 1.f, 0.f);
        Monocle::Engine::get_Instance()->get_GraphicsDevice()->set_RasterizerState(Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone);
        Monocle::Engine::get_Instance()->get_GraphicsDevice()->set_BlendState(blendState2);
        System::SharedPtr<System::Object> obj2 = obj;
        obj2->Parameters->idx_get(u"World")->SetValue(matrix);
        
        {
            auto effectPass_enumerator = (obj2->CurrentTechnique->Passes)->GetEnumerator();
            while (effectPass_enumerator->MoveNext())
            {
                auto&& effectPass = effectPass_enumerator->get_Current();
                
                effectPass->Apply();
                Monocle::Engine::get_Instance()->get_GraphicsDevice()->template DrawUserPrimitives<T>(Microsoft::Xna::Framework::Graphics::PrimitiveType::TriangleList, vertices, 0, vertexCount / 3);
            }
        }
    }
    
    template <typename T>
    static void DrawIndexedVertices(Microsoft::Xna::Framework::Matrix matrix, System::ArrayPtr<T> vertices, int32_t vertexCount, System::ArrayPtr<int32_t> indices, int32_t primitiveCount, System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> effect = nullptr, System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> blendState = nullptr)
    {
        assert_is_cs_struct(T);
        typedef Microsoft::Xna::Framework::Graphics::IVertexType BaseT_IVertexType;
        assert_is_base_of(BaseT_IVertexType, T);
        
        System::SharedPtr<System::Object> obj = (effect != nullptr) ? effect : GFX::FxPrimitive;
        System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> blendState2 = (blendState != nullptr) ? blendState : Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend;
        Microsoft::Xna::Framework::Vector2 vector((float)Monocle::Engine::get_Graphics()->get_GraphicsDevice()->get_Viewport().get_Width(), (float)Monocle::Engine::get_Graphics()->get_GraphicsDevice()->get_Viewport().get_Height());
        matrix *= Microsoft::Xna::Framework::Matrix::CreateScale(1.f / vector.X * 2.f, -(1.f / vector.Y) * 2.f, 1.f);
        matrix *= Microsoft::Xna::Framework::Matrix::CreateTranslation(-1.f, 1.f, 0.f);
        Monocle::Engine::get_Instance()->get_GraphicsDevice()->set_RasterizerState(Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone);
        Monocle::Engine::get_Instance()->get_GraphicsDevice()->set_BlendState(blendState2);
        System::SharedPtr<System::Object> obj2 = obj;
        obj2->Parameters->idx_get(u"World")->SetValue(matrix);
        
        {
            auto effectPass_enumerator = (obj2->CurrentTechnique->Passes)->GetEnumerator();
            while (effectPass_enumerator->MoveNext())
            {
                auto&& effectPass = effectPass_enumerator->get_Current();
                
                effectPass->Apply();
                Monocle::Engine::get_Instance()->get_GraphicsDevice()->template DrawUserIndexedPrimitives<T>(Microsoft::Xna::Framework::Graphics::PrimitiveType::TriangleList, vertices, 0, vertexCount, indices, 0, primitiveCount);
            }
        }
    }
    
    
private:

    static bool pr_Loaded;
    
    static void set_Loaded(bool value);
    
    static bool pr_DataLoaded;
    
    static void set_DataLoaded(bool value);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
public:
    GFX() = delete;
};

} // namespace Celeste


