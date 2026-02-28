#include "DeathData.h"

#include <system/scope_guard.h>
#include <system/math.h>

#include "Monocle/Draw.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4023053557u, ::Celeste::DeathData, ThisTypeBaseTypesInfo);

DeathData::DeathData(Microsoft::Xna::Framework::Vector2 position) : Amount(0)
{
    this->Position = position;
    this->Amount = 1;
}

DeathData::DeathData(System::SharedPtr<DeathData> old, Microsoft::Xna::Framework::Vector2 add) : Amount(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = Microsoft::Xna::Framework::Vector2::Lerp(old->Position, add, 1.f / (float)(old->Amount + 1));
    this->Amount = old->Amount + 1;
}

bool DeathData::CombinesWith(Microsoft::Xna::Framework::Vector2 position)
{
    return Microsoft::Xna::Framework::Vector2::DistanceSquared(this->Position, position) <= 100.f;
}

void DeathData::Render()
{
    float scale = System::Math::Min(0.7f, 0.3f + 0.1f * (float)this->Amount);
    int32_t num = System::Math::Min(6, this->Amount + 1);
    Draw::Rect(this->Position.X - (float)num, this->Position.Y - (float)num, (float)(num * 2), (float)(num * 2), Microsoft::Xna::Framework::Color::get_Red() * scale);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DeathData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::DeathData::Position", this->Position);
}
#endif

} // namespace Celeste
