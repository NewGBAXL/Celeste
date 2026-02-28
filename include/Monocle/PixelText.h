#pragma once

#include <system/string.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class PixelFont;
class PixelFontCharacter;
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

namespace Monocle {

// Token: 0x020000F3 RID: 243
class PixelText : public Component
{
    typedef PixelText ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Char : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Char ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Offset;
        System::SharedPtr<PixelFontCharacter> CharData;
        Microsoft::Xna::Framework::Rectangle Bounds;
        
        Char();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    System::SharedPtr<PixelFont> get_Font();
    void set_Font(System::SharedPtr<PixelFont> value);
    float get_Size();
    void set_Size(float value);
    System::String get_Text();
    void set_Text(System::String value);
    int32_t get_Width();
    int32_t get_Height();
    
    Microsoft::Xna::Framework::Vector2 Position;
    Microsoft::Xna::Framework::Color Color;
    Microsoft::Xna::Framework::Vector2 Scale;
    
    PixelText(System::SharedPtr<PixelFont> font, System::String text, Microsoft::Xna::Framework::Color color);
    
    void Refresh();
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t pr_Width;
    
    void set_Width(int32_t value);
    
    int32_t pr_Height;
    
    void set_Height(int32_t value);
    
    System::SharedPtr<System::Collections::Generic::List<PixelText::Char>> characters;
    System::SharedPtr<PixelFont> font;
    System::SharedPtr<PixelFontSize> size;
    System::String text;
    bool dirty;
    
};

} // namespace Monocle


