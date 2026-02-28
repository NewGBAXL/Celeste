#include "GFX.h"

#include <xml/xml_element.h>
#include <xml/xml_document.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/io/path.h>
#include <system/diagnostics/stopwatch.h>
#include <system/console.h>
#include <system/collections/list.h>

#include "PlayerSprite.h"
#include "ParticleTypes.h"
#include "Monocle/VirtualTexture.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/Tileset.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/MTexture.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Autotiler.h"
#include "AnimatedTilesBank.h"


using namespace Monocle;
namespace Celeste {

bool GFX::pr_Loaded = false;
bool GFX::pr_DataLoaded = false;
System::SharedPtr<Monocle::Atlas> GFX::Game;
System::SharedPtr<Monocle::Atlas> GFX::Gui;
System::SharedPtr<Monocle::Atlas> GFX::Opening;
System::SharedPtr<Monocle::Atlas> GFX::Misc;
System::SharedPtr<Monocle::Atlas> GFX::Portraits;
System::SharedPtr<Monocle::Atlas> GFX::ColorGrades;
System::SharedPtr<Monocle::VirtualTexture> GFX::SplashScreen;
System::SharedPtr<Monocle::VirtualTexture> GFX::MagicGlowNoise;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxMountain;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxDistort;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxGlitch;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxGaussianBlur;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxPrimitive;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxDust;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxDither;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxMagicGlow;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxMirrors;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxColorGrading;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::BasicEffect> GFX::FxDebug;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxTexture;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::FxLighting;
System::SharedPtr<Monocle::SpriteBank> GFX::SpriteBank;
System::SharedPtr<Monocle::SpriteBank> GFX::GuiSpriteBank;
System::SharedPtr<Monocle::SpriteBank> GFX::PortraitsSpriteBank;
System::SharedPtr<System::Xml::XmlDocument> GFX::CompleteScreensXml;
System::SharedPtr<Celeste::AnimatedTilesBank> GFX::AnimatedTilesBank;
System::SharedPtr<Monocle::Tileset> GFX::SceneryTiles;
System::SharedPtr<Autotiler> GFX::BGAutotiler;
System::SharedPtr<Autotiler> GFX::FGAutotiler;
const float GFX::PortraitSize = 240.f;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> GFX::Subtract;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> GFX::DestinationTransparencySubtract;

GFX::__StaticConstructor__ GFX::s_constructor__;

bool GFX::get_Loaded()
{
    return pr_Loaded;
}

void GFX::set_Loaded(bool value)
{
    pr_Loaded = value;
}

bool GFX::get_DataLoaded()
{
    return pr_DataLoaded;
}

void GFX::set_DataLoaded(bool value)
{
    pr_DataLoaded = value;
}

void GFX::Load()
{
    if (!GFX::get_Loaded())
    {
        System::SharedPtr<System::Diagnostics::Stopwatch> stopwatch = System::Diagnostics::Stopwatch::StartNew();
        GFX::Game = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Gameplay"), Monocle::Atlas::AtlasDataFormat::Packer);
        GFX::Opening = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Opening"), Monocle::Atlas::AtlasDataFormat::PackerNoAtlas);
        GFX::Gui = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Gui"), Monocle::Atlas::AtlasDataFormat::Packer);
        GFX::GuiSpriteBank = System::MakeObject<Monocle::SpriteBank>(GFX::Gui, System::IO::Path::Combine(u"Graphics", u"SpritesGui.xml"));
        GFX::Misc = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Misc"), Monocle::Atlas::AtlasDataFormat::PackerNoAtlas);
        GFX::Portraits = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Portraits"), Monocle::Atlas::AtlasDataFormat::PackerNoAtlas);
        Draw::Particle = GFX::Game->idx_get(u"util/particle");
        Draw::Pixel = System::MakeObject<MTexture>(GFX::Game->idx_get(u"util/pixel"), 1, 1, 1, 1);
        ParticleTypes::Load();
        GFX::ColorGrades = Atlas::FromDirectory(System::IO::Path::Combine(u"Graphics", u"ColorGrading"));
        GFX::MagicGlowNoise = VirtualContent::CreateTexture(u"glow-noise", 128, 128, Microsoft::Xna::Framework::Color::get_White());
        System::ArrayPtr<Microsoft::Xna::Framework::Color> array = System::MakeArray<Microsoft::Xna::Framework::Color>(GFX::MagicGlowNoise->get_Width() * GFX::MagicGlowNoise->get_Height());
        for (int32_t i = 0; i < array->get_Length(); i++)
        {
            array[i] = Microsoft::Xna::Framework::Color(Calc::NextFloat(Calc::Random), Calc::NextFloat(Calc::Random), Calc::NextFloat(Calc::Random), 0.f);
        }
        GFX::MagicGlowNoise->Texture->SetData<Microsoft::Xna::Framework::Color>(array);
        System::Console::WriteLine(System::String(u" - GFX LOAD: ") + stopwatch->get_ElapsedMilliseconds() + u"ms");
    }
    GFX::set_Loaded(true);
}

void GFX::LoadData()
{
    if (!GFX::get_DataLoaded())
    {
        System::SharedPtr<System::Diagnostics::Stopwatch> stopwatch = System::Diagnostics::Stopwatch::StartNew();
        GFX::PortraitsSpriteBank = System::MakeObject<Monocle::SpriteBank>(GFX::Portraits, System::IO::Path::Combine(u"Graphics", u"Portraits.xml"));
        GFX::SpriteBank = System::MakeObject<Monocle::SpriteBank>(GFX::Game, System::IO::Path::Combine(u"Graphics", u"Sprites.xml"));
        GFX::BGAutotiler = System::MakeObject<Autotiler>(System::IO::Path::Combine(u"Graphics", u"BackgroundTiles.xml"));
        GFX::FGAutotiler = System::MakeObject<Autotiler>(System::IO::Path::Combine(u"Graphics", u"ForegroundTiles.xml"));
        GFX::SceneryTiles = System::MakeObject<Tileset>(GFX::Game->idx_get(u"tilesets/scenery"), 8, 8);
        PlayerSprite::ClearFramesMetadata();
        PlayerSprite::CreateFramesMetadata(u"player");
        PlayerSprite::CreateFramesMetadata(u"player_no_backpack");
        PlayerSprite::CreateFramesMetadata(u"badeline");
        PlayerSprite::CreateFramesMetadata(u"player_badeline");
        PlayerSprite::CreateFramesMetadata(u"player_playback");
        GFX::CompleteScreensXml = Calc::LoadContentXML(System::IO::Path::Combine(u"Graphics", u"CompleteScreens.xml"));
        GFX::AnimatedTilesBank = System::MakeObject<Celeste::AnimatedTilesBank>();
        
        {
            auto obj_enumerator = (Calc::LoadContentXML(System::IO::Path::Combine(u"Graphics", u"AnimatedTiles.xml"))->idx_get(u"Data"))->GetEnumerator();
            while (obj_enumerator->MoveNext())
            {
                auto&& obj = obj_enumerator->get_Current();
                
                System::SharedPtr<System::Xml::XmlElement> xmlElement = System::ExplicitCast<System::Xml::XmlElement>(obj);
                if (xmlElement != nullptr)
                {
                    GFX::AnimatedTilesBank->Add(Calc::Attr(xmlElement, u"name"), Calc::AttrFloat(xmlElement, u"delay", 0.f), Calc::AttrVector2(xmlElement, u"posX", u"posY", Microsoft::Xna::Framework::Vector2::get_Zero()), Calc::AttrVector2(xmlElement, u"origX", u"origY", Microsoft::Xna::Framework::Vector2::get_Zero()), GFX::Game->GetAtlasSubtextures(Calc::Attr(xmlElement, u"path")));
                }
            }
        }
        System::Console::WriteLine(System::String(u" - GFX DATA LOAD: ") + stopwatch->get_ElapsedMilliseconds() + u"ms");
    }
    GFX::set_DataLoaded(true);
}

void GFX::Unload()
{
    if (GFX::get_Loaded())
    {
        GFX::Game->Dispose();
        GFX::Game.reset();
        GFX::Gui->Dispose();
        GFX::Gui.reset();
        GFX::Opening->Dispose();
        GFX::Opening.reset();
        GFX::Misc->Dispose();
        GFX::Misc.reset();
        GFX::ColorGrades->Dispose();
        GFX::ColorGrades.reset();
        GFX::MagicGlowNoise->Dispose();
        GFX::MagicGlowNoise.reset();
        GFX::Portraits->Dispose();
        GFX::Portraits.reset();
    }
    GFX::set_Loaded(false);
}

void GFX::UnloadData()
{
    if (GFX::get_DataLoaded())
    {
        GFX::GuiSpriteBank.reset();
        GFX::PortraitsSpriteBank.reset();
        GFX::SpriteBank.reset();
        GFX::CompleteScreensXml.reset();
        GFX::SceneryTiles.reset();
        GFX::BGAutotiler.reset();
        GFX::FGAutotiler.reset();
    }
    GFX::set_DataLoaded(false);
}

void GFX::LoadEffects()
{
    GFX::FxMountain = GFX::LoadFx(u"MountainRender");
    GFX::FxGaussianBlur = GFX::LoadFx(u"GaussianBlur");
    GFX::FxDistort = GFX::LoadFx(u"Distort");
    GFX::FxDust = GFX::LoadFx(u"Dust");
    GFX::FxPrimitive = GFX::LoadFx(u"Primitive");
    GFX::FxDither = GFX::LoadFx(u"Dither");
    GFX::FxMagicGlow = GFX::LoadFx(u"MagicGlow");
    GFX::FxMirrors = GFX::LoadFx(u"Mirrors");
    GFX::FxColorGrading = GFX::LoadFx(u"ColorGrade");
    GFX::FxGlitch = GFX::LoadFx(u"Glitch");
    GFX::FxTexture = GFX::LoadFx(u"Texture");
    GFX::FxLighting = GFX::LoadFx(u"Lighting");
    GFX::FxDebug = System::MakeObject<Microsoft::Xna::Framework::Graphics::BasicEffect>(Engine::get_Graphics()->get_GraphicsDevice());
}

System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> GFX::LoadFx(System::String name)
{
    return Engine::get_Instance()->get_Content()->Load<System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> >(System::IO::Path::Combine(u"Effects", name));
}

GFX::__StaticConstructor__::__StaticConstructor__()
{
    Subtract = [&]{ auto tmp_0 = System::MakeObject<Microsoft::Xna::Framework::Graphics::BlendState>(); tmp_0->set_ColorSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_ColorDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_ColorBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::ReverseSubtract); tmp_0->set_AlphaSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_AlphaDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_0->set_AlphaBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Add); return tmp_0; }();
    DestinationTransparencySubtract = [&]{ auto tmp_1 = System::MakeObject<Microsoft::Xna::Framework::Graphics::BlendState>(); tmp_1->set_ColorSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_1->set_ColorDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_1->set_ColorBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::ReverseSubtract); tmp_1->set_AlphaSourceBlend(Microsoft::Xna::Framework::Graphics::Blend::Zero); tmp_1->set_AlphaDestinationBlend(Microsoft::Xna::Framework::Graphics::Blend::One); tmp_1->set_AlphaBlendFunction(Microsoft::Xna::Framework::Graphics::BlendFunction::Add); return tmp_1; }();
}

} // namespace Celeste
