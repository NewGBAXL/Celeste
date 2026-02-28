#include "Language.h"

#include <system/text/string_builder.h>
#include <system/text/regularexpressions/regex_options.h>
#include <system/text/regularexpressions/regex.h>
#include <system/text/regularexpressions/match_collection.h>
#include <system/text/regularexpressions/match.h>
#include <system/text/regularexpressions/group_collection.h>
#include <system/text/regularexpressions/group.h>
#include <system/text/encoding.h>
#include <system/string_comparison.h>
#include <system/string_comparer.h>
#include <system/primitive_types.h>
#include <system/io/path.h>
#include <system/io/file_stream.h>
#include <system/io/file.h>
#include <system/io/binary_writer.h>
#include <system/io/binary_reader.h>
#include <system/globalization/culture_info.h>
#include <system/enum_helpers.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator.h>
#include <system/collections/ienumerable.h>
#include <system/collections/dictionary.h>
#include <system/array.h>

#include "Monocle/VirtualTexture.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/PixelFontSize.h"
#include "Monocle/PixelFontCharacter.h"
#include "Monocle/PixelFont.h"
#include "Monocle/MTexture.h"
#include "Fonts.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(169147457u, ::Celeste::Language, ThisTypeBaseTypesInfo);

System::SharedPtr<System::Text::RegularExpressions::Regex> Language::command = System::MakeObject<System::Text::RegularExpressions::Regex>(u"\\{(.*?)\\}", System::Text::RegularExpressions::RegexOptions::RightToLeft);
System::SharedPtr<System::Text::RegularExpressions::Regex> Language::insert = System::MakeObject<System::Text::RegularExpressions::Regex>(u"\\{\\+\\s*(.*?)\\}");
System::SharedPtr<System::Text::RegularExpressions::Regex> Language::variable = System::MakeObject<System::Text::RegularExpressions::Regex>(u"^\\w+\\=.*");
System::SharedPtr<System::Text::RegularExpressions::Regex> Language::portrait = System::MakeObject<System::Text::RegularExpressions::Regex>(u"\\[(?<content>[^\\[\\\\]*(?:\\\\.[^\\]\\\\]*)*)\\]", System::Text::RegularExpressions::RegexOptions::IgnoreCase);

System::SharedPtr<Monocle::PixelFont> Language::get_Font()
{
    return Fonts::Get(this->FontFace);
}

System::SharedPtr<Monocle::PixelFontSize> Language::get_FontSize()
{
    return this->get_Font()->Get(this->FontFaceSize);
}

System::String Language::idx_get(System::String name)
{
    return this->Dialog->idx_get(name);
}

bool Language::CanDisplay(System::String text)
{
    System::SharedPtr<PixelFontSize> fontSize = this->get_FontSize();
    for (int32_t i = 0; i < text.get_Length(); i++)
    {
        if (text[i] != u' ' && fontSize->Get((int32_t)text[i]) == nullptr)
        {
            return false;
        }
    }
    return true;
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
void Language::Export(System::String path)
{
    {
        System::SharedPtr<System::IO::BinaryWriter> binaryWriter = System::MakeObject<System::IO::BinaryWriter>(System::IO::File::OpenWrite(path));
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ binaryWriter});
        // ------------------------------------------
        
        try
        {
            binaryWriter->Write(this->Id);
            binaryWriter->Write(this->Label);
            binaryWriter->Write(this->IconPath);
            binaryWriter->Write(this->Order);
            binaryWriter->Write(this->FontFace);
            binaryWriter->Write(this->FontFaceSize);
            binaryWriter->Write(this->SplitRegex);
            binaryWriter->Write(this->CommaCharacters);
            binaryWriter->Write(this->PeriodCharacters);
            binaryWriter->Write(this->Lines);
            binaryWriter->Write(this->Words);
            binaryWriter->Write(this->Dialog->get_Count());
            
            {
                auto keyValuePair_enumerator = (this->Dialog)->GetEnumerator();
                while (keyValuePair_enumerator->MoveNext())
                {
                    auto&& keyValuePair = keyValuePair_enumerator->get_Current();
                    
                    binaryWriter->Write(keyValuePair.get_Key());
                    binaryWriter->Write(keyValuePair.get_Value());
                    binaryWriter->Write(this->Cleaned->idx_get(keyValuePair.get_Key()));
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
System::SharedPtr<Language> Language::FromExport(System::String path)
{
    System::SharedPtr<Language> language = System::MakeObject<Language>();
    {
        System::SharedPtr<System::IO::BinaryReader> binaryReader = System::MakeObject<System::IO::BinaryReader>(System::IO::File::OpenRead(path));
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ binaryReader});
        // ------------------------------------------
        
        try
        {
            language->Id = binaryReader->ReadString();
            language->Label = binaryReader->ReadString();
            language->IconPath = binaryReader->ReadString();
            language->Icon = System::MakeObject<MTexture>(VirtualContent::CreateTexture(System::IO::Path::Combine(u"Dialog", language->IconPath)));
            language->Order = binaryReader->ReadInt32();
            language->FontFace = binaryReader->ReadString();
            language->FontFaceSize = binaryReader->ReadSingle();
            language->SplitRegex = binaryReader->ReadString();
            language->CommaCharacters = binaryReader->ReadString();
            language->PeriodCharacters = binaryReader->ReadString();
            language->Lines = binaryReader->ReadInt32();
            language->Words = binaryReader->ReadInt32();
            int32_t num = binaryReader->ReadInt32();
            for (int32_t i = 0; i < num; i++)
            {
                System::String key = binaryReader->ReadString();
                language->Dialog->idx_set(key, binaryReader->ReadString());
                language->Cleaned->idx_set(key, binaryReader->ReadString());
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return language;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::SharedPtr<Language> Language::FromTxt(System::String path)
{
    System::SharedPtr<Language> language;
    System::String text = u"";
    System::SharedPtr<System::Text::StringBuilder> stringBuilder = System::MakeObject<System::Text::StringBuilder>();
    System::String input = u"";
    
    {
        auto text2_enumerator = (System::IO::File::ReadLines(path, System::Text::Encoding::get_UTF8()))->GetEnumerator();
        while (text2_enumerator->MoveNext())
        {
            auto&& text2 = text2_enumerator->get_Current();
            
            System::String text3 = text2.Trim();
            if (text3.get_Length() > 0 && text3[0] != u'#')
            {
                if (text3.IndexOf(u'[') >= 0)
                {
                    text3 = Language::portrait->Replace(text3, u"{portrait ${content}}");
                }
                text3 = text3.Replace(u"\\#", u"#");
                if (text3.get_Length() > 0)
                {
                    if (Language::variable->IsMatch(text3))
                    {
                        if (!System::String::IsNullOrEmpty(text))
                        {
                            language->Dialog->idx_set(text, stringBuilder->ToString());
                        }
                        System::ArrayPtr<System::String> array = text3.Split(System::MakeArray<char16_t>({u'='}));
                        System::String text4 = array[0].Trim();
                        System::String text5 = (array->get_Length() > 1) ? array[1].Trim() : u"";
                        if (text4.Equals(u"language", System::StringComparison::OrdinalIgnoreCase))
                        {
                            System::ArrayPtr<System::String> array2 = text5.Split(System::MakeArray<char16_t>({u','}));
                            language = System::MakeObject<Language>();
                            language->FontFace.reset();
                            language->Id = array2[0];
                            language->FilePath = System::IO::Path::GetFileName(path);
                            if (array2->get_Length() > 1)
                            {
                                language->Label = array2[1];
                            }
                        }
                        else if (text4.Equals(u"icon", System::StringComparison::OrdinalIgnoreCase))
                        {
                            System::SharedPtr<VirtualTexture> texture = VirtualContent::CreateTexture(System::IO::Path::Combine(u"Dialog", text5));
                            language->IconPath = text5;
                            language->Icon = System::MakeObject<MTexture>(texture);
                        }
                        else if (text4.Equals(u"order", System::StringComparison::OrdinalIgnoreCase))
                        {
                            language->Order = System::Int32::Parse(text5);
                        }
                        else if (text4.Equals(u"font", System::StringComparison::OrdinalIgnoreCase))
                        {
                            System::ArrayPtr<System::String> array3 = text5.Split(System::MakeArray<char16_t>({u','}));
                            language->FontFace = array3[0];
                            language->FontFaceSize = System::Single::Parse(array3[1], System::Globalization::CultureInfo::get_InvariantCulture());
                        }
                        else if (text4.Equals(u"SPLIT_REGEX", System::StringComparison::OrdinalIgnoreCase))
                        {
                            language->SplitRegex = text5;
                        }
                        else if (text4.Equals(u"commas", System::StringComparison::OrdinalIgnoreCase))
                        {
                            language->CommaCharacters = text5;
                        }
                        else if (text4.Equals(u"periods", System::StringComparison::OrdinalIgnoreCase))
                        {
                            language->PeriodCharacters = text5;
                        }
                        else
                        {
                            text = text4;
                            stringBuilder->Clear();
                            stringBuilder->Append(text5);
                        }
                    }
                    else
                    {
                        if (stringBuilder->get_Length() > 0)
                        {
                            System::String text6 = stringBuilder->ToString();
                            if (!text6.EndsWith(u"{break}") && !text6.EndsWith(u"{n}") && Language::command->Replace(input, u"").get_Length() > 0)
                            {
                                stringBuilder->Append(u"{break}");
                            }
                        }
                        stringBuilder->Append(text3);
                    }
                    input = text3;
                }
            }
        }
    }
    if (!System::String::IsNullOrEmpty(text))
    {
        language->Dialog->idx_set(text, stringBuilder->ToString());
    }
    System::SharedPtr<System::Collections::Generic::List<System::String>> list = System::MakeObject<System::Collections::Generic::List<System::String>>();
    
    {
        auto keyValuePair_enumerator = (language->Dialog)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            list->Add(keyValuePair.get_Key());
        }
    }
    
    {
        auto key_enumerator = (list)->GetEnumerator();
        while (key_enumerator->MoveNext())
        {
            auto&& key = key_enumerator->get_Current();
            
            System::String text7 = language->Dialog->idx_get(key);
            System::SharedPtr<System::Text::RegularExpressions::MatchCollection> matchCollection;
            while (matchCollection == nullptr || matchCollection->get_Count() > 0)
            {
                matchCollection = Language::insert->Matches(text7);
                for (int32_t i = 0; i < matchCollection->get_Count(); i++)
                {
                    System::SharedPtr<System::Text::RegularExpressions::Match> match = matchCollection->idx_get(i);
                    System::String value = match->get_Groups()->idx_get(1)->get_Value();
                    System::String newValue;
                    if (language->Dialog->TryGetValue(value, newValue))
                    {
                        text7 = text7.Replace(match->get_Value(), newValue);
                    }
                    else
                    {
                        text7 = text7.Replace(match->get_Value(), u"[XXX]");
                    }
                }
            }
            language->Dialog->idx_set(key, text7);
        }
    }
    language->Lines = 0;
    language->Words = 0;
    
    {
        auto key2_enumerator = (list)->GetEnumerator();
        while (key2_enumerator->MoveNext())
        {
            auto&& key2 = key2_enumerator->get_Current();
            
            System::String text8 = language->Dialog->idx_get(key2);
            if (text8.IndexOf(u'{') >= 0)
            {
                text8 = text8.Replace(u"{n}", u"\n");
                text8 = text8.Replace(u"{break}", u"\n");
                text8 = Language::command->Replace(text8, u"");
            }
            language->Cleaned->Add(key2, text8);
        }
    }
    return language;
}

void Language::Dispose()
{
    if (this->Icon->get_Texture() != nullptr && !this->Icon->get_Texture()->get_IsDisposed())
    {
        this->Icon->get_Texture()->Dispose();
    }
}

Language::Language() : Order(100), FontFaceSize(0), SplitRegex(u"(\\s|\\{|\\})"), CommaCharacters(u",")
    , PeriodCharacters(u".!?"), Lines(0), Words(0)
    , Dialog(System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::String>>(System::StringComparer::get_OrdinalIgnoreCase()))
    , Cleaned(System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::String>>(System::StringComparer::get_OrdinalIgnoreCase()))
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Language::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Language::Icon", this->Icon);
    result.Add("Celeste::Language::Dialog", this->Dialog);
    result.Add("Celeste::Language::Cleaned", this->Cleaned);
}
#endif

} // namespace Celeste
