#include "ClutterBlockGenerator.h"

#include <system/random.h>
#include <system/object_ext.h>
#include <system/multi_array.h>
#include <system/math.h>
#include <system/comparison.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>
#include <functional>

#include "Monocle/MTexture.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "ClutterBlockBase.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1533012292u, ::Celeste::ClutterBlockGenerator::Tile, ThisTypeBaseTypesInfo);

bool ClutterBlockGenerator::Tile::get_Empty()
{
    return !(*this).Wall && (*this).Color == -1;
}

ClutterBlockGenerator::Tile::Tile() : Color(0), Wall(false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ClutterBlockGenerator::Tile::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::ClutterBlockGenerator::Tile::Block", this->Block);
}
#endif

RTTI_INFO_IMPL_HASH(508188029u, ::Celeste::ClutterBlockGenerator::TextureSet, ThisTypeBaseTypesInfo);

ClutterBlockGenerator::TextureSet::TextureSet() : Columns(0), Rows(0)
    , textures(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MTexture>>>())
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ClutterBlockGenerator::TextureSet::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::ClutterBlockGenerator::TextureSet::textures", this->textures);
}
#endif


System::SharedPtr<Level> ClutterBlockGenerator::level;
System::ArrayPtr<std::vector<ClutterBlockGenerator::Tile>> ClutterBlockGenerator::tiles;
System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Point>> ClutterBlockGenerator::active = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Point>>();
System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterBlockGenerator::TextureSet>>>>> ClutterBlockGenerator::textures;
int32_t ClutterBlockGenerator::columns = 0;
int32_t ClutterBlockGenerator::rows = 0;
System::ArrayPtr<bool> ClutterBlockGenerator::enabled;
bool ClutterBlockGenerator::initialized = false;

ClutterBlockGenerator::__StaticConstructor__ ClutterBlockGenerator::s_constructor__;

void ClutterBlockGenerator::Init(System::SharedPtr<Level> lvl)
{
    if (!ClutterBlockGenerator::initialized)
    {
        ClutterBlockGenerator::initialized = true;
        ClutterBlockGenerator::level = lvl;
        ClutterBlockGenerator::columns = ClutterBlockGenerator::level->get_Bounds().Width / 8;
        ClutterBlockGenerator::rows = ClutterBlockGenerator::level->get_Bounds().Height / 8 + 1;
        if (ClutterBlockGenerator::tiles == nullptr)
        {
            ClutterBlockGenerator::tiles = System::MakeArray<std::vector<Celeste::ClutterBlockGenerator::Tile>>(200);
            RESIZE_MARRAY(i1, ClutterBlockGenerator::tiles->data(), 200)
            RESIZE_MARRAY_END()
            
        }
        for (int32_t i = 0; i < ClutterBlockGenerator::columns; i++)
        {
            for (int32_t j = 0; j < ClutterBlockGenerator::rows; j++)
            {
                ClutterBlockGenerator::tiles[i][j].Color = -1;
                ClutterBlockGenerator::tiles[i][j].Block.reset();
            }
        }
        for (int32_t k = 0; k < ClutterBlockGenerator::enabled->get_Length(); k++)
        {
            ClutterBlockGenerator::enabled[k] = !ClutterBlockGenerator::level->Session->GetFlag(System::String(u"oshiro_clutter_cleared_") + k);
        }
        if (ClutterBlockGenerator::textures == nullptr)
        {
            ClutterBlockGenerator::textures = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterBlockGenerator::TextureSet>>>>>();
            for (int32_t l = 0; l < 3; l++)
            {
                System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterBlockGenerator::TextureSet>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ClutterBlockGenerator::TextureSet>>>();
                System::SharedPtr<Atlas> game = GFX::Game;
                System::String str = u"objects/resortclutter/";
                ClutterBlock::Colors colors = (ClutterBlock::Colors)l;
                
                {
                    auto mtexture_enumerator = (game->GetAtlasSubtextures(str + System::ObjectExt::ToString(colors) + u"_"))->GetEnumerator();
                    while (mtexture_enumerator->MoveNext())
                    {
                        auto&& mtexture = mtexture_enumerator->get_Current();
                        
                        int32_t num = mtexture->get_Width() / 8;
                        int32_t num2 = mtexture->get_Height() / 8;
                        System::SharedPtr<ClutterBlockGenerator::TextureSet> textureSet;
                        
                        {
                            auto textureSet2_enumerator = (list)->GetEnumerator();
                            while (textureSet2_enumerator->MoveNext())
                            {
                                auto&& textureSet2 = textureSet2_enumerator->get_Current();
                                
                                if (textureSet2->Columns == num && textureSet2->Rows == num2)
                                {
                                    textureSet = textureSet2;
                                    break;
                                }
                            }
                        }
                        if (textureSet == nullptr)
                        {
                            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterBlockGenerator::TextureSet>>> list2 = list;
                            System::SharedPtr<ClutterBlockGenerator::TextureSet> textureSet3 = System::MakeObject<ClutterBlockGenerator::TextureSet>();
                            textureSet3->Columns = num;
                            textureSet3->Rows = num2;
                            textureSet = textureSet3;
                            list2->Add(textureSet3);
                        }
                        textureSet->textures->Add(mtexture);
                    }
                }
                list->Sort(static_cast<System::Comparison<System::SharedPtr<ClutterBlockGenerator::TextureSet>>>(static_cast<std::function<int32_t(System::SharedPtr<ClutterBlockGenerator::TextureSet> a, System::SharedPtr<ClutterBlockGenerator::TextureSet> b)>>([](System::SharedPtr<ClutterBlockGenerator::TextureSet> a, System::SharedPtr<ClutterBlockGenerator::TextureSet> b) -> int32_t
                {
                    return -System::Math::Sign(a->Columns * a->Rows - b->Columns * b->Rows);
                })), true);
                ClutterBlockGenerator::textures->Add(list);
            }
        }
        Microsoft::Xna::Framework::Point levelSolidOffset = ClutterBlockGenerator::level->get_LevelSolidOffset();
        for (int32_t m = 0; m < ClutterBlockGenerator::columns; m++)
        {
            for (int32_t n = 0; n < ClutterBlockGenerator::rows; n++)
            {
                ClutterBlockGenerator::tiles[m][n].Wall = (ClutterBlockGenerator::level->SolidsData->idx_get(levelSolidOffset.X + m, levelSolidOffset.Y + n) != u'0');
            }
        }
    }
}

void ClutterBlockGenerator::Dispose()
{
    ClutterBlockGenerator::textures.reset();
    ClutterBlockGenerator::tiles.reset();
    ClutterBlockGenerator::initialized = false;
}

void ClutterBlockGenerator::Add(int32_t x, int32_t y, int32_t w, int32_t h, ClutterBlock::Colors color)
{
    ClutterBlockGenerator::level->Add(System::MakeObject<ClutterBlockBase>(Microsoft::Xna::Framework::Vector2((float)ClutterBlockGenerator::level->get_Bounds().X, (float)ClutterBlockGenerator::level->get_Bounds().Y) + Microsoft::Xna::Framework::Vector2((float)x, (float)y) * 8.f, w * 8, h * 8, ClutterBlockGenerator::enabled[(int32_t)color], color));
    if (ClutterBlockGenerator::enabled[(int32_t)color])
    {
        int32_t i = System::Math::Max(0, x);
        int32_t num = System::Math::Min(ClutterBlockGenerator::columns, x + w);
        while (i < num)
        {
            int32_t j = System::Math::Max(0, y);
            int32_t num2 = System::Math::Min(ClutterBlockGenerator::rows, y + h);
            while (j < num2)
            {
                Microsoft::Xna::Framework::Point point(i, j);
                ClutterBlockGenerator::tiles[point.X][point.Y].Color = (int32_t)color;
                ClutterBlockGenerator::active->Add(point);
                j++;
            }
            i++;
        }
    }
}

void ClutterBlockGenerator::Generate()
{
    if (!ClutterBlockGenerator::initialized)
    {
        return;
    }
    Calc::Shuffle<Microsoft::Xna::Framework::Point>(ClutterBlockGenerator::active);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterBlock>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ClutterBlock>>>();
    Microsoft::Xna::Framework::Rectangle bounds = ClutterBlockGenerator::level->get_Bounds();
    
    {
        auto point_enumerator = (ClutterBlockGenerator::active)->GetEnumerator();
        while (point_enumerator->MoveNext())
        {
            auto&& point = point_enumerator->get_Current();
            
            if (ClutterBlockGenerator::tiles[point.X][point.Y].Block == nullptr)
            {
                int32_t num = 0;
                int32_t color;
                System::SharedPtr<ClutterBlockGenerator::TextureSet> textureSet;
                for (; ; )
                {
                    color = ClutterBlockGenerator::tiles[point.X][point.Y].Color;
                    textureSet = ClutterBlockGenerator::textures->idx_get(color)->idx_get(num);
                    bool flag = true;
                    if (point.X + textureSet->Columns <= ClutterBlockGenerator::columns && point.Y + textureSet->Rows <= ClutterBlockGenerator::rows)
                    {
                        int32_t num2 = point.X;
                        int32_t num3 = point.X + textureSet->Columns;
                        while (flag && num2 < num3)
                        {
                            int32_t num4 = point.Y;
                            int32_t num5 = point.Y + textureSet->Rows;
                            while (flag && num4 < num5)
                            {
                                ClutterBlockGenerator::Tile tile = ClutterBlockGenerator::tiles[num2][num4];
                                if (tile.Block != nullptr || tile.Color != color)
                                {
                                    flag = false;
                                }
                                num4++;
                            }
                            num2++;
                        }
                        if (flag)
                        {
                            break;
                        }
                    }
                    num++;
                }
                System::SharedPtr<ClutterBlock> clutterBlock = System::MakeObject<ClutterBlock>(Microsoft::Xna::Framework::Vector2((float)bounds.X, (float)bounds.Y) + Microsoft::Xna::Framework::Vector2((float)point.X, (float)point.Y) * 8.f, Calc::Choose(Calc::Random, textureSet->textures), (ClutterBlock::Colors)color);
                for (int32_t i = point.X; i < point.X + textureSet->Columns; i++)
                {
                    for (int32_t j = point.Y; j < point.Y + textureSet->Rows; j++)
                    {
                        ClutterBlockGenerator::tiles[i][j].Block = clutterBlock;
                    }
                }
                list->Add(clutterBlock);
                ClutterBlockGenerator::level->Add(clutterBlock);
            }
        }
    }
    for (int32_t k = 0; k < ClutterBlockGenerator::columns; k++)
    {
        for (int32_t l = 0; l < ClutterBlockGenerator::rows; l++)
        {
            ClutterBlockGenerator::Tile tile2 = ClutterBlockGenerator::tiles[k][l];
            if (tile2.Block != nullptr)
            {
                System::SharedPtr<ClutterBlock> block = tile2.Block;
                if (!block->TopSideOpen && (l == 0 || ClutterBlockGenerator::tiles[k][l - 1].get_Empty()))
                {
                    block->TopSideOpen = true;
                }
                if (!block->LeftSideOpen && (k == 0 || ClutterBlockGenerator::tiles[k - 1][l].get_Empty()))
                {
                    block->LeftSideOpen = true;
                }
                if (!block->RightSideOpen && (k == ClutterBlockGenerator::columns - 1 || ClutterBlockGenerator::tiles[k + 1][l].get_Empty()))
                {
                    block->RightSideOpen = true;
                }
                if (!block->OnTheGround && l < ClutterBlockGenerator::rows - 1)
                {
                    ClutterBlockGenerator::Tile tile3 = ClutterBlockGenerator::tiles[k][l + 1];
                    if (tile3.Wall)
                    {
                        block->OnTheGround = true;
                    }
                    else if (tile3.Block != nullptr && tile3.Block != block && !block->HasBelow->Contains(tile3.Block))
                    {
                        block->HasBelow->TryAdd(tile3.Block);
                        block->Below->Add(tile3.Block);
                        tile3.Block->Above->Add(block);
                    }
                }
            }
        }
    }
    
    {
        auto clutterBlock2_enumerator = (list)->GetEnumerator();
        while (clutterBlock2_enumerator->MoveNext())
        {
            auto&& clutterBlock2 = clutterBlock2_enumerator->get_Current();
            
            if (clutterBlock2->OnTheGround)
            {
                ClutterBlockGenerator::SetAboveToOnGround(clutterBlock2);
            }
        }
    }
    ClutterBlockGenerator::initialized = false;
    ClutterBlockGenerator::level.reset();
    ClutterBlockGenerator::active->Clear();
}

void ClutterBlockGenerator::SetAboveToOnGround(System::SharedPtr<ClutterBlock> block)
{
    auto clutterBlock_enumerator = (block->Above)->GetEnumerator();
    while (clutterBlock_enumerator->MoveNext())
    {
        auto&& clutterBlock = clutterBlock_enumerator->get_Current();
        
        if (!clutterBlock->OnTheGround)
        {
            clutterBlock->OnTheGround = true;
            ClutterBlockGenerator::SetAboveToOnGround(clutterBlock);
        }
    }
}

ClutterBlockGenerator::__StaticConstructor__::__StaticConstructor__()
{
    enabled = System::MakeArray<bool>(3, false);
}

} // namespace Celeste
