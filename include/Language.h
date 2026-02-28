#pragma once

#include <system/string.h>
#include <cstdint>

namespace Monocle
{
class MTexture;
class PixelFont;
class PixelFontSize;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
} // namespace Generic
} // namespace Collections
namespace Text
{
namespace RegularExpressions
{
class Regex;
} // namespace RegularExpressions
} // namespace Text
} // namespace System

namespace Celeste {

// Token: 0x0200013F RID: 319
class Language : public System::Object
{
    typedef Language ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Monocle::PixelFont> get_Font();
    System::SharedPtr<Monocle::PixelFontSize> get_FontSize();
    
    System::String FilePath;
    System::String Id;
    System::String Label;
    System::String IconPath;
    System::SharedPtr<Monocle::MTexture> Icon;
    int32_t Order;
    System::String FontFace;
    float FontFaceSize;
    System::String SplitRegex;
    System::String CommaCharacters;
    System::String PeriodCharacters;
    int32_t Lines;
    int32_t Words;
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::String>> Dialog;
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::String>> Cleaned;
    
    System::String idx_get(System::String name);
    
    bool CanDisplay(System::String text);
    void Export(System::String path);
    static System::SharedPtr<Language> FromExport(System::String path);
    static System::SharedPtr<Language> FromTxt(System::String path);
    void Dispose();
    
    Language();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::SharedPtr<System::Text::RegularExpressions::Regex> command;
    static System::SharedPtr<System::Text::RegularExpressions::Regex> insert;
    static System::SharedPtr<System::Text::RegularExpressions::Regex> variable;
    static System::SharedPtr<System::Text::RegularExpressions::Regex> portrait;
    
};

} // namespace Celeste


