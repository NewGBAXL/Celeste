#pragma once

#include <system/array.h>
#include <cstdint>

#include "Player.h"

namespace Celeste
{
class Player;
} // namespace Celeste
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

// Token: 0x02000307 RID: 775
class PlaybackData
{
    typedef PlaybackData ThisType;
    
public:

    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>>>> Tutorials;
    
    static void Load();
    static void Export(System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> list, System::String path);
    static System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> Import(System::ArrayPtr<uint8_t> buffer);
    
public:
    PlaybackData() = delete;
};

} // namespace Celeste


