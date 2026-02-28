#pragma once

#include <system/array.h>
#include <cstdint>

#include "BinaryPacker.h"
#include "AreaKey.h"

namespace Celeste
{
class AreaData;
class Backdrop;
class EntityData;
class Level;
class LevelData;
class ModeProperties;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200036E RID: 878
class MapData : public System::Object
{
    typedef MapData ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String get_Filename();
    System::String get_Filepath();
    Microsoft::Xna::Framework::Rectangle get_TileBounds();
    int32_t get_LoadSeed();
    int32_t get_LevelCount();
    
    AreaKey Area;
    System::SharedPtr<AreaData> Data;
    System::SharedPtr<ModeProperties> ModeData;
    int32_t DetectedStrawberries;
    bool DetectedRemixNotes;
    bool DetectedHeartGem;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LevelData>>> Levels;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>> Filler;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<EntityData>>> Strawberries;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<EntityData>>> Goldenberries;
    Microsoft::Xna::Framework::Color BackgroundColor;
    System::SharedPtr<BinaryPacker::Element> Foreground;
    System::SharedPtr<BinaryPacker::Element> Background;
    Microsoft::Xna::Framework::Rectangle Bounds;
    
    MapData(AreaKey area);
    
    System::SharedPtr<LevelData> GetTransitionTarget(System::SharedPtr<Level> level, Microsoft::Xna::Framework::Vector2 position);
    bool CanTransitionTo(System::SharedPtr<Level> level, Microsoft::Xna::Framework::Vector2 position);
    void Reload();
    System::ArrayPtr<int32_t> GetStrawberries(int32_t& total);
    System::SharedPtr<LevelData> StartLevel();
    System::SharedPtr<LevelData> GetAt(Microsoft::Xna::Framework::Vector2 at);
    System::SharedPtr<LevelData> Get(System::String levelName);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Backdrop>>> CreateBackdrops(System::SharedPtr<BinaryPacker::Element> data);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    void Load();
    System::SharedPtr<Backdrop> ParseBackdrop(System::SharedPtr<BinaryPacker::Element> child, System::SharedPtr<BinaryPacker::Element> above);
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> ParseLevelsList(System::String list);
    
};

} // namespace Celeste


