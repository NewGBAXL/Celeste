#include "StatsForStadia.h"

#include <system/collections/dictionary.h>

#include "StadiaStat.h"

namespace Celeste {

System::SharedPtr<System::Collections::Generic::Dictionary<StadiaStat, System::String>> StatsForStadia::statToString = System::MakeObject<System::Collections::Generic::Dictionary<StadiaStat, System::String>>();
bool StatsForStadia::ready = false;

void StatsForStadia::MakeRequest()
{
}

void StatsForStadia::Increment(StadiaStat stat, int32_t increment /* = 1*/)
{
}

void StatsForStadia::SetIfLarger(StadiaStat stat, int32_t value)
{
}

void StatsForStadia::BeginFrame(IntPtr handle)
{
}

} // namespace Celeste
