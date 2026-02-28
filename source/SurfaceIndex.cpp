#include "SurfaceIndex.h"

#include <system/collections/dictionary.h>

#include "Platform.h"
#include "Monocle/Entity.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(954279118u, ::Celeste::SurfaceIndex, ThisTypeBaseTypesInfo);

const System::String SurfaceIndex::Param = u"surface_index";
const int32_t SurfaceIndex::Asphalt = 1;
const int32_t SurfaceIndex::Car = 2;
const int32_t SurfaceIndex::Dirt = 3;
const int32_t SurfaceIndex::Snow = 4;
const int32_t SurfaceIndex::Wood = 5;
const int32_t SurfaceIndex::Girder = 7;
const int32_t SurfaceIndex::Brick = 8;
const int32_t SurfaceIndex::ZipMover = 9;
const int32_t SurfaceIndex::ResortWood = 13;
const int32_t SurfaceIndex::DreamBlockInactive = 11;
const int32_t SurfaceIndex::DreamBlockActive = 12;
const int32_t SurfaceIndex::ResortRoof = 14;
const int32_t SurfaceIndex::ResortSinkingPlatforms = 15;
const int32_t SurfaceIndex::ResortLinens = 17;
const int32_t SurfaceIndex::ResortBoxes = 18;
const int32_t SurfaceIndex::ResortBooks = 19;
const int32_t SurfaceIndex::ClutterDoor = 20;
const int32_t SurfaceIndex::ClutterSwitch = 21;
const int32_t SurfaceIndex::ResortElevator = 22;
const int32_t SurfaceIndex::CliffsideSnow = 23;
const int32_t SurfaceIndex::CliffsideGrass = 25;
const int32_t SurfaceIndex::CliffsideWhiteBlock = 27;
const int32_t SurfaceIndex::Gondola = 28;
const int32_t SurfaceIndex::AuroraGlass = 32;
const int32_t SurfaceIndex::Grass = 33;
const int32_t SurfaceIndex::CassetteBlock = 35;
const int32_t SurfaceIndex::CoreIce = 36;
const int32_t SurfaceIndex::CoreMoltenRock = 37;
const int32_t SurfaceIndex::Glitch = 40;
const int32_t SurfaceIndex::MoonCafe = 42;
const int32_t SurfaceIndex::DreamClouds = 43;
const int32_t SurfaceIndex::Moon = 44;
const int32_t SurfaceIndex::StoneBridge = 6;
const int32_t SurfaceIndex::ResortBasementTile = 16;
const int32_t SurfaceIndex::ResortMagicButton = 21;
System::SharedPtr<System::Collections::Generic::Dictionary<char16_t, int32_t>> SurfaceIndex::TileToIndex;

SurfaceIndex::__StaticConstructor__ SurfaceIndex::s_constructor__;

System::SharedPtr<Platform> SurfaceIndex::GetPlatformByPriority(System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Entity>>> platforms)
{
    System::SharedPtr<Platform> platform;
    
    {
        auto entity_enumerator = (platforms)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            if (System::ObjectExt::Is<Platform>(entity) && (platform == nullptr || (System::AsCast<Celeste::Platform>(entity))->SurfaceSoundPriority > platform->SurfaceSoundPriority))
            {
                platform = (System::AsCast<Celeste::Platform>(entity));
            }
        }
    }
    return platform;
}

SurfaceIndex::__StaticConstructor__::__StaticConstructor__()
{
    TileToIndex = [&]
    {
        auto dictionary_0 = System::MakeObject<System::Collections::Generic::Dictionary<char16_t, int32_t>>();
        dictionary_0->data()[u'1'] = 3;
        dictionary_0->data()[u'3'] = 4;
        dictionary_0->data()[u'4'] = 7;
        dictionary_0->data()[u'5'] = 8;
        dictionary_0->data()[u'6'] = 8;
        dictionary_0->data()[u'7'] = 8;
        dictionary_0->data()[u'8'] = 8;
        dictionary_0->data()[u'9'] = 13;
        dictionary_0->data()[u'a'] = 8;
        dictionary_0->data()[u'b'] = 23;
        dictionary_0->data()[u'c'] = 8;
        dictionary_0->data()[u'd'] = 8;
        dictionary_0->data()[u'e'] = 8;
        dictionary_0->data()[u'f'] = 8;
        dictionary_0->data()[u'g'] = 8;
        dictionary_0->data()[u'h'] = 33;
        dictionary_0->data()[u'i'] = 4;
        dictionary_0->data()[u'j'] = 8;
        dictionary_0->data()[u'k'] = 3;
        dictionary_0->data()[u'l'] = 25;
        dictionary_0->data()[u'm'] = 44;
        dictionary_0->data()[u'n'] = 40;
        dictionary_0->data()[u'o'] = 43;
        return dictionary_0;
    }();
}

} // namespace Celeste
