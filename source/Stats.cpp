#include "Stats.h"

#include <system/object_ext.h>
#include <system/collections/dictionary.h>

#include "Stat.h"
#include "Language.h"
#include "Dialog.h"

namespace Celeste {

System::SharedPtr<System::Collections::Generic::Dictionary<Stat, System::String>> Stats::statToString = System::MakeObject<System::Collections::Generic::Dictionary<Stat, System::String>>();
bool Stats::ready = false;

void Stats::MakeRequest()
{
    Stats::ready = SteamUserStats->RequestCurrentStats();
    SteamUserStats->RequestGlobalStats(0);
}

bool Stats::Has()
{
    return Stats::ready;
}

void Stats::Increment(Stat stat, int32_t increment /* = 1*/)
{
    if (Stats::ready)
    {
        System::String text;
        if (!Stats::statToString->TryGetValue(stat, text))
        {
            Stats::statToString->Add(stat, text = System::ObjectExt::ToString(stat));
        }
        int32_t num;
        if (SteamUserStats->GetStat(text, num))
        {
            SteamUserStats->SetStat(text, num + increment);
        }
    }
}

int32_t Stats::Local(Stat stat)
{
    int32_t result = 0;
    if (Stats::ready)
    {
        System::String text;
        if (!Stats::statToString->TryGetValue(stat, text))
        {
            Stats::statToString->Add(stat, text = System::ObjectExt::ToString(stat));
        }
        SteamUserStats->GetStat(text, result);
    }
    return result;
}

int64_t Stats::Global(Stat stat)
{
    int64_t result = INT64_C(0);
    if (Stats::ready)
    {
        System::String text;
        if (!Stats::statToString->TryGetValue(stat, text))
        {
            Stats::statToString->Add(stat, text = System::ObjectExt::ToString(stat));
        }
        SteamUserStats->GetGlobalStat(text, result);
    }
    return result;
}

void Stats::Store()
{
    if (Stats::ready)
    {
        SteamUserStats->StoreStats();
    }
}

System::String Stats::Name(Stat stat)
{
    return Dialog::Clean(System::String(u"STAT_") + System::ObjectExt::ToString(stat), nullptr);
}

} // namespace Celeste
