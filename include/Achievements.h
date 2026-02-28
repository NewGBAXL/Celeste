#pragma once


namespace Celeste
{
enum class Achievement;
} // namespace Celeste
namespace System
{
class String;
} // namespace System

namespace Celeste {

// Token: 0x0200024D RID: 589
class Achievements
{
    typedef Achievements ThisType;
    
public:

    static System::String ID(Achievement achievement);
    static bool Has(Achievement achievement);
    static void Register(Achievement achievement);
    
public:
    Achievements() = delete;
};

} // namespace Celeste


