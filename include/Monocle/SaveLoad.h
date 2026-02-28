#pragma once

#include <xml/xml_serializer.h>
#include <system/type_info.h>
#include <system/object_ext.h>
#include <system/io/file_stream.h>
#include <system/io/file_mode.h>
#include <system/io/file.h>
#include <system/details/dispose_guard.h>
#include <system/default.h>

namespace Monocle {

// Token: 0x02000133 RID: 307
class SaveLoad
{
    typedef SaveLoad ThisType;
    
public:

    enum class SerializeModes
    {
        Binary,
        XML
    };
    
    
public:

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
    static void SerializeToFile(T obj, System::String filepath, SaveLoad::SerializeModes mode)
    {
        {
            System::SharedPtr<System::IO::FileStream> fileStream = System::MakeObject<System::IO::FileStream>(filepath, System::IO::FileMode::Create);
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ fileStream});
            // ------------------------------------------
            
            try
            {
                if (mode == Monocle::SaveLoad::SerializeModes::Binary)
                {
                    System::MakeObject<System::Runtime::Serialization::Formatters::Binary::BinaryFormatter>()->Serialize(fileStream, System::ExplicitCast<System::Object>(obj));
                }
                else if (mode == Monocle::SaveLoad::SerializeModes::XML)
                {
                    System::MakeObject<System::Xml::Serialization::XmlSerializer>(System::ObjectExt::GetType<T>())->Serialize(fileStream, System::ExplicitCast<System::Object>(obj));
                }
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
    }
    #if defined(__MSVC__)
    #pragma warning( pop )
    #elif defined(__GNUC__)
    #pragma GCC diagnostic pop
    #endif
    
    template <typename T>
    static bool SafeSerializeToFile(T obj, System::String filepath, SaveLoad::SerializeModes mode)
    {
        bool result;
        try
        {
            SaveLoad::SerializeToFile<T>(obj, filepath, mode);
            result = true;
        }
        catch (...)
        {
            result = false;
        }
        
        return result;
    }
    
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
    static T DeserializeFromFile(System::String filepath, SaveLoad::SerializeModes mode)
    {
        T result;
        {
            System::SharedPtr<System::IO::FileStream> fileStream = System::IO::File::OpenRead(filepath);
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ fileStream});
            // ------------------------------------------
            
            try
            {
                if (mode == Monocle::SaveLoad::SerializeModes::Binary)
                {
                    result = System::ExplicitCast<T>((System::ExplicitCast<System::Object>(System::MakeObject<System::Runtime::Serialization::Formatters::Binary::BinaryFormatter>()->Deserialize(fileStream))));
                }
                else
                {
                    result = System::ExplicitCast<T>((System::ExplicitCast<System::Object>(System::MakeObject<System::Xml::Serialization::XmlSerializer>(System::ObjectExt::GetType<T>())->Deserialize(fileStream))));
                }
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
    
    template <typename T>
    static T SafeDeserializeFromFile(System::String filepath, SaveLoad::SerializeModes mode, bool debugUnsafe = false)
    {
        if (System::IO::File::Exists(filepath))
        {
            if (debugUnsafe)
            {
                return SaveLoad::DeserializeFromFile<T>(filepath, mode);
            }
            try
            {
                return SaveLoad::DeserializeFromFile<T>(filepath, mode);
            }
            catch (...)
            {
                return System::Default<T>();
            }
            
        }
        return System::Default<T>();
    }
    
    template <typename T>
    static T SafeDeserializeFromFile(System::String filepath, SaveLoad::SerializeModes mode, bool& loadError, bool debugUnsafe = false)
    {
        if (System::IO::File::Exists(filepath))
        {
            if (debugUnsafe)
            {
                loadError = false;
                return SaveLoad::DeserializeFromFile<T>(filepath, mode);
            }
            try
            {
                loadError = false;
                return SaveLoad::DeserializeFromFile<T>(filepath, mode);
            }
            catch (...)
            {
                loadError = true;
                return System::Default<T>();
            }
            
        }
        loadError = false;
        return System::Default<T>();
    }
    
    
public:
    SaveLoad() = delete;
};

} // namespace Monocle


