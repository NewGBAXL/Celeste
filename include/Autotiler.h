#pragma once

#include <system/array.h>
#include <cstdint>

namespace Celeste
{
class AnimatedTiles;
} // namespace Celeste
namespace Monocle
{
class MTexture;
class TileGrid;
class Tileset;
template <typename> class VirtualMap;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
} // namespace Collections
namespace Xml
{
class XmlElement;
} // namespace Xml
} // namespace System

namespace Celeste {

// Token: 0x020002E4 RID: 740
class Autotiler : public System::Object
{
    typedef Autotiler ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Masked;
    class Tiles;
    
public:

    class Generated : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Generated ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Monocle::TileGrid> TileGrid;
        System::SharedPtr<AnimatedTiles> SpriteOverlay;
        
        Generated();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Behaviour : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Behaviour ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        bool PaddingIgnoreOutOfLevel;
        bool EdgesIgnoreOutOfLevel;
        bool EdgesExtend;
        
        Behaviour();
        
    };
    
    
private:

    class TerrainType : public System::Object
    {
        typedef TerrainType ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        char16_t ID;
        System::SharedPtr<System::Collections::Generic::HashSet<char16_t>> Ignores;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Celeste::Autotiler::Masked>>> Masked;
        System::SharedPtr<Autotiler::Tiles> Center;
        System::SharedPtr<Autotiler::Tiles> Padded;
        
        TerrainType(char16_t id);
        
        bool Ignore(char16_t c);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Masked : public System::Object
    {
        typedef Masked ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::ArrayPtr<uint8_t> Mask;
        System::SharedPtr<Celeste::Autotiler::Tiles> Tiles;
        
        Masked();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Tiles : public System::Object
    {
        typedef Tiles ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> Textures;
        System::SharedPtr<System::Collections::Generic::List<System::String>> OverlapSprites;
        bool HasOverlays;
        
        Tiles();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>> LevelBounds;
    
    Autotiler(System::String filename);
    
    static int32_t _anonymous_method_0(System::SharedPtr<Autotiler::Masked> a, System::SharedPtr<Autotiler::Masked> b);
    Autotiler::Generated GenerateMap(System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, bool paddingIgnoreOutOfLevel);
    Autotiler::Generated GenerateMap(System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, Autotiler::Behaviour behaviour);
    Autotiler::Generated GenerateBox(char16_t id, int32_t tilesX, int32_t tilesY);
    Autotiler::Generated GenerateOverlay(char16_t id, int32_t x, int32_t y, int32_t tilesX, int32_t tilesY, System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::Dictionary<char16_t, System::SharedPtr<Autotiler::TerrainType>>> lookup;
    System::ArrayPtr<uint8_t> adjacent;
    
    void ReadInto(System::SharedPtr<Autotiler::TerrainType> data, System::SharedPtr<Monocle::Tileset> tileset, System::SharedPtr<System::Xml::XmlElement> xml);
    Autotiler::Generated Generate(System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, int32_t startX, int32_t startY, int32_t tilesX, int32_t tilesY, bool forceSolid, char16_t forceID, Autotiler::Behaviour behaviour);
    System::SharedPtr<Autotiler::Tiles> TileHandler(System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, int32_t x, int32_t y, Microsoft::Xna::Framework::Rectangle forceFill, char16_t forceID, Autotiler::Behaviour behaviour);
    bool CheckForSameLevel(int32_t x1, int32_t y1, int32_t x2, int32_t y2);
    bool CheckTile(System::SharedPtr<Autotiler::TerrainType> set, System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, int32_t x, int32_t y, Microsoft::Xna::Framework::Rectangle forceFill, Autotiler::Behaviour behaviour);
    char16_t GetTile(System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, int32_t x, int32_t y, Microsoft::Xna::Framework::Rectangle forceFill, char16_t forceID, Autotiler::Behaviour behaviour);
    bool IsEmpty(char16_t id);
    
};

} // namespace Celeste


