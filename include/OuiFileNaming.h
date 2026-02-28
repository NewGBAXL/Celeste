#pragma once

#include "Oui.h"

namespace Celeste
{
class Oui;
class OuiFileSelectSlot;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002FC RID: 764
class OuiFileNaming : public Oui
{
    typedef OuiFileNaming ThisType;
    typedef Oui BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String get_Name();
    void set_Name(System::String value);
    int32_t get_MaxNameLength();
    bool get_Japanese();
    
    System::String StartingName;
    System::SharedPtr<OuiFileSelectSlot> FileSlot;
    static const int32_t MinNameLength;
    static const int32_t MaxNameLengthNormal;
    static const int32_t MaxNameLengthJP;
    
    OuiFileNaming();
    
    System::SharedPtr<System::Collections::IEnumerator> Enter(System::SharedPtr<Oui> from) override;
    System::SharedPtr<System::Collections::IEnumerator> Leave(System::SharedPtr<Oui> next) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~OuiFileNaming();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 get_boxtopleft();
    
    System::ArrayPtr<System::String> letters;
    int32_t index;
    int32_t line;
    float widestLetter;
    float widestLine;
    int32_t widestLineCount;
    bool selectingOptions;
    int32_t optionsIndex;
    bool hiragana;
    float lineHeight;
    float lineSpacing;
    float boxPadding;
    float optionsScale;
    System::String cancel;
    System::String space;
    System::String backspace;
    System::String accept;
    float cancelWidth;
    float spaceWidth;
    float backspaceWidth;
    float beginWidth;
    float optionsWidth;
    float boxWidth;
    float boxHeight;
    float pressedTimer;
    float timer;
    float ease;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    static System::ArrayPtr<int32_t> dakuten_able;
    static System::ArrayPtr<int32_t> handakuten_able;
    Microsoft::Xna::Framework::Color unselectColor;
    Microsoft::Xna::Framework::Color selectColorA;
    Microsoft::Xna::Framework::Color selectColorB;
    Microsoft::Xna::Framework::Color disableColor;
    
    void ReloadLetters(System::String chars);
    void ResetDefaultName();
    void Space();
    void Backspace();
    void Finish();
    void SwapType();
    void Cancel();
    void DrawOptionText(System::String text, Microsoft::Xna::Framework::Vector2 at, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, bool selected, bool disabled = false);
    Microsoft::Xna::Framework::Color GetTextColor(bool selected);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


