#pragma once

#include "Monocle/CheatListener.h"

namespace Celeste
{
class Level;
} // namespace Celeste

namespace Celeste {

// Token: 0x020001CE RID: 462
class UnlockEverythingThingy : public Monocle::CheatListener
{
    typedef UnlockEverythingThingy ThisType;
    typedef Monocle::CheatListener BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    UnlockEverythingThingy();
    
    void EnteredCheat();
    void UnlockEverything(System::SharedPtr<Level> level);
    
protected:

    virtual ~UnlockEverythingThingy();
    
};

} // namespace Celeste


