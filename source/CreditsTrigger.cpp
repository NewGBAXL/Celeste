#include "CreditsTrigger.h"

#include <system/scope_guard.h>

#include "EntityData.h"
#include "CS07_Credits.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(2724970343u, ::Celeste::CreditsTrigger, ThisTypeBaseTypesInfo);

CreditsTrigger::CreditsTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Event = data->Attr(u"event", u"");
}

void CreditsTrigger::OnEnter(System::SharedPtr<Player> player)
{
    this->Triggered = true;
    if (CS07_Credits::Instance != nullptr)
    {
        CS07_Credits::Instance->Event = this->Event;
    }
}

CreditsTrigger::~CreditsTrigger()
{
}

} // namespace Celeste
