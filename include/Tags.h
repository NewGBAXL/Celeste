#pragma once

#include <system/shared_ptr.h>

namespace Monocle
{
class BitTag;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200038D RID: 909
class Tags
{
    typedef Tags ThisType;
    
public:

    static System::SharedPtr<Monocle::BitTag> PauseUpdate;
    static System::SharedPtr<Monocle::BitTag> FrozenUpdate;
    static System::SharedPtr<Monocle::BitTag> TransitionUpdate;
    static System::SharedPtr<Monocle::BitTag> HUD;
    static System::SharedPtr<Monocle::BitTag> Persistent;
    static System::SharedPtr<Monocle::BitTag> Global;
    
    static void Initialize();
    
public:
    Tags() = delete;
};

} // namespace Celeste


