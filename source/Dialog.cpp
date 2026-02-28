#include "Dialog.h"

#include <system/timespan.h>
#include <system/text/string_builder.h>
#include <system/text/regularexpressions/regex.h>
#include <system/text/regularexpressions/match_collection.h>
#include <system/text/regularexpressions/match.h>
#include <system/text/encoding.h>
#include <system/string_extra.h>
#include <system/object_ext.h>
#include <system/linq/enumerable.h>
#include <system/io/search_option.h>
#include <system/io/path.h>
#include <system/io/file.h>
#include <system/io/directory.h>
#include <system/func.h>
#include <system/exceptions.h>
#include <system/convert.h>
#include <system/console.h>
#include <system/comparison.h>
#include <system/collections/list.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator.h>
#include <system/collections/ienumerable.h>
#include <system/collections/hashset.h>
#include <system/collections/dictionary.h>

#include "Settings.h"
#include "Monocle/PixelFontSize.h"
#include "Monocle/PixelFontCharacter.h"
#include "Monocle/Engine.h"


using namespace Monocle;
namespace Celeste {

System::SharedPtr<Celeste::Language> Dialog::Language;
System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Celeste::Language>>> Dialog::Languages;
System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Celeste::Language>>> Dialog::OrderedLanguages;
System::ArrayPtr<System::String> Dialog::LanguageDataVariables;
const System::String Dialog::path = u"Dialog";

Dialog::__StaticConstructor__ Dialog::s_constructor__;

int32_t Dialog::_anonymous_method_0(System::SharedPtr<Celeste::Language> a, System::SharedPtr<Celeste::Language> b)
{
    if (a->Order != b->Order)
    {
        return a->Order - b->Order;
    }
    return a->Id.CompareTo(b->Id);
}

void Dialog::Load()
{
    Dialog::Language.reset();
    Dialog::Languages = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Celeste::Language>>>();
    System::ArrayPtr<System::String> files = System::IO::Directory::GetFiles(System::IO::Path::Combine(Engine::get_ContentDirectory(), u"Dialog"), u"*.txt", System::IO::SearchOption::AllDirectories);
    for (int32_t i = 0; i < files->get_Length(); i++)
    {
        Dialog::LoadLanguage(files[i]);
    }
    if (Settings::Instance != nullptr && Settings::Instance->Language != nullptr && Dialog::Languages->ContainsKey(Settings::Instance->Language))
    {
        Dialog::Language = Dialog::Languages->idx_get(Settings::Instance->Language);
    }
    else if (Dialog::Languages->ContainsKey(u"english"))
    {
        Dialog::Language = Dialog::Languages->idx_get(u"english");
    }
    else
    {
        if (Dialog::Languages->get_Count() <= 0)
        {
            throw System::Exception(u"Missing Language Files");
        }
        Dialog::Language = Dialog::Languages->LINQ_ElementAt(0).get_Value();
    }
    Settings::Instance->Language = Dialog::Language->Id;
    Dialog::OrderedLanguages = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Celeste::Language>>>();
    
    {
        auto keyValuePair_enumerator = (Dialog::Languages)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            Dialog::OrderedLanguages->Add(keyValuePair.get_Value());
        }
    }
    Dialog::OrderedLanguages->Sort(static_cast<System::Comparison<System::SharedPtr<Celeste::Language>>>(&Dialog::_anonymous_method_0), true);
}

System::SharedPtr<Celeste::Language> Dialog::LoadLanguage(System::String filename)
{
    System::SharedPtr<Celeste::Language> language;
    if (System::IO::File::Exists(filename + u".export"))
    {
        language = Celeste::Language::FromExport(filename + u".export");
    }
    else
    {
        language = Celeste::Language::FromTxt(filename);
    }
    if (language != nullptr)
    {
        Dialog::Languages->idx_set(language->Id, language);
    }
    return language;
}

void Dialog::Unload()
{
    
    {
        auto keyValuePair_enumerator = (Dialog::Languages)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            keyValuePair.get_Value()->Dispose();
        }
    }
    Dialog::Languages->Clear();
    Dialog::Language.reset();
    Dialog::OrderedLanguages->Clear();
    Dialog::OrderedLanguages.reset();
}

bool Dialog::Has(System::String name, System::SharedPtr<Celeste::Language> language /* = nullptr*/)
{
    if (language == nullptr)
    {
        language = Dialog::Language;
    }
    return language->Dialog->ContainsKey(name);
}

System::String Dialog::Get(System::String name, System::SharedPtr<Celeste::Language> language /* = nullptr*/)
{
    if (language == nullptr)
    {
        language = Dialog::Language;
    }
    System::String result = u"";
    if (language->Dialog->TryGetValue(name, result))
    {
        return result;
    }
    return u"XXX";
}

System::String Dialog::Clean(System::String name, System::SharedPtr<Celeste::Language> language /* = nullptr*/)
{
    if (language == nullptr)
    {
        language = Dialog::Language;
    }
    System::String result = u"";
    if (language->Cleaned->TryGetValue(name, result))
    {
        return result;
    }
    return u"XXX";
}

System::String Dialog::Time(int64_t ticks)
{
    System::TimeSpan timeSpan = System::TimeSpan::FromTicks(ticks);
    if ((int32_t)timeSpan.get_TotalHours() > 0)
    {
        return System::Convert::ToString(((int32_t)timeSpan.get_TotalHours())) + timeSpan.ToString(u"\\:mm\\:ss\\.fff");
    }
    return System::Convert::ToString(timeSpan.get_Minutes()) + timeSpan.ToString(u"\\:ss\\.fff");
}

System::String Dialog::FileTime(int64_t ticks)
{
    System::TimeSpan timeSpan = System::TimeSpan::FromTicks(ticks);
    if (timeSpan.get_TotalHours() >= 1.0)
    {
        return System::Convert::ToString(((int32_t)timeSpan.get_TotalHours())) + timeSpan.ToString(u"\\:mm\\:ss\\.fff");
    }
    return timeSpan.ToString(u"mm\\:ss\\.fff");
}

System::String Dialog::Deaths(int32_t deaths)
{
    if (deaths > 999999)
    {
        return System::Convert::ToString(((float)deaths / 1000000.f), u"0.00") + u"m";
    }
    if (deaths > 9999)
    {
        return System::Convert::ToString(((float)deaths / 1000.f), u"0.0") + u"k";
    }
    return System::Convert::ToString(deaths);
}

void Dialog::CheckCharacters()
{
    for (System::String str : System::IO::Directory::GetFiles(System::IO::Path::Combine(Engine::get_ContentDirectory(), u"Dialog"), u"*.txt", System::IO::SearchOption::AllDirectories))
    {
        System::SharedPtr<System::Collections::Generic::HashSet<int32_t>> hashSet = System::MakeObject<System::Collections::Generic::HashSet<int32_t>>();
        
        {
            auto text_enumerator = (System::IO::File::ReadLines(str, System::Text::Encoding::get_UTF8()))->GetEnumerator();
            while (text_enumerator->MoveNext())
            {
                auto&& text = text_enumerator->get_Current();
                
                for (int32_t j = 0; j < text.get_Length(); j++)
                {
                    if (!hashSet->Contains((int32_t)text[j]))
                    {
                        hashSet->TryAdd((int32_t)text[j]);
                    }
                }
            }
        }
        System::SharedPtr<System::Collections::Generic::List<int32_t>> list = System::MakeObject<System::Collections::Generic::List<int32_t>>();
        
        {
            auto item_enumerator = (hashSet)->GetEnumerator();
            while (item_enumerator->MoveNext())
            {
                auto&& item = item_enumerator->get_Current();
                
                list->Add(item);
            }
        }
        list->Sort();
        System::SharedPtr<System::Text::StringBuilder> stringBuilder = System::MakeObject<System::Text::StringBuilder>();
        stringBuilder->Append(u"chars=");
        int32_t num = 0;
        System::Console::WriteLine(System::String(u"Characters of : ") + str);
        for (int32_t k = 0; k < list->get_Count(); k++)
        {
            bool flag = false;
            int32_t num2 = k + 1;
            while (num2 < list->get_Count() && list->idx_get(num2) == list->idx_get(num2 - 1) + 1)
            {
                flag = true;
                num2++;
            }
            if (flag)
            {
                stringBuilder->Append(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(list->idx_get(k)), System::ExplicitCast<System::Object>(u"-"), System::ExplicitCast<System::Object>(list->idx_get(num2 - 1)), System::ExplicitCast<System::Object>(u",")})));
            }
            else
            {
                stringBuilder->Append(System::Convert::ToString(list->idx_get(k)) + u",");
            }
            k = num2 - 1;
            num++;
            if (num >= 10)
            {
                num = 0;
                stringBuilder->Remove(stringBuilder->get_Length() - 1, 1);
                System::Console::WriteLine(stringBuilder->ToString());
                stringBuilder->Clear();
                stringBuilder->Append(u"chars=");
            }
        }
        stringBuilder->Remove(stringBuilder->get_Length() - 1, 1);
        System::Console::WriteLine(stringBuilder->ToString());
        System::Console::WriteLine();
    }
    
}

bool Dialog::CheckLanguageFontCharacters(System::String a)
{
    System::SharedPtr<Celeste::Language> language = Dialog::Languages->idx_get(a);
    bool result = true;
    System::SharedPtr<System::Collections::Generic::HashSet<int32_t>> hashSet = System::MakeObject<System::Collections::Generic::HashSet<int32_t>>();
    
    {
        auto keyValuePair_enumerator = (language->Dialog)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            for (int32_t i = 0; i < keyValuePair.get_Value().get_Length(); i++)
            {
                int32_t num = (int32_t)keyValuePair.get_Value()[i];
                if (!hashSet->Contains(num) && !language->get_FontSize()->Characters->ContainsKey(num))
                {
                    hashSet->TryAdd(num);
                    result = false;
                }
            }
        }
    }
    System::Console::WriteLine(System::String(u"FONT: ") + a);
    if (hashSet->get_Count() > 0)
    {
        System::Console::WriteLine(System::String(u" - Missing Characters: ") + System::String::Join<int32_t>(u",", hashSet));
    }
    System::Console::WriteLine(System::String(u" - OK: ") + System::Convert::ToString(result));
    System::Console::WriteLine();
    if (hashSet->get_Count() > 0)
    {
        System::String text = u"";
        
        {
            auto num2_enumerator = (hashSet)->GetEnumerator();
            while (num2_enumerator->MoveNext())
            {
                auto&& num2 = num2_enumerator->get_Current();
                
                text += System::Convert::ToString(((char16_t)num2));
            }
        }
        System::IO::File::WriteAllText(a + u"-missing-debug.txt", text);
    }
    return result;
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::String>>>> Dialog::_anonymous_method_1(System::String text)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::String>>>> list6 = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::String>>>>();
    
    {
        auto obj_enumerator = (System::Text::RegularExpressions::Regex::Matches(text, u"\\{([^}]*)\\}"))->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            System::ArrayPtr<System::String> array = System::Text::RegularExpressions::Regex::Split((System::ExplicitCast<System::Text::RegularExpressions::Match>(obj))->get_Value(), u"(\\{|\\}|\\s)");
            System::SharedPtr<System::Collections::Generic::List<System::String>> list7 = System::MakeObject<System::Collections::Generic::List<System::String>>();
            
            {
                for (System::String text3 : array)
                {
                    if (!System::String::IsNullOrWhiteSpace(text3) && text3.get_Length() > 0 && text3 != u"{" && text3 != u"}")
                    {
                        list7->Add(text3);
                    }
                }
                
            }
            list6->Add(list7);
        }
    }
    return list6;
}

bool Dialog::CompareLanguages(System::String a, System::String b, bool compareContent)
{
    System::Console::WriteLine(System::String(u"COMPARE: ") + a + u" -> " + b);
    System::SharedPtr<Celeste::Language> language = Dialog::Languages->idx_get(a);
    System::SharedPtr<Celeste::Language> language2 = Dialog::Languages->idx_get(b);
    bool result = true;
    System::SharedPtr<System::Collections::Generic::List<System::String>> list = System::MakeObject<System::Collections::Generic::List<System::String>>();
    System::SharedPtr<System::Collections::Generic::List<System::String>> list2 = System::MakeObject<System::Collections::Generic::List<System::String>>();
    System::SharedPtr<System::Collections::Generic::List<System::String>> list3 = System::MakeObject<System::Collections::Generic::List<System::String>>();
    
    {
        auto keyValuePair_enumerator = (language->Dialog)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            if (!language2->Dialog->ContainsKey(keyValuePair.get_Key()))
            {
                list2->Add(keyValuePair.get_Key());
                result = false;
            }
            else if (compareContent && language2->Dialog->idx_get(keyValuePair.get_Key()) != language->Dialog->idx_get(keyValuePair.get_Key()))
            {
                list3->Add(keyValuePair.get_Key());
                result = false;
            }
        }
    }
    
    {
        auto keyValuePair2_enumerator = (language2->Dialog)->GetEnumerator();
        while (keyValuePair2_enumerator->MoveNext())
        {
            auto&& keyValuePair2 = keyValuePair2_enumerator->get_Current();
            
            if (!language->Dialog->ContainsKey(keyValuePair2.get_Key()))
            {
                list->Add(keyValuePair2.get_Key());
                result = false;
            }
        }
    }
    if (list->get_Count() > 0)
    {
        System::Console::WriteLine(System::String(u" - Missing from ") + a + u": " + System::String::Join(u", ", list));
    }
    if (list2->get_Count() > 0)
    {
        System::Console::WriteLine(System::String(u" - Missing from ") + b + u": " + System::String::Join(u", ", list2));
    }
    if (list3->get_Count() > 0)
    {
        System::Console::WriteLine(System::String(u" - Diff. Content: ") + System::String::Join(u", ", list3));
    }
    System::Func<System::String, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::String>>>>> func = static_cast<System::Func<System::String, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::String>>>>>>(&Dialog::_anonymous_method_1);
    
    {
        auto keyValuePair3_enumerator = (language->Dialog)->GetEnumerator();
        while (keyValuePair3_enumerator->MoveNext())
        {
            auto&& keyValuePair3 = keyValuePair3_enumerator->get_Current();
            
            if (language2->Dialog->ContainsKey(keyValuePair3.get_Key()))
            {
                System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::String>>>> list4 = func(keyValuePair3.get_Value());
                System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::String>>>> list5 = func(language2->Dialog->idx_get(keyValuePair3.get_Key()));
                int32_t i = 0;
                int32_t num = 0;
                while (i < list4->get_Count())
                {
                    System::String text2 = list4->idx_get(i)->idx_get(0);
                    if (!(text2 == u"portrait"))
                    {
                        if (!(text2 == u"trigger"))
                        {
                            goto IL_43F;
                        }
                    }
                    while (num < list5->get_Count() && list5->idx_get(num)->idx_get(0) != text2)
                    {
                        num++;
                    }
                    if (num >= list5->get_Count())
                    {
                        System::Console::WriteLine(System::String(u" - Command number mismatch in ") + keyValuePair3.get_Key() + u" in " + b);
                        result = false;
                        i = list4->get_Count();
                    }
                    else
                    {
                        if (text2 == u"portrait")
                        {
                            for (int32_t j = 0; j < list4->idx_get(i)->get_Count(); j++)
                            {
                                if (list4->idx_get(i)->idx_get(j) != list5->idx_get(num)->idx_get(j))
                                {
                                    System::Console::WriteLine(System::StringExtra::Concat(System::MakeArray<System::String>({u" - Portrait in ", keyValuePair3.get_Key(), u" is incorrect in ", b, u" ({", System::String::Join(u" ", list4->idx_get(i)), u"} vs {", System::String::Join(u" ", list5->idx_get(num)), u"})"})));
                                    result = false;
                                }
                            }
                        }
                        else if (text2 == u"trigger" && list4->idx_get(i)->idx_get(1) != list5->idx_get(num)->idx_get(1))
                        {
                            System::Console::WriteLine(System::StringExtra::Concat(System::MakeArray<System::String>({u" - Trigger in ", keyValuePair3.get_Key(), u" is incorrect in ", b, u" (", list4->idx_get(i)->idx_get(1), u" vs ", list5->idx_get(num)->idx_get(1), u")"})));
                            result = false;
                        }
                        num++;
                    }
                    IL_43F:
                    i++;
                }
            }
        }
    }
    System::Console::WriteLine(System::String(u" - OK: ") + System::Convert::ToString(result));
    System::Console::WriteLine();
    return result;
}

Dialog::__StaticConstructor__::__StaticConstructor__()
{
    LanguageDataVariables = System::MakeArray<System::String>({u"language", u"icon", u"order", u"split_regex", u"commas", u"periods", u"font"});
}

} // namespace Celeste
