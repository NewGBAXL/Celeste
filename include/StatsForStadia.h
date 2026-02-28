#pragma once

#include <system/string.h>
#include <cstdint>

namespace Celeste
{
enum class StadiaStat;
} // namespace Celeste
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200038C RID: 908
class StatsForStadia
{
    typedef StatsForStadia ThisType;
    
public:

    static void MakeRequest();
    static void Increment(StadiaStat stat, int32_t increment = 1);
    static void SetIfLarger(StadiaStat stat, int32_t value);
    static void BeginFrame(IntPtr handle);
    
private:

    static System::SharedPtr<System::Collections::Generic::Dictionary<StadiaStat, System::String>> statToString;
    static bool ready;
    
public:
    StatsForStadia() = delete;
};

} // namespace Celeste


