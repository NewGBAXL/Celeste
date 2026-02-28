#include "Monocle/ErrorLog.h"

#include <system/text/string_builder.h>
#include <system/object_ext.h>
#include <system/io/stream_writer.h>
#include <system/io/stream_reader.h>
#include <system/io/path.h>
#include <system/io/file.h>
#include <system/io/directory.h>
#include <system/diagnostics/process.h>
#include <system/date_time.h>

#include "Monocle/Engine.h"

namespace Monocle {

const System::String ErrorLog::Filename = u"error_log.txt";
const System::String ErrorLog::Marker = u"==========================================";

void ErrorLog::Write(System::Exception e)
{
    ErrorLog::Write(System::ObjectExt::ToString(e));
}

void ErrorLog::Write(System::String str)
{
    System::SharedPtr<System::Text::StringBuilder> stringBuilder = System::MakeObject<System::Text::StringBuilder>();
    System::String text = u"";
    if (System::IO::Path::IsPathRooted(u"error_log.txt"))
    {
        System::String directoryName = System::IO::Path::GetDirectoryName(u"error_log.txt");
        if (!System::IO::Directory::Exists(directoryName))
        {
            System::IO::Directory::CreateDirectory_(directoryName);
        }
    }
    if (System::IO::File::Exists(u"error_log.txt"))
    {
        System::SharedPtr<System::IO::StreamReader> streamReader = System::MakeObject<System::IO::StreamReader>(u"error_log.txt");
        text = streamReader->ReadToEnd();
        streamReader->Close();
        if (!text.Contains(u"=========================================="))
        {
            text = u"";
        }
    }
    if (Engine::get_Instance() != nullptr)
    {
        stringBuilder->Append(Engine::get_Instance()->Title);
    }
    else
    {
        stringBuilder->Append(u"Monocle Engine");
    }
    stringBuilder->AppendLine(u" Error Log");
    stringBuilder->AppendLine(u"==========================================");
    stringBuilder->AppendLine();
    if (Engine::get_Instance() != nullptr && Engine::get_Instance()->Version != nullptr)
    {
        stringBuilder->Append(u"Ver ");
        stringBuilder->AppendLine(System::ObjectExt::ToString(Engine::get_Instance()->Version));
    }
    stringBuilder->AppendLine(System::ObjectExt::ToString(System::DateTime::get_Now()));
    stringBuilder->AppendLine(str);
    if (text != u"")
    {
        int32_t startIndex = text.IndexOf(u"==========================================") + System::String(u"==========================================").get_Length();
        System::String value = text.Substring(startIndex);
        stringBuilder->AppendLine(value);
    }
    System::SharedPtr<System::IO::StreamWriter> streamWriter = System::MakeObject<System::IO::StreamWriter>(u"error_log.txt", false);
    streamWriter->Write(stringBuilder->ToString());
    streamWriter->Close();
}

void ErrorLog::Open()
{
    if (System::IO::File::Exists(u"error_log.txt"))
    {
        System::Diagnostics::Process::Start(u"error_log.txt");
    }
}

} // namespace Monocle
