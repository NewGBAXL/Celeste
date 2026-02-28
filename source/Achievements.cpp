#include "Achievements.h"

#include <system/object_ext.h>

#include "Stats.h"
#include "Achievement.h"

namespace Celeste {

System::String Achievements::ID(Achievement achievement)
{
    return System::ObjectExt::ToString(achievement);
}

bool Achievements::Has(Achievement achievement)
{
    bool flag;
    return SteamUserStats->GetAchievement(Achievements::ID(achievement), flag) && flag;
}

void Achievements::Register(Achievement achievement)
{
    if (Achievements::Has(achievement))
    {
        return;
    }
    SteamUserStats->SetAchievement(Achievements::ID(achievement));
    Stats::Store();
}

} // namespace Celeste
