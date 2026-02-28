#include "PlaybackData.h"

#include <system/io/stream.h>
#include <system/io/seekorigin.h>
#include <system/io/path.h>
#include <system/io/memory_stream.h>
#include <system/io/file_stream.h>
#include <system/io/file.h>
#include <system/io/directory.h>
#include <system/io/binary_writer.h>
#include <system/io/binary_reader.h>
#include <system/details/dispose_guard.h>
#include <system/collections/dictionary.h>

#include "Monocle/Engine.h"
#include "Facings.h"


using namespace Monocle;
namespace Celeste {

System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>>>> PlaybackData::Tutorials = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>>>>();

void PlaybackData::Load()
{
    for (System::String path : System::IO::Directory::GetFiles(System::IO::Path::Combine(Engine::get_ContentDirectory(), u"Tutorials")))
    {
        System::String fileNameWithoutExtension = System::IO::Path::GetFileNameWithoutExtension(path);
        System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> value = PlaybackData::Import(System::IO::File::ReadAllBytes(path));
        PlaybackData::Tutorials->idx_set(fileNameWithoutExtension, value);
    }
    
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
void PlaybackData::Export(System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> list, System::String path)
{
    float timeStamp = list->idx_get(0).TimeStamp;
    Microsoft::Xna::Framework::Vector2 position = list->idx_get(0).Position;
    {
        System::SharedPtr<System::IO::BinaryWriter> binaryWriter = System::MakeObject<System::IO::BinaryWriter>(System::IO::File::OpenWrite(path));
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ binaryWriter});
        // ------------------------------------------
        
        try
        {
            binaryWriter->Write(u"TIMELINE");
            binaryWriter->Write(2);
            binaryWriter->Write(list->get_Count());
            
            {
                auto chaserState_enumerator = (list)->GetEnumerator();
                while (chaserState_enumerator->MoveNext())
                {
                    auto&& chaserState = chaserState_enumerator->get_Current();
                    
                    binaryWriter->Write(chaserState.Position.X - position.X);
                    binaryWriter->Write(chaserState.Position.Y - position.Y);
                    binaryWriter->Write(chaserState.TimeStamp - timeStamp);
                    binaryWriter->Write(chaserState.Animation);
                    binaryWriter->Write((int32_t)chaserState.Facing);
                    binaryWriter->Write(chaserState.OnGround);
                    System::SharedPtr<System::IO::BinaryWriter> binaryWriter2 = binaryWriter;
                    Microsoft::Xna::Framework::Color hairColor = chaserState.HairColor;
                    binaryWriter2->Write(hairColor.get_R());
                    System::SharedPtr<System::IO::BinaryWriter> binaryWriter3 = binaryWriter;
                    hairColor = chaserState.HairColor;
                    binaryWriter3->Write(hairColor.get_G());
                    System::SharedPtr<System::IO::BinaryWriter> binaryWriter4 = binaryWriter;
                    hairColor = chaserState.HairColor;
                    binaryWriter4->Write(hairColor.get_B());
                    binaryWriter->Write(chaserState.Depth);
                    binaryWriter->Write(chaserState.Scale.X);
                    binaryWriter->Write(chaserState.Scale.Y);
                    binaryWriter->Write(chaserState.DashDirection.X);
                    binaryWriter->Write(chaserState.DashDirection.Y);
                }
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
System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> PlaybackData::Import(System::ArrayPtr<uint8_t> buffer)
{
    System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> list = System::MakeObject<System::Collections::Generic::List<Player::ChaserState>>();
    {
        System::SharedPtr<System::IO::BinaryReader> binaryReader = System::MakeObject<System::IO::BinaryReader>(System::MakeObject<System::IO::MemoryStream>(buffer));
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ binaryReader});
        // ------------------------------------------
        
        try
        {
            int32_t num = 1;
            if (binaryReader->ReadString() == u"TIMELINE")
            {
                num = binaryReader->ReadInt32();
            }
            else
            {
                binaryReader->get_BaseStream()->Seek(INT64_C(0), System::IO::SeekOrigin::Begin);
            }
            int32_t num2 = binaryReader->ReadInt32();
            for (int32_t i = 0; i < num2; i++)
            {
                Player::ChaserState chaserState = System::Default<Player::ChaserState>();
                chaserState.Position.X = binaryReader->ReadSingle();
                chaserState.Position.Y = binaryReader->ReadSingle();
                chaserState.TimeStamp = binaryReader->ReadSingle();
                chaserState.Animation = binaryReader->ReadString();
                chaserState.Facing = (Facings)binaryReader->ReadInt32();
                chaserState.OnGround = binaryReader->ReadBoolean();
                chaserState.HairColor = Microsoft::Xna::Framework::Color((int32_t)binaryReader->ReadByte(), (int32_t)binaryReader->ReadByte(), (int32_t)binaryReader->ReadByte(), 255);
                chaserState.Depth = binaryReader->ReadInt32();
                chaserState.Sounds = 0;
                if (num == 1)
                {
                    chaserState.Scale = Microsoft::Xna::Framework::Vector2((float)chaserState.Facing, 1.f);
                    chaserState.DashDirection = Microsoft::Xna::Framework::Vector2::get_Zero();
                }
                else
                {
                    chaserState.Scale.X = binaryReader->ReadSingle();
                    chaserState.Scale.Y = binaryReader->ReadSingle();
                    chaserState.DashDirection.X = binaryReader->ReadSingle();
                    chaserState.DashDirection.Y = binaryReader->ReadSingle();
                }
                list->Add(chaserState);
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return list;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

} // namespace Celeste
