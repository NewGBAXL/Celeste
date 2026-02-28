#pragma once

#include <system/shared_ptr.h>

namespace Monocle
{
class Atlas;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000241 RID: 577
class OVR
{
    typedef OVR ThisType;
    
public:

    static bool get_Loaded();
    
    static System::SharedPtr<Monocle::Atlas> Atlas;
    
    static void Load();
    static void Unload();
    
private:

    static bool pr_Loaded;
    
    static void set_Loaded(bool value);
    
public:
    OVR() = delete;
};

} // namespace Celeste


