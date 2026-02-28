#pragma once

#include <system/string.h>
#include <cstdint>

namespace Celeste
{
class Platform;
} // namespace Celeste
namespace Monocle
{
class Entity;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000387 RID: 903
class SurfaceIndex : public System::Object
{
    typedef SurfaceIndex ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Param;
    static const int32_t Asphalt;
    static const int32_t Car;
    static const int32_t Dirt;
    static const int32_t Snow;
    static const int32_t Wood;
    static const int32_t Girder;
    static const int32_t Brick;
    static const int32_t ZipMover;
    static const int32_t ResortWood;
    static const int32_t DreamBlockInactive;
    static const int32_t DreamBlockActive;
    static const int32_t ResortRoof;
    static const int32_t ResortSinkingPlatforms;
    static const int32_t ResortLinens;
    static const int32_t ResortBoxes;
    static const int32_t ResortBooks;
    static const int32_t ClutterDoor;
    static const int32_t ClutterSwitch;
    static const int32_t ResortElevator;
    static const int32_t CliffsideSnow;
    static const int32_t CliffsideGrass;
    static const int32_t CliffsideWhiteBlock;
    static const int32_t Gondola;
    static const int32_t AuroraGlass;
    static const int32_t Grass;
    static const int32_t CassetteBlock;
    static const int32_t CoreIce;
    static const int32_t CoreMoltenRock;
    static const int32_t Glitch;
    static const int32_t MoonCafe;
    static const int32_t DreamClouds;
    static const int32_t Moon;
    static const int32_t StoneBridge;
    static const int32_t ResortBasementTile;
    static const int32_t ResortMagicButton;
    static System::SharedPtr<System::Collections::Generic::Dictionary<char16_t, int32_t>> TileToIndex;
    
    static System::SharedPtr<Platform> GetPlatformByPriority(System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Entity>>> platforms);
    
private:

    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


