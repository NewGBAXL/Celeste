#pragma once

#include <system/shared_ptr.h>
#include <system/action.h>

namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
class String;
namespace Threading
{
class Thread;
} // namespace Threading
} // namespace System

namespace Celeste {

// Token: 0x02000382 RID: 898
class RunThread
{
    typedef RunThread ThisType;
    
public:

    static void Start(System::Action<> method, System::String name, bool highPriority = false);
    static void WaitAll();
    
private:

    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Threading::Thread>>> threads;
    
    static void RunThreadWithLogging(System::Action<> method);
    
public:
    RunThread() = delete;
};

} // namespace Celeste


