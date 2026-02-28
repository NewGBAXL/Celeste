#pragma once

#include <xml/xml_serializer.h>
#include <system/type_info.h>
#include <system/object_ext.h>
#include <system/io/stream.h>
#include <system/io/memory_stream.h>
#include <system/io/file_stream.h>
#include <system/io/file_mode.h>
#include <system/io/file_info.h>
#include <system/io/file_access.h>
#include <system/io/file.h>
#include <system/io/directory_info.h>
#include <system/exceptions.h>
#include <system/enum_helpers.h>
#include <system/details/dispose_guard.h>
#include <system/default.h>
#include <system/constraints.h>
#include <system/console.h>
#include <system/array.h>
#include <cstdint>

#include "Monocle/ErrorLog.h"

namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200038E RID: 910
class UserIO
{
    typedef UserIO ThisType;
    
public:

    enum class Mode
    {
        Read,
        Write
    };
    
    
public:

    static bool get_Saving();
    static bool get_SavingResult();
    
    static const System::String SaveDataTitle;
    
    static bool Open(UserIO::Mode mode);
    // Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
    // We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
    #if defined(__MSVC__)
    #pragma warning( push )
    #pragma warning(disable : 4715)
    #pragma warning(disable : 4700)
    #pragma warning(disable : 4701)
    #elif defined(__GNUC__)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wreturn-type"
    #endif
    template <typename T>
    static bool Save(System::String path, System::ArrayPtr<uint8_t> data)
    {
        assert_is_cs_class(T);
        
        System::String handle = UserIO::GetHandle(path);
        bool flag = false;
        try
        {
            System::String backupHandle = UserIO::GetBackupHandle(path);
            System::SharedPtr<System::IO::DirectoryInfo> directory = System::MakeObject<System::IO::FileInfo>(handle)->get_Directory();
            if (!directory->get_Exists())
            {
                directory->Create();
            }
            directory = System::MakeObject<System::IO::FileInfo>(backupHandle)->get_Directory();
            if (!directory->get_Exists())
            {
                directory->Create();
            }
            {
                System::SharedPtr<System::IO::FileStream> fileStream = System::IO::File::Open(backupHandle, System::IO::FileMode::Create, System::IO::FileAccess::Write);
                // Clearing resources under 'using' statement
                System::Details::DisposeGuard<1> __dispose_guard_0({ fileStream});
                // ------------------------------------------
                
                try
                {
                    fileStream->Write(data, 0, data->get_Length());
                }
                catch(...)
                {
                    __dispose_guard_0.SetCurrentException(std::current_exception());
                }
            }
            if (!System::ObjectExt::UnknownIsNull(UserIO::Load<T>(path, true)))
            {
                System::IO::File::Copy(backupHandle, handle, true);
                flag = true;
            }
        }
        catch (System::Exception& ex)
        {
            System::Console::WriteLine(System::String(u"ERROR: ") + System::ObjectExt::ToString(ex));
            Monocle::ErrorLog::Write(ex);
        }
        
        if (!flag)
        {
            System::Console::WriteLine(u"Save Failed");
        }
        return flag;
    }
    #if defined(__MSVC__)
    #pragma warning( pop )
    #elif defined(__GNUC__)
    #pragma GCC diagnostic pop
    #endif
    
    // Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
    // We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
    #if defined(__MSVC__)
    #pragma warning( push )
    #pragma warning(disable : 4715)
    #pragma warning(disable : 4700)
    #pragma warning(disable : 4701)
    #elif defined(__GNUC__)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wreturn-type"
    #endif
    template <typename T>
    static T Load(System::String path, bool backup = false)
    {
        assert_is_cs_class(T);
        
        System::String path2 = (!backup) ? UserIO::GetHandle(path) : UserIO::GetBackupHandle(path);
        T result = System::Default<T>();
        try
        {
            if (System::IO::File::Exists(path2))
            {
                {
                    System::SharedPtr<System::IO::FileStream> fileStream = System::IO::File::OpenRead(path2);
                    // Clearing resources under 'using' statement
                    System::Details::DisposeGuard<1> __dispose_guard_0({ fileStream});
                    // ------------------------------------------
                    
                    try
                    {
                        result = UserIO::Deserialize<T>(fileStream);
                    }
                    catch(...)
                    {
                        __dispose_guard_0.SetCurrentException(std::current_exception());
                    }
                }
            }
        }
        catch (System::Exception& ex)
        {
            System::Console::WriteLine(System::String(u"ERROR: ") + System::ObjectExt::ToString(ex));
            Monocle::ErrorLog::Write(ex);
        }
        
        return result;
    }
    #if defined(__MSVC__)
    #pragma warning( pop )
    #elif defined(__GNUC__)
    #pragma GCC diagnostic pop
    #endif
    
    static bool Exists(System::String path);
    static bool Delete(System::String path);
    static void Close();
    // Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
    // We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
    #if defined(__MSVC__)
    #pragma warning( push )
    #pragma warning(disable : 4715)
    #pragma warning(disable : 4700)
    #pragma warning(disable : 4701)
    #elif defined(__GNUC__)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wreturn-type"
    #endif
    template <typename T>
    static System::ArrayPtr<uint8_t> Serialize(T instance)
    {
        System::ArrayPtr<uint8_t> result;
        {
            System::SharedPtr<System::IO::MemoryStream> memoryStream = System::MakeObject<System::IO::MemoryStream>();
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ memoryStream});
            // ------------------------------------------
            
            try
            {
                System::MakeObject<System::Xml::Serialization::XmlSerializer>(System::ObjectExt::GetType<T>())->Serialize(memoryStream, System::ExplicitCast<System::Object>(instance));
                result = memoryStream->ToArray();
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
        return result;
    }
    #if defined(__MSVC__)
    #pragma warning( pop )
    #elif defined(__GNUC__)
    #pragma GCC diagnostic pop
    #endif
    
    static void SaveHandler(bool file, bool settings);
    
private:

    static bool pr_Saving;
    
    static void set_Saving(bool value);
    
    static bool pr_SavingResult;
    
    static void set_SavingResult(bool value);
    
    static const System::String SavePath;
    static const System::String BackupPath;
    static const System::String Extension;
    static bool savingInternal;
    static bool savingFile;
    static bool savingSettings;
    static System::ArrayPtr<uint8_t> savingFileData;
    static System::ArrayPtr<uint8_t> savingSettingsData;
    
    static System::String GetHandle(System::String name);
    static System::String GetBackupHandle(System::String name);
    template <typename T>
    static T Deserialize(System::SharedPtr<System::IO::Stream> stream)
    {
        assert_is_cs_class(T);
        
        return System::ExplicitCast<T>((System::ExplicitCast<System::Object>(System::MakeObject<System::Xml::Serialization::XmlSerializer>(System::ObjectExt::GetType<T>())->Deserialize(stream))));
    }
    
    static System::SharedPtr<System::Collections::IEnumerator> SaveRoutine(bool file, bool settings);
    static void SaveThread();
    
public:
    UserIO() = delete;
};

} // namespace Celeste


