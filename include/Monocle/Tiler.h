#pragma once

#include <system/func.h>
#include <system/array.h>
#include <system/action.h>
#include <cstdint>

namespace Monocle
{
class AutotileData;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000136 RID: 310
class Tiler
{
    typedef Tiler ThisType;
    
public:

    enum class EdgeBehavior
    {
        True,
        False,
        Wrap
    };
    
    
public:

    static int32_t get_TileX();
    static int32_t get_TileY();
    static bool get_Left();
    static bool get_Right();
    static bool get_Up();
    static bool get_Down();
    static bool get_UpLeft();
    static bool get_UpRight();
    static bool get_DownLeft();
    static bool get_DownRight();
    
    static System::ArrayPtr<std::vector<int32_t>> Tile(System::ArrayPtr<std::vector<bool>> bits, System::Func<int32_t> tileDecider, System::Action<int32_t> tileOutput, int32_t tileWidth, int32_t tileHeight, Tiler::EdgeBehavior edges);
    static System::ArrayPtr<std::vector<int32_t>> Tile(System::ArrayPtr<std::vector<bool>> bits, System::ArrayPtr<std::vector<bool>> mask, System::Func<int32_t> tileDecider, System::Action<int32_t> tileOutput, int32_t tileWidth, int32_t tileHeight, Tiler::EdgeBehavior edges);
    static System::ArrayPtr<std::vector<int32_t>> Tile(System::ArrayPtr<std::vector<bool>> bits, System::SharedPtr<AutotileData> autotileData, System::Action<int32_t> tileOutput, int32_t tileWidth, int32_t tileHeight, Tiler::EdgeBehavior edges);
    static System::ArrayPtr<std::vector<int32_t>> Tile(System::ArrayPtr<std::vector<bool>> bits, System::ArrayPtr<std::vector<bool>> mask, System::SharedPtr<AutotileData> autotileData, System::Action<int32_t> tileOutput, int32_t tileWidth, int32_t tileHeight, Tiler::EdgeBehavior edges);
    
private:

    static int32_t pr_TileX;
    
    static void set_TileX(int32_t value);
    
    static int32_t pr_TileY;
    
    static void set_TileY(int32_t value);
    
    static bool pr_Left;
    
    static void set_Left(bool value);
    
    static bool pr_Right;
    
    static void set_Right(bool value);
    
    static bool pr_Up;
    
    static void set_Up(bool value);
    
    static bool pr_Down;
    
    static void set_Down(bool value);
    
    static bool pr_UpLeft;
    
    static void set_UpLeft(bool value);
    
    static bool pr_UpRight;
    
    static void set_UpRight(bool value);
    
    static bool pr_DownLeft;
    
    static void set_DownLeft(bool value);
    
    static bool pr_DownRight;
    
    static void set_DownRight(bool value);
    
public:
    Tiler() = delete;
};

} // namespace Monocle


