#include "Fonts.h"

#include <xml/xml_reader_settings.h>
#include <xml/xml_reader.h>
#include <xml/xml_node_type.h>
#include <system/object_ext.h>
#include <system/io/search_option.h>
#include <system/io/path.h>
#include <system/io/file_stream.h>
#include <system/io/file.h>
#include <system/io/directory.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>
#include <system/array.h>

#include "Monocle/PixelFontSize.h"
#include "Monocle/PixelFont.h"
#include "Monocle/Engine.h"
#include "Monocle/Commands_.h"
#include "Monocle/Atlas.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Collections::Generic::List<System::String>>>> Fonts::paths = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Collections::Generic::List<System::String>>>>();
System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Monocle::PixelFont>>> Fonts::loadedFonts = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<PixelFont>>>();

System::SharedPtr<Monocle::PixelFont> Fonts::Load(System::String face)
{
    System::SharedPtr<PixelFont> pixelFont;
    System::SharedPtr<System::Collections::Generic::List<System::String>> list;
    if (!Fonts::loadedFonts->TryGetValue(face, pixelFont) && Fonts::paths->TryGetValue(face, list))
    {
        Fonts::loadedFonts->Add(face, pixelFont = System::MakeObject<PixelFont>(face));
        
        {
            auto path_enumerator = (list)->GetEnumerator();
            while (path_enumerator->MoveNext())
            {
                auto&& path = path_enumerator->get_Current();
                
                pixelFont->AddFontSize(path, GFX::Gui, false);
            }
        }
    }
    return pixelFont;
}

System::SharedPtr<Monocle::PixelFont> Fonts::Get(System::String face)
{
    System::SharedPtr<PixelFont> result;
    if (Fonts::loadedFonts->TryGetValue(face, result))
    {
        return result;
    }
    return nullptr;
}

void Fonts::Unload(System::String face)
{
    System::SharedPtr<PixelFont> pixelFont;
    if (Fonts::loadedFonts->TryGetValue(face, pixelFont))
    {
        pixelFont->Dispose();
        Fonts::loadedFonts->Remove(face);
    }
}

void Fonts::Reload()
{
    System::SharedPtr<System::Collections::Generic::List<System::String>> list = System::MakeObject<System::Collections::Generic::List<System::String>>();
    
    {
        auto item_enumerator = (Fonts::loadedFonts->get_Keys())->GetEnumerator();
        while (item_enumerator->MoveNext())
        {
            auto&& item = item_enumerator->get_Current();
            
            list->Add(item);
        }
    }
    
    {
        auto text_enumerator = (list)->GetEnumerator();
        while (text_enumerator->MoveNext())
        {
            auto&& text = text_enumerator->get_Current();
            
            Fonts::loadedFonts->idx_get(text)->Dispose();
            Fonts::Load(text);
        }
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
void Fonts::Prepare()
{
    System::SharedPtr<System::Xml::XmlReaderSettings> xmlReaderSettings = System::MakeObject<System::Xml::XmlReaderSettings>();
    xmlReaderSettings->set_CloseInput(true);
    
    {
        for (System::String text : System::IO::Directory::GetFiles(System::IO::Path::Combine(Engine::get_ContentDirectory(), u"Dialog"), u"*.fnt", System::IO::SearchOption::AllDirectories))
        {
            System::String text2;
            {
                System::SharedPtr<System::Xml::XmlReader> xmlReader = System::Xml::XmlReader::Create(System::IO::File::OpenRead(text), xmlReaderSettings);
                // Clearing resources under 'using' statement
                System::Details::DisposeGuard<1> __dispose_guard_0({ xmlReader});
                // ------------------------------------------
                
                try
                {
                    while (xmlReader->Read())
                    {
                        if (xmlReader->get_NodeType() == System::Xml::XmlNodeType::Element && xmlReader->get_Name() == u"info")
                        {
                            text2 = xmlReader->GetAttribute(u"face");
                        }
                    }
                }
                catch(...)
                {
                    __dispose_guard_0.SetCurrentException(std::current_exception());
                }
            }
            if (text2 != nullptr)
            {
                System::SharedPtr<System::Collections::Generic::List<System::String>> list;
                if (!Fonts::paths->TryGetValue(text2, list))
                {
                    Fonts::paths->Add(text2, list = System::MakeObject<System::Collections::Generic::List<System::String>>());
                }
                list->Add(text);
            }
        }
        
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void Fonts::Log()
{
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(u"EXISTING FONTS:"));
    
    {
        auto keyValuePair_enumerator = (Fonts::paths)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String(u" - ") + keyValuePair.get_Key()));
            
            {
                auto str_enumerator = (keyValuePair.get_Value())->GetEnumerator();
                while (str_enumerator->MoveNext())
                {
                    auto&& str = str_enumerator->get_Current();
                    
                    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String(u" - > ") + str));
                }
            }
        }
    }
    Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(u"LOADED:"));
    
    {
        auto keyValuePair2_enumerator = (Fonts::loadedFonts)->GetEnumerator();
        while (keyValuePair2_enumerator->MoveNext())
        {
            auto&& keyValuePair2 = keyValuePair2_enumerator->get_Current();
            
            Engine::get_Commands()->Log(System::ExplicitCast<System::Object>(System::String(u" - ") + keyValuePair2.get_Key()));
        }
    }
}

} // namespace Celeste
