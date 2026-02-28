#pragma once

#include <system/shared_ptr.h>

namespace Monocle
{
class ParticleType;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000315 RID: 789
class ParticleTypes
{
    typedef ParticleTypes ThisType;
    
public:

    static System::SharedPtr<Monocle::ParticleType> Dust;
    static System::SharedPtr<Monocle::ParticleType> SparkyDust;
    static System::SharedPtr<Monocle::ParticleType> Chimney;
    static System::SharedPtr<Monocle::ParticleType> Steam;
    static System::SharedPtr<Monocle::ParticleType> VentDust;
    
    static void Load();
    
public:
    ParticleTypes() = delete;
};

} // namespace Celeste


