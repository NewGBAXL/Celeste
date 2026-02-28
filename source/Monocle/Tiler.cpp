#include "Monocle/Tiler.h"

#include <system/setters_wrap.h>
#include <system/multi_array.h>

#include "Monocle/AutotileData.h"

namespace Monocle {

int32_t Tiler::pr_TileX = 0;
int32_t Tiler::pr_TileY = 0;
bool Tiler::pr_Left = false;
bool Tiler::pr_Right = false;
bool Tiler::pr_Up = false;
bool Tiler::pr_Down = false;
bool Tiler::pr_UpLeft = false;
bool Tiler::pr_UpRight = false;
bool Tiler::pr_DownLeft = false;
bool Tiler::pr_DownRight = false;

int32_t Tiler::get_TileX()
{
    return pr_TileX;
}

void Tiler::set_TileX(int32_t value)
{
    pr_TileX = value;
}

int32_t Tiler::get_TileY()
{
    return pr_TileY;
}

void Tiler::set_TileY(int32_t value)
{
    pr_TileY = value;
}

bool Tiler::get_Left()
{
    return pr_Left;
}

void Tiler::set_Left(bool value)
{
    pr_Left = value;
}

bool Tiler::get_Right()
{
    return pr_Right;
}

void Tiler::set_Right(bool value)
{
    pr_Right = value;
}

bool Tiler::get_Up()
{
    return pr_Up;
}

void Tiler::set_Up(bool value)
{
    pr_Up = value;
}

bool Tiler::get_Down()
{
    return pr_Down;
}

void Tiler::set_Down(bool value)
{
    pr_Down = value;
}

bool Tiler::get_UpLeft()
{
    return pr_UpLeft;
}

void Tiler::set_UpLeft(bool value)
{
    pr_UpLeft = value;
}

bool Tiler::get_UpRight()
{
    return pr_UpRight;
}

void Tiler::set_UpRight(bool value)
{
    pr_UpRight = value;
}

bool Tiler::get_DownLeft()
{
    return pr_DownLeft;
}

void Tiler::set_DownLeft(bool value)
{
    pr_DownLeft = value;
}

bool Tiler::get_DownRight()
{
    return pr_DownRight;
}

void Tiler::set_DownRight(bool value)
{
    pr_DownRight = value;
}

System::ArrayPtr<std::vector<int32_t>> Tiler::Tile(System::ArrayPtr<std::vector<bool>> bits, System::Func<int32_t> tileDecider, System::Action<int32_t> tileOutput, int32_t tileWidth, int32_t tileHeight, Tiler::EdgeBehavior edges)
{
    int32_t length = bits->GetLength(0);
    int32_t length2 = bits->GetLength(1);
    System::ArrayPtr<std::vector<int32_t>> array = System::MakeArray<std::vector<int32_t>>(length);
    RESIZE_MARRAY_INIT(i1, array->data(), length2, 0)
    RESIZE_MARRAY_END()
    
    Tiler::set_TileX(0);
    while (Tiler::get_TileX() < length)
    {
        Tiler::set_TileY(0);
        while (Tiler::get_TileY() < length2)
        {
            if (bits[Tiler::get_TileX()][Tiler::get_TileY()])
            {
                switch (edges)
                {
                    case Monocle::Tiler::EdgeBehavior::True:
                        Tiler::set_Left((Tiler::get_TileX() == 0 || bits[Tiler::get_TileX() - 1][Tiler::get_TileY()]));
                        Tiler::set_Right((Tiler::get_TileX() == length - 1 || bits[Tiler::get_TileX() + 1][Tiler::get_TileY()]));
                        Tiler::set_Up((Tiler::get_TileY() == 0 || bits[Tiler::get_TileX()][Tiler::get_TileY() - 1]));
                        Tiler::set_Down((Tiler::get_TileY() == length2 - 1 || bits[Tiler::get_TileX()][Tiler::get_TileY() + 1]));
                        Tiler::set_UpLeft((Tiler::get_TileX() == 0 || Tiler::get_TileY() == 0 || bits[Tiler::get_TileX() - 1][Tiler::get_TileY() - 1]));
                        Tiler::set_UpRight((Tiler::get_TileX() == length - 1 || Tiler::get_TileY() == 0 || bits[Tiler::get_TileX() + 1][Tiler::get_TileY() - 1]));
                        Tiler::set_DownLeft((Tiler::get_TileX() == 0 || Tiler::get_TileY() == length2 - 1 || bits[Tiler::get_TileX() - 1][Tiler::get_TileY() + 1]));
                        Tiler::set_DownRight((Tiler::get_TileX() == length - 1 || Tiler::get_TileY() == length2 - 1 || bits[Tiler::get_TileX() + 1][Tiler::get_TileY() + 1]));
                        break;
                    
                    case Monocle::Tiler::EdgeBehavior::False:
                        Tiler::set_Left((Tiler::get_TileX() != 0 && bits[Tiler::get_TileX() - 1][Tiler::get_TileY()]));
                        Tiler::set_Right((Tiler::get_TileX() != length - 1 && bits[Tiler::get_TileX() + 1][Tiler::get_TileY()]));
                        Tiler::set_Up((Tiler::get_TileY() != 0 && bits[Tiler::get_TileX()][Tiler::get_TileY() - 1]));
                        Tiler::set_Down((Tiler::get_TileY() != length2 - 1 && bits[Tiler::get_TileX()][Tiler::get_TileY() + 1]));
                        Tiler::set_UpLeft((Tiler::get_TileX() != 0 && Tiler::get_TileY() != 0 && bits[Tiler::get_TileX() - 1][Tiler::get_TileY() - 1]));
                        Tiler::set_UpRight((Tiler::get_TileX() != length - 1 && Tiler::get_TileY() != 0 && bits[Tiler::get_TileX() + 1][Tiler::get_TileY() - 1]));
                        Tiler::set_DownLeft((Tiler::get_TileX() != 0 && Tiler::get_TileY() != length2 - 1 && bits[Tiler::get_TileX() - 1][Tiler::get_TileY() + 1]));
                        Tiler::set_DownRight((Tiler::get_TileX() != length - 1 && Tiler::get_TileY() != length2 - 1 && bits[Tiler::get_TileX() + 1][Tiler::get_TileY() + 1]));
                        break;
                    
                    case Monocle::Tiler::EdgeBehavior::Wrap:
                        Tiler::set_Left(bits[(Tiler::get_TileX() + length - 1) % length][Tiler::get_TileY()]);
                        Tiler::set_Right(bits[(Tiler::get_TileX() + 1) % length][Tiler::get_TileY()]);
                        Tiler::set_Up(bits[Tiler::get_TileX()][(Tiler::get_TileY() + length2 - 1) % length2]);
                        Tiler::set_Down(bits[Tiler::get_TileX()][(Tiler::get_TileY() + 1) % length2]);
                        Tiler::set_UpLeft(bits[(Tiler::get_TileX() + length - 1) % length][(Tiler::get_TileY() + length2 - 1) % length2]);
                        Tiler::set_UpRight(bits[(Tiler::get_TileX() + 1) % length][(Tiler::get_TileY() + length2 - 1) % length2]);
                        Tiler::set_DownLeft(bits[(Tiler::get_TileX() + length - 1) % length][(Tiler::get_TileY() + 1) % length2]);
                        Tiler::set_DownRight(bits[(Tiler::get_TileX() + 1) % length][(Tiler::get_TileY() + 1) % length2]);
                        break;
                    
                }
                int32_t num = tileDecider();
                tileOutput(num);
                array[Tiler::get_TileX()][Tiler::get_TileY()] = num;
            }
            System::setter_post_increment_wrap(&Tiler::get_TileY, &Tiler::set_TileY);
        }
        System::setter_post_increment_wrap(&Tiler::get_TileX, &Tiler::set_TileX);
    }
    return array;
}

System::ArrayPtr<std::vector<int32_t>> Tiler::Tile(System::ArrayPtr<std::vector<bool>> bits, System::ArrayPtr<std::vector<bool>> mask, System::Func<int32_t> tileDecider, System::Action<int32_t> tileOutput, int32_t tileWidth, int32_t tileHeight, Tiler::EdgeBehavior edges)
{
    int32_t length = bits->GetLength(0);
    int32_t length2 = bits->GetLength(1);
    System::ArrayPtr<std::vector<int32_t>> array = System::MakeArray<std::vector<int32_t>>(length);
    RESIZE_MARRAY_INIT(i1, array->data(), length2, 0)
    RESIZE_MARRAY_END()
    
    Tiler::set_TileX(0);
    while (Tiler::get_TileX() < length)
    {
        Tiler::set_TileY(0);
        while (Tiler::get_TileY() < length2)
        {
            if (bits[Tiler::get_TileX()][Tiler::get_TileY()])
            {
                switch (edges)
                {
                    case Monocle::Tiler::EdgeBehavior::True:
                        Tiler::set_Left((Tiler::get_TileX() == 0 || bits[Tiler::get_TileX() - 1][Tiler::get_TileY()] || mask[Tiler::get_TileX() - 1][Tiler::get_TileY()]));
                        Tiler::set_Right((Tiler::get_TileX() == length - 1 || bits[Tiler::get_TileX() + 1][Tiler::get_TileY()] || mask[Tiler::get_TileX() + 1][Tiler::get_TileY()]));
                        Tiler::set_Up((Tiler::get_TileY() == 0 || bits[Tiler::get_TileX()][Tiler::get_TileY() - 1] || mask[Tiler::get_TileX()][Tiler::get_TileY() - 1]));
                        Tiler::set_Down((Tiler::get_TileY() == length2 - 1 || bits[Tiler::get_TileX()][Tiler::get_TileY() + 1] || mask[Tiler::get_TileX()][Tiler::get_TileY() + 1]));
                        Tiler::set_UpLeft((Tiler::get_TileX() == 0 || Tiler::get_TileY() == 0 || bits[Tiler::get_TileX() - 1][Tiler::get_TileY() - 1] || mask[Tiler::get_TileX() - 1][Tiler::get_TileY() - 1]));
                        Tiler::set_UpRight((Tiler::get_TileX() == length - 1 || Tiler::get_TileY() == 0 || bits[Tiler::get_TileX() + 1][Tiler::get_TileY() - 1] || mask[Tiler::get_TileX() + 1][Tiler::get_TileY() - 1]));
                        Tiler::set_DownLeft((Tiler::get_TileX() == 0 || Tiler::get_TileY() == length2 - 1 || bits[Tiler::get_TileX() - 1][Tiler::get_TileY() + 1] || mask[Tiler::get_TileX() - 1][Tiler::get_TileY() + 1]));
                        Tiler::set_DownRight((Tiler::get_TileX() == length - 1 || Tiler::get_TileY() == length2 - 1 || bits[Tiler::get_TileX() + 1][Tiler::get_TileY() + 1] || mask[Tiler::get_TileX() + 1][Tiler::get_TileY() + 1]));
                        break;
                    
                    case Monocle::Tiler::EdgeBehavior::False:
                        Tiler::set_Left((Tiler::get_TileX() != 0 && (bits[Tiler::get_TileX() - 1][Tiler::get_TileY()] || mask[Tiler::get_TileX() - 1][Tiler::get_TileY()])));
                        Tiler::set_Right((Tiler::get_TileX() != length - 1 && (bits[Tiler::get_TileX() + 1][Tiler::get_TileY()] || mask[Tiler::get_TileX() + 1][Tiler::get_TileY()])));
                        Tiler::set_Up((Tiler::get_TileY() != 0 && (bits[Tiler::get_TileX()][Tiler::get_TileY() - 1] || mask[Tiler::get_TileX()][Tiler::get_TileY() - 1])));
                        Tiler::set_Down((Tiler::get_TileY() != length2 - 1 && (bits[Tiler::get_TileX()][Tiler::get_TileY() + 1] || mask[Tiler::get_TileX()][Tiler::get_TileY() + 1])));
                        Tiler::set_UpLeft((Tiler::get_TileX() != 0 && Tiler::get_TileY() != 0 && (bits[Tiler::get_TileX() - 1][Tiler::get_TileY() - 1] || mask[Tiler::get_TileX() - 1][Tiler::get_TileY() - 1])));
                        Tiler::set_UpRight((Tiler::get_TileX() != length - 1 && Tiler::get_TileY() != 0 && (bits[Tiler::get_TileX() + 1][Tiler::get_TileY() - 1] || mask[Tiler::get_TileX() + 1][Tiler::get_TileY() - 1])));
                        Tiler::set_DownLeft((Tiler::get_TileX() != 0 && Tiler::get_TileY() != length2 - 1 && (bits[Tiler::get_TileX() - 1][Tiler::get_TileY() + 1] || mask[Tiler::get_TileX() - 1][Tiler::get_TileY() + 1])));
                        Tiler::set_DownRight((Tiler::get_TileX() != length - 1 && Tiler::get_TileY() != length2 - 1 && (bits[Tiler::get_TileX() + 1][Tiler::get_TileY() + 1] || mask[Tiler::get_TileX() + 1][Tiler::get_TileY() + 1])));
                        break;
                    
                    case Monocle::Tiler::EdgeBehavior::Wrap:
                        Tiler::set_Left((bits[(Tiler::get_TileX() + length - 1) % length][Tiler::get_TileY()] || mask[(Tiler::get_TileX() + length - 1) % length][Tiler::get_TileY()]));
                        Tiler::set_Right((bits[(Tiler::get_TileX() + 1) % length][Tiler::get_TileY()] || mask[(Tiler::get_TileX() + 1) % length][Tiler::get_TileY()]));
                        Tiler::set_Up((bits[Tiler::get_TileX()][(Tiler::get_TileY() + length2 - 1) % length2] || mask[Tiler::get_TileX()][(Tiler::get_TileY() + length2 - 1) % length2]));
                        Tiler::set_Down((bits[Tiler::get_TileX()][(Tiler::get_TileY() + 1) % length2] || mask[Tiler::get_TileX()][(Tiler::get_TileY() + 1) % length2]));
                        Tiler::set_UpLeft((bits[(Tiler::get_TileX() + length - 1) % length][(Tiler::get_TileY() + length2 - 1) % length2] || mask[(Tiler::get_TileX() + length - 1) % length][(Tiler::get_TileY() + length2 - 1) % length2]));
                        Tiler::set_UpRight((bits[(Tiler::get_TileX() + 1) % length][(Tiler::get_TileY() + length2 - 1) % length2] || mask[(Tiler::get_TileX() + 1) % length][(Tiler::get_TileY() + length2 - 1) % length2]));
                        Tiler::set_DownLeft((bits[(Tiler::get_TileX() + length - 1) % length][(Tiler::get_TileY() + 1) % length2] || mask[(Tiler::get_TileX() + length - 1) % length][(Tiler::get_TileY() + 1) % length2]));
                        Tiler::set_DownRight((bits[(Tiler::get_TileX() + 1) % length][(Tiler::get_TileY() + 1) % length2] || mask[(Tiler::get_TileX() + 1) % length][(Tiler::get_TileY() + 1) % length2]));
                        break;
                    
                }
                int32_t num = tileDecider();
                tileOutput(num);
                array[Tiler::get_TileX()][Tiler::get_TileY()] = num;
            }
            System::setter_post_increment_wrap(&Tiler::get_TileY, &Tiler::set_TileY);
        }
        System::setter_post_increment_wrap(&Tiler::get_TileX, &Tiler::set_TileX);
    }
    return array;
}

System::ArrayPtr<std::vector<int32_t>> Tiler::Tile(System::ArrayPtr<std::vector<bool>> bits, System::SharedPtr<AutotileData> autotileData, System::Action<int32_t> tileOutput, int32_t tileWidth, int32_t tileHeight, Tiler::EdgeBehavior edges)
{
    return Tiler::Tile(bits, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&AutotileData::TileHandler, autotileData)), tileOutput, tileWidth, tileHeight, edges);
}

System::ArrayPtr<std::vector<int32_t>> Tiler::Tile(System::ArrayPtr<std::vector<bool>> bits, System::ArrayPtr<std::vector<bool>> mask, System::SharedPtr<AutotileData> autotileData, System::Action<int32_t> tileOutput, int32_t tileWidth, int32_t tileHeight, Tiler::EdgeBehavior edges)
{
    return Tiler::Tile(bits, mask, static_cast<System::Func<int32_t>>(System::Delegate<int32_t()>(&AutotileData::TileHandler, autotileData)), tileOutput, tileWidth, tileHeight, edges);
}

} // namespace Monocle
