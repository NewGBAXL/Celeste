#pragma once

#include <system/object.h>
#include <cstdint>

namespace Celeste {

// Token: 0x02000317 RID: 791
class PlayerInventory : public System::Object, public System::Details::BoxableObjectBase
{
    typedef PlayerInventory ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static PlayerInventory Prologue;
    static PlayerInventory Default;
    static PlayerInventory OldSite;
    static PlayerInventory CH6End;
    static PlayerInventory TheSummit;
    static PlayerInventory Core;
    static PlayerInventory Farewell;
    int32_t Dashes;
    bool DreamDash;
    bool Backpack;
    bool NoRefills;
    
    PlayerInventory(int32_t dashes = 1, bool dreamDash = true, bool backpack = true, bool noRefills = false);
    PlayerInventory();
    
};

} // namespace Celeste


