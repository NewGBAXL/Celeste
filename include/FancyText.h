#pragma once

#include <system/string.h>
#include <system/nullable.h>
#include <cstdint>

namespace Celeste
{
class Language;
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
class PixelFont;
class PixelFontSize;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000305 RID: 773
class FancyText : public System::Object
{
    typedef FancyText ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Anchors
    {
        Top,
        Middle,
        Bottom
    };
    
    
public:

    class Node : public System::Object
    {
        typedef Node ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    };
    
    class Char : public FancyText::Node
    {
        typedef Char ThisType;
        typedef FancyText::Node BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t Index;
        int32_t Character;
        float Position;
        int32_t Line;
        int32_t Page;
        float Delay;
        float LineWidth;
        Microsoft::Xna::Framework::Color Color;
        float Scale;
        float Rotation;
        float YOffset;
        float Fade;
        bool Shake;
        bool Wave;
        bool Impact;
        bool IsPunctuation;
        
        void Draw(System::SharedPtr<Monocle::PixelFont> font, float baseSize, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 scale, float alpha);
        
        Char();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Portrait : public FancyText::Node
    {
        typedef Portrait ThisType;
        typedef FancyText::Node BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String get_SpriteId();
        System::String get_BeginAnimation();
        System::String get_IdleAnimation();
        System::String get_TalkAnimation();
        
        int32_t Side;
        System::String Sprite;
        System::String Animation;
        bool UpsideDown;
        bool Flipped;
        bool Pop;
        bool Glitchy;
        System::String SfxEvent;
        int32_t SfxExpression;
        
        Portrait();
        
    };
    
    class Wait : public FancyText::Node
    {
        typedef Wait ThisType;
        typedef FancyText::Node BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Duration;
        
        Wait();
        
    };
    
    class Trigger : public FancyText::Node
    {
        typedef Trigger ThisType;
        typedef FancyText::Node BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t Index;
        bool Silent;
        System::String Label;
        
        Trigger();
        
    };
    
    class NewLine : public FancyText::Node
    {
        typedef NewLine ThisType;
        typedef FancyText::Node BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    };
    
    class NewPage : public FancyText::Node
    {
        typedef NewPage ThisType;
        typedef FancyText::Node BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    };
    
    class Anchor : public FancyText::Node
    {
        typedef Anchor ThisType;
        typedef FancyText::Node BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        FancyText::Anchors Position;
        
        Anchor();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Text : public System::Object
    {
        typedef Text ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t get_Count();
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<FancyText::Node>>> Nodes;
        int32_t Lines;
        int32_t Pages;
        System::SharedPtr<Monocle::PixelFont> Font;
        float BaseSize;
        
        System::SharedPtr<FancyText::Node> idx_get(int32_t index);
        
        int32_t GetCharactersOnPage(int32_t start);
        int32_t GetNextPageStart(int32_t start);
        float WidestLine();
        void Draw(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, float alpha, int32_t start = 0, int32_t end = 2147483647);
        void DrawJustifyPerLine(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, float alpha, int32_t start = 0, int32_t end = 2147483647);
        
        Text();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static Microsoft::Xna::Framework::Color DefaultColor;
    static const float CharacterDelay;
    static const float PeriodDelay;
    static const float CommaDelay;
    static const float ShakeDistance;
    
    static System::SharedPtr<FancyText::Text> Parse(System::String text, int32_t maxLineWidth, int32_t linesPerPage, float startFade = 1.f, System::Nullable<Microsoft::Xna::Framework::Color> defaultColor = nullptr, System::SharedPtr<Language> language = nullptr);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Language> language;
    System::String text;
    System::SharedPtr<FancyText::Text> group;
    int32_t maxLineWidth;
    int32_t linesPerPage;
    System::SharedPtr<Monocle::PixelFont> font;
    System::SharedPtr<Monocle::PixelFontSize> size;
    Microsoft::Xna::Framework::Color defaultColor;
    float startFade;
    int32_t currentLine;
    int32_t currentPage;
    float currentPosition;
    Microsoft::Xna::Framework::Color currentColor;
    float currentScale;
    float currentDelay;
    bool currentShake;
    bool currentWave;
    bool currentImpact;
    bool currentMessedUp;
    int32_t currentCharIndex;
    
    FancyText(System::String text, int32_t maxLineWidth, int32_t linesPerPage, float startFade, Microsoft::Xna::Framework::Color defaultColor, System::SharedPtr<Language> language);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(FancyText, CODEPORTING_ARGS(System::String text, int32_t maxLineWidth, int32_t linesPerPage, float startFade, Microsoft::Xna::Framework::Color defaultColor, System::SharedPtr<Language> language));
    System::SharedPtr<FancyText::Text> Parse();
    void CalcLineWidth();
    void AddNewLine();
    void AddWord(System::String word);
    bool Contains(System::String str, char16_t character);
    
};

} // namespace Celeste


