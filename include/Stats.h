#pragma once

#include <system/string.h>
#include <cstdint>

namespace Celeste
{
enum class Stat;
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

// Token: 0x0200038A RID: 906
class Stats
{
    typedef Stats ThisType;
    
public:

    static void MakeRequest();
    static bool Has();
    static void Increment(Stat stat, int32_t increment = 1);
    static int32_t Local(Stat stat);
    static int64_t Global(Stat stat);
    static void Store();
    static System::String Name(Stat stat);
    
private:

    static System::SharedPtr<System::Collections::Generic::Dictionary<Stat, System::String>> statToString;
    static bool ready;
    
public:
    Stats() = delete;
};

} // namespace Celeste


