#include "Autotiler.h"

#include <xml/xml_node_list.h>
#include <xml/xml_node.h>
#include <xml/xml_element.h>
#include <xml/xml_document.h>
#include <xml/xml_comment.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/exceptions.h>
#include <system/default.h>
#include <system/comparison.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>
#include <system/collections/dictionary.h>

#include "Monocle/VirtualMap.h"
#include "Monocle/Tileset.h"
#include "Monocle/TileGrid.h"
#include "Monocle/MTexture.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "AnimatedTilesBank.h"
#include "AnimatedTiles.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(117071139u, ::Celeste::Autotiler::TerrainType, ThisTypeBaseTypesInfo);

Autotiler::TerrainType::TerrainType(char16_t id) : ID(0)
    , Ignores(System::MakeObject<System::Collections::Generic::HashSet<char16_t>>())
    , Masked(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Celeste::Autotiler::Masked>>>())
    , Center(System::MakeObject<Autotiler::Tiles>()), Padded(System::MakeObject<Autotiler::Tiles>())
{
    this->ID = id;
}

bool Autotiler::TerrainType::Ignore(char16_t c)
{
    return this->ID != c && (this->Ignores->Contains(c) || this->Ignores->Contains(u'*'));
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Autotiler::TerrainType::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Autotiler::TerrainType::Ignores", this->Ignores);
    result.Add("Celeste::Autotiler::TerrainType::Masked", this->Masked);
    result.Add("Celeste::Autotiler::TerrainType::Center", this->Center);
    result.Add("Celeste::Autotiler::TerrainType::Padded", this->Padded);
}
#endif

RTTI_INFO_IMPL_HASH(3445699223u, ::Celeste::Autotiler::Masked, ThisTypeBaseTypesInfo);

Autotiler::Masked::Masked() : Tiles(System::MakeObject<Celeste::Autotiler::Tiles>())
{
    this->Mask = System::MakeArray<uint8_t>(9, 0);
    
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Autotiler::Masked::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Autotiler::Masked::Mask", this->Mask);
    result.Add("Celeste::Autotiler::Masked::Tiles", this->Tiles);
}
#endif

RTTI_INFO_IMPL_HASH(2078589465u, ::Celeste::Autotiler::Tiles, ThisTypeBaseTypesInfo);

Autotiler::Tiles::Tiles()
    : Textures(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MTexture>>>())
    , OverlapSprites(System::MakeObject<System::Collections::Generic::List<System::String>>()), HasOverlays(false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Autotiler::Tiles::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Autotiler::Tiles::Textures", this->Textures);
    result.Add("Celeste::Autotiler::Tiles::OverlapSprites", this->OverlapSprites);
}
#endif

RTTI_INFO_IMPL_HASH(3630518819u, ::Celeste::Autotiler::Generated, ThisTypeBaseTypesInfo);

Autotiler::Generated::Generated()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Autotiler::Generated::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Autotiler::Generated::TileGrid", this->TileGrid);
    result.Add("Celeste::Autotiler::Generated::SpriteOverlay", this->SpriteOverlay);
}
#endif

RTTI_INFO_IMPL_HASH(3702732945u, ::Celeste::Autotiler::Behaviour, ThisTypeBaseTypesInfo);

Autotiler::Behaviour::Behaviour() : PaddingIgnoreOutOfLevel(false), EdgesIgnoreOutOfLevel(false), EdgesExtend(false)
{
}


RTTI_INFO_IMPL_HASH(198632140u, ::Celeste::Autotiler, ThisTypeBaseTypesInfo);

Autotiler::Autotiler(System::String filename)
    : LevelBounds(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>>())
    , lookup(System::MakeObject<System::Collections::Generic::Dictionary<char16_t, System::SharedPtr<Autotiler::TerrainType>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->adjacent = System::MakeArray<uint8_t>(9, 0);
    
    System::SharedPtr<System::Collections::Generic::Dictionary<char16_t, System::SharedPtr<System::Xml::XmlElement>>> dictionary = System::MakeObject<System::Collections::Generic::Dictionary<char16_t, System::SharedPtr<System::Xml::XmlElement>>>();
    
    {
        auto obj_enumerator = (Calc::LoadContentXML(filename)->GetElementsByTagName(u"Tileset"))->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            System::SharedPtr<System::Xml::XmlElement> xmlElement = System::ExplicitCast<System::Xml::XmlElement>(obj);
            char16_t c = Calc::AttrChar(xmlElement, u"id");
            System::SharedPtr<Tileset> tileset = System::MakeObject<Tileset>(GFX::Game->idx_get(System::String(u"tilesets/") + Calc::Attr(xmlElement, u"path")), 8, 8);
            System::SharedPtr<Autotiler::TerrainType> terrainType = System::MakeObject<Autotiler::TerrainType>(c);
            this->ReadInto(terrainType, tileset, xmlElement);
            if (Calc::HasAttr(xmlElement, u"copy"))
            {
                char16_t key = Calc::AttrChar(xmlElement, u"copy");
                if (!dictionary->ContainsKey(key))
                {
                    throw System::Exception(u"Copied tilesets must be defined before the tilesets that copy them!");
                }
                this->ReadInto(terrainType, tileset, dictionary->idx_get(key));
            }
            if (Calc::HasAttr(xmlElement, u"ignores"))
            {
                for (System::String text : Calc::Attr(xmlElement, u"ignores").Split(System::MakeArray<char16_t>({u','})))
                {
                    if (text.get_Length() > 0)
                    {
                        terrainType->Ignores->TryAdd(text[0]);
                    }
                }
                
            }
            dictionary->Add(c, xmlElement);
            this->lookup->Add(c, terrainType);
        }
    }
}

int32_t Autotiler::_anonymous_method_0(System::SharedPtr<Autotiler::Masked> a, System::SharedPtr<Autotiler::Masked> b)
{
    int32_t num2 = 0;
    int32_t num3 = 0;
    for (int32_t k = 0; k < 9; k++)
    {
        if (a->Mask[k] == 2)
        {
            num2++;
        }
        if (b->Mask[k] == 2)
        {
            num3++;
        }
    }
    return num2 - num3;
}

void Autotiler::ReadInto(System::SharedPtr<Autotiler::TerrainType> data, System::SharedPtr<Monocle::Tileset> tileset, System::SharedPtr<System::Xml::XmlElement> xml)
{
    
    {
        auto obj_enumerator = (xml)->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            if (!(System::ObjectExt::Is<System::Xml::XmlComment>(obj)))
            {
                System::SharedPtr<System::Xml::XmlElement> xml2 = System::AsCast<System::Xml::XmlElement>(obj);
                System::String text = Calc::Attr(xml2, u"mask");
                System::SharedPtr<Autotiler::Tiles> tiles;
                if (text == u"center")
                {
                    tiles = data->Center;
                }
                else if (text == u"padding")
                {
                    tiles = data->Padded;
                }
                else
                {
                    System::SharedPtr<Autotiler::Masked> masked = System::MakeObject<Autotiler::Masked>();
                    tiles = masked->Tiles;
                    int32_t i = 0;
                    int32_t num = 0;
                    while (i < text.get_Length())
                    {
                        if (text[i] == u'0')
                        {
                            masked->Mask[num++] = 0;
                        }
                        else if (text[i] == u'1')
                        {
                            masked->Mask[num++] = 1;
                        }
                        else if (text[i] == u'x' || text[i] == u'X')
                        {
                            masked->Mask[num++] = 2;
                        }
                        i++;
                    }
                    data->Masked->Add(masked);
                }
                System::ArrayPtr<System::String> array = Calc::Attr(xml2, u"tiles").Split(System::MakeArray<char16_t>({u';'}));
                for (int32_t j = 0; j < array->get_Length(); j++)
                {
                    System::ArrayPtr<System::String> array2 = array[j].Split(System::MakeArray<char16_t>({u','}));
                    int32_t x = System::Int32::Parse(array2[0]);
                    int32_t y = System::Int32::Parse(array2[1]);
                    System::SharedPtr<MTexture> item = tileset->idx_get(x, y);
                    tiles->Textures->Add(item);
                }
                if (Calc::HasAttr(xml2, u"sprites"))
                {
                    
                    {
                        for (System::String item2 : Calc::Attr(xml2, u"sprites").Split(System::MakeArray<char16_t>({u','})))
                        {
                            tiles->OverlapSprites->Add(item2);
                        }
                        
                    }
                    tiles->HasOverlays = true;
                }
            }
        }
    }
    data->Masked->Sort(static_cast<System::Comparison<System::SharedPtr<Autotiler::Masked>>>(&Autotiler::_anonymous_method_0), true);
}

Autotiler::Generated Autotiler::GenerateMap(System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, bool paddingIgnoreOutOfLevel)
{
    Autotiler::Behaviour behaviour = [&]{ Celeste::Autotiler::Behaviour tmp_0; tmp_0.EdgesExtend = true; tmp_0.EdgesIgnoreOutOfLevel = false; tmp_0.PaddingIgnoreOutOfLevel = paddingIgnoreOutOfLevel; return tmp_0; }();
    return this->Generate(mapData, 0, 0, mapData->Columns, mapData->Rows, false, u'0', behaviour);
}

Autotiler::Generated Autotiler::GenerateMap(System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, Autotiler::Behaviour behaviour)
{
    return this->Generate(mapData, 0, 0, mapData->Columns, mapData->Rows, false, u'0', behaviour);
}

Autotiler::Generated Autotiler::GenerateBox(char16_t id, int32_t tilesX, int32_t tilesY)
{
    return this->Generate(nullptr, 0, 0, tilesX, tilesY, true, id, System::Default<Autotiler::Behaviour>());
}

Autotiler::Generated Autotiler::GenerateOverlay(char16_t id, int32_t x, int32_t y, int32_t tilesX, int32_t tilesY, System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData)
{
    Autotiler::Behaviour behaviour = [&]{ Celeste::Autotiler::Behaviour tmp_1; tmp_1.EdgesExtend = true; tmp_1.EdgesIgnoreOutOfLevel = true; tmp_1.PaddingIgnoreOutOfLevel = true; return tmp_1; }();
    return this->Generate(mapData, x, y, tilesX, tilesY, true, id, behaviour);
}

Autotiler::Generated Autotiler::Generate(System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, int32_t startX, int32_t startY, int32_t tilesX, int32_t tilesY, bool forceSolid, char16_t forceID, Autotiler::Behaviour behaviour)
{
    System::SharedPtr<TileGrid> tileGrid = System::MakeObject<TileGrid>(8, 8, tilesX, tilesY);
    System::SharedPtr<AnimatedTiles> animatedTiles = System::MakeObject<AnimatedTiles>(tilesX, tilesY, GFX::AnimatedTilesBank);
    Microsoft::Xna::Framework::Rectangle empty = Microsoft::Xna::Framework::Rectangle::get_Empty();
    if (forceSolid)
    {
        empty = Microsoft::Xna::Framework::Rectangle(startX, startY, tilesX, tilesY);
    }
    if (mapData != nullptr)
    {
        for (int32_t i = startX; i < startX + tilesX; i += 50)
        {
            for (int32_t j = startY; j < startY + tilesY; j += 50)
            {
                if (!mapData->AnyInSegmentAtTile(i, j))
                {
                    j = j / 50 * 50;
                }
                else
                {
                    int32_t k = i;
                    int32_t num = System::Math::Min(i + 50, startX + tilesX);
                    while (k < num)
                    {
                        int32_t l = j;
                        int32_t num2 = System::Math::Min(j + 50, startY + tilesY);
                        while (l < num2)
                        {
                            System::SharedPtr<Autotiler::Tiles> tiles = this->TileHandler(mapData, k, l, empty, forceID, behaviour);
                            if (tiles != nullptr)
                            {
                                tileGrid->Tiles->idx_set(k - startX, l - startY, Calc::Choose(Calc::Random, tiles->Textures));
                                if (tiles->HasOverlays)
                                {
                                    animatedTiles->Set(k - startX, l - startY, Calc::Choose(Calc::Random, tiles->OverlapSprites), 1.f, 1.f);
                                }
                            }
                            l++;
                        }
                        k++;
                    }
                }
            }
        }
    }
    else
    {
        for (int32_t m = startX; m < startX + tilesX; m++)
        {
            for (int32_t n = startY; n < startY + tilesY; n++)
            {
                System::SharedPtr<Autotiler::Tiles> tiles2 = this->TileHandler(nullptr, m, n, empty, forceID, behaviour);
                if (tiles2 != nullptr)
                {
                    tileGrid->Tiles->idx_set(m - startX, n - startY, Calc::Choose(Calc::Random, tiles2->Textures));
                    if (tiles2->HasOverlays)
                    {
                        animatedTiles->Set(m - startX, n - startY, Calc::Choose(Calc::Random, tiles2->OverlapSprites), 1.f, 1.f);
                    }
                }
            }
        }
    }
    return [&]{ auto tmp_2 = Autotiler::Generated(); tmp_2.TileGrid = tileGrid; tmp_2.SpriteOverlay = animatedTiles; return tmp_2; }();
}

System::SharedPtr<Autotiler::Tiles> Autotiler::TileHandler(System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, int32_t x, int32_t y, Microsoft::Xna::Framework::Rectangle forceFill, char16_t forceID, Autotiler::Behaviour behaviour)
{
    char16_t tile = this->GetTile(mapData, x, y, forceFill, forceID, behaviour);
    if (this->IsEmpty(tile))
    {
        return nullptr;
    }
    System::SharedPtr<Autotiler::TerrainType> terrainType = this->lookup->idx_get(tile);
    bool flag = true;
    int32_t num = 0;
    for (int32_t i = -1; i < 2; i++)
    {
        for (int32_t j = -1; j < 2; j++)
        {
            bool flag2 = this->CheckTile(terrainType, mapData, x + j, y + i, forceFill, behaviour);
            if (!flag2 && behaviour.EdgesIgnoreOutOfLevel && !this->CheckForSameLevel(x, y, x + j, y + i))
            {
                flag2 = true;
            }
            this->adjacent[num++] = (flag2 ? 1 : 0);
            if (!flag2)
            {
                flag = false;
            }
        }
    }
    if (!flag)
    {
        
        {
            auto masked_enumerator = (terrainType->Masked)->GetEnumerator();
            while (masked_enumerator->MoveNext())
            {
                auto&& masked = masked_enumerator->get_Current();
                
                bool flag3 = true;
                int32_t num2 = 0;
                while (num2 < 9 && flag3)
                {
                    if (masked->Mask[num2] != 2 && masked->Mask[num2] != this->adjacent[num2])
                    {
                        flag3 = false;
                    }
                    num2++;
                }
                if (flag3)
                {
                    return masked->Tiles;
                }
            }
        }
        return nullptr;
    }
    bool flag4;
    if (!behaviour.PaddingIgnoreOutOfLevel)
    {
        flag4 = (!this->CheckTile(terrainType, mapData, x - 2, y, forceFill, behaviour) || !this->CheckTile(terrainType, mapData, x + 2, y, forceFill, behaviour) || !this->CheckTile(terrainType, mapData, x, y - 2, forceFill, behaviour) || !this->CheckTile(terrainType, mapData, x, y + 2, forceFill, behaviour));
    }
    else
    {
        flag4 = ((!this->CheckTile(terrainType, mapData, x - 2, y, forceFill, behaviour) && this->CheckForSameLevel(x, y, x - 2, y)) || (!this->CheckTile(terrainType, mapData, x + 2, y, forceFill, behaviour) && this->CheckForSameLevel(x, y, x + 2, y)) || (!this->CheckTile(terrainType, mapData, x, y - 2, forceFill, behaviour) && this->CheckForSameLevel(x, y, x, y - 2)) || (!this->CheckTile(terrainType, mapData, x, y + 2, forceFill, behaviour) && this->CheckForSameLevel(x, y, x, y + 2)));
    }
    if (flag4)
    {
        return this->lookup->idx_get(tile)->Padded;
    }
    return this->lookup->idx_get(tile)->Center;
}

bool Autotiler::CheckForSameLevel(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    
    {
        auto rectangle_enumerator = (this->LevelBounds)->GetEnumerator();
        while (rectangle_enumerator->MoveNext())
        {
            auto&& rectangle = rectangle_enumerator->get_Current();
            
            if (rectangle.Contains(x1, y1) && rectangle.Contains(x2, y2))
            {
                return true;
            }
        }
    }
    return false;
}

bool Autotiler::CheckTile(System::SharedPtr<Autotiler::TerrainType> set, System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, int32_t x, int32_t y, Microsoft::Xna::Framework::Rectangle forceFill, Autotiler::Behaviour behaviour)
{
    if (forceFill.Contains(x, y))
    {
        return true;
    }
    if (mapData == nullptr)
    {
        return behaviour.EdgesExtend;
    }
    if (x >= 0 && y >= 0 && x < mapData->Columns && y < mapData->Rows)
    {
        char16_t c = mapData->idx_get(x, y);
        return !this->IsEmpty(c) && !set->Ignore(c);
    }
    if (!behaviour.EdgesExtend)
    {
        return false;
    }
    char16_t c2 = mapData->idx_get(Calc::Clamp(x, 0, mapData->Columns - 1), Calc::Clamp(y, 0, mapData->Rows - 1));
    return !this->IsEmpty(c2) && !set->Ignore(c2);
}

char16_t Autotiler::GetTile(System::SharedPtr<Monocle::VirtualMap<char16_t>> mapData, int32_t x, int32_t y, Microsoft::Xna::Framework::Rectangle forceFill, char16_t forceID, Autotiler::Behaviour behaviour)
{
    if (forceFill.Contains(x, y))
    {
        return forceID;
    }
    if (mapData == nullptr)
    {
        if (!behaviour.EdgesExtend)
        {
            return u'0';
        }
        return forceID;
    }
    else
    {
        if (x >= 0 && y >= 0 && x < mapData->Columns && y < mapData->Rows)
        {
            return mapData->idx_get(x, y);
        }
        if (!behaviour.EdgesExtend)
        {
            return u'0';
        }
        int32_t x2 = Calc::Clamp(x, 0, mapData->Columns - 1);
        int32_t y2 = Calc::Clamp(y, 0, mapData->Rows - 1);
        return mapData->idx_get(x2, y2);
    }
}

bool Autotiler::IsEmpty(char16_t id)
{
    return id == u'0' || id == u'\0';
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Autotiler::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Autotiler::LevelBounds", this->LevelBounds);
    result.Add("Celeste::Autotiler::lookup", this->lookup);
    result.Add("Celeste::Autotiler::adjacent", this->adjacent);
}
#endif

} // namespace Celeste
