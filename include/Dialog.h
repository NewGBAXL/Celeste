#pragma once

#include <system/array.h>
#include <cstdint>

#include "Language.h"

namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200030D RID: 781
class Dialog
{
    typedef Dialog ThisType;
    
public:

    static System::SharedPtr<Celeste::Language> Language;
    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Celeste::Language>>> Languages;
    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Celeste::Language>>> OrderedLanguages;
    
    static int32_t _anonymous_method_0(System::SharedPtr<Celeste::Language> a, System::SharedPtr<Celeste::Language> b);
    static void Load();
    static System::SharedPtr<Celeste::Language> LoadLanguage(System::String filename);
    static void Unload();
    static bool Has(System::String name, System::SharedPtr<Celeste::Language> language = nullptr);
    static System::String Get(System::String name, System::SharedPtr<Celeste::Language> language = nullptr);
    static System::String Clean(System::String name, System::SharedPtr<Celeste::Language> language = nullptr);
    static System::String Time(int64_t ticks);
    static System::String FileTime(int64_t ticks);
    static System::String Deaths(int32_t deaths);
    static void CheckCharacters();
    static bool CheckLanguageFontCharacters(System::String a);
    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::String>>>> _anonymous_method_1(System::String text);
    static bool CompareLanguages(System::String a, System::String b, bool compareContent);
    
private:

    static System::ArrayPtr<System::String> LanguageDataVariables;
    static const System::String path;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
public:
    Dialog() = delete;
};

} // namespace Celeste


