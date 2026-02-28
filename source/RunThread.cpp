#include "RunThread.h"

#include <system/threading/thread.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/exceptions.h>
#include <system/details/lambda_capture_holder.h>
#include <system/console.h>
#include <system/collections/list.h>
#include <functional>

#include "Monocle/ErrorLog.h"
#include "Monocle/Engine.h"


using namespace Monocle;
namespace Celeste {

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Threading::Thread>>> RunThread::threads = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Threading::Thread>>>();

void RunThread::Start(System::Action<> method, System::String name, bool highPriority /* = false*/)
{
    System::Details::LambdaCaptureHolder<System::Action<>> _lch_method = method;
    System::Action<>& _method = _lch_method.GetCapture();
    System::SharedPtr<System::Threading::Thread> thread = System::MakeObject<System::Threading::Thread>(static_cast<System::Threading::ThreadStart>(static_cast<std::function<void()>>([_lch_method, &_method]() -> void
    {
        RunThread::RunThreadWithLogging(_method);
    })).template AddHeldVariable<System::Threading::ThreadStart>("_method", _method));
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Threading::Thread>>> obj = RunThread::threads;
    
    {
        System::LockContext __guard(obj.GetPointer());
        RunThread::threads->Add(thread);
    }
    thread->set_Name(name);
    thread->set_IsBackground(true);
    if (highPriority)
    {
        thread->set_Priority(System::Threading::ThreadPriority::Highest);
    }
    thread->Start();
}

void RunThread::RunThreadWithLogging(System::Action<> method)
{
    
    {
        auto __finally_guard_0 = ::System::MakeScopeGuard([]()
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Threading::Thread>>> obj = RunThread::threads;
            
            {
                System::LockContext __guard(obj.GetPointer());
                RunThread::threads->Remove(System::Threading::Thread::get_CurrentThread());
            }
        });
        
        try
        {
            method();
        }
        catch (System::Exception& ex)
        {
            System::Console::WriteLine(System::ObjectExt::ToString(ex));
            ErrorLog::Write(ex);
            ErrorLog::Open();
            Engine::get_Instance()->Exit();
        }
    }
}

void RunThread::WaitAll()
{
    for (; ; )
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Threading::Thread>>> obj = RunThread::threads;
        System::SharedPtr<System::Threading::Thread> thread;
        
        {
            System::LockContext __guard(obj.GetPointer());
            if (RunThread::threads->get_Count() == 0)
            {
                break;
            }
            thread = RunThread::threads->idx_get(0);
        }
        thread->Join();
    }
}

} // namespace Celeste
