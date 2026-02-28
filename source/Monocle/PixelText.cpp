#include "Monocle/PixelText.h"

#include <system/scope_guard.h>

#include "Monocle/PixelFontSize.h"
#include "Monocle/PixelFontCharacter.h"
#include "Monocle/PixelFont.h"
#include "Monocle/MTexture.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1671571248u, ::Monocle::PixelText::Char, ThisTypeBaseTypesInfo);

PixelText::Char::Char()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PixelText::Char::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::PixelText::Char::Offset", this->Offset);
    result.Add("Monocle::PixelText::Char::CharData", this->CharData);
    result.Add("Monocle::PixelText::Char::Bounds", this->Bounds);
}
#endif


RTTI_INFO_IMPL_HASH(3862276346u, ::Monocle::PixelText, ThisTypeBaseTypesInfo);

System::SharedPtr<PixelFont> PixelText::get_Font()
{
    return this->font;
}

void PixelText::set_Font(System::SharedPtr<PixelFont> value)
{
    if (value != this->font)
    {
        this->dirty = true;
    }
    this->font = value;
}

float PixelText::get_Size()
{
    return this->size->Size;
}

void PixelText::set_Size(float value)
{
    if (value != this->size->Size)
    {
        this->dirty = true;
    }
    this->size = this->font->Get(value);
}

System::String PixelText::get_Text()
{
    return this->text;
}

void PixelText::set_Text(System::String value)
{
    if (value != this->text)
    {
        this->dirty = true;
    }
    this->text = value;
}

int32_t PixelText::get_Width()
{
    return pr_Width;
}

void PixelText::set_Width(int32_t value)
{
    pr_Width = value;
}

int32_t PixelText::get_Height()
{
    return pr_Height;
}

void PixelText::set_Height(int32_t value)
{
    pr_Height = value;
}

PixelText::PixelText(System::SharedPtr<PixelFont> font, System::String text, Microsoft::Xna::Framework::Color color)
    : Component(false, true), pr_Width(0), pr_Height(0), Color(Microsoft::Xna::Framework::Color::get_White())
    , Scale(Microsoft::Xna::Framework::Vector2::get_One())
    , characters(System::MakeObject<System::Collections::Generic::List<PixelText::Char>>()), dirty(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Font(font);
    this->set_Text(text);
    this->Color = color;
    this->set_Text(text);
    this->size = this->get_Font()->Sizes->idx_get(0);
    this->Refresh();
}

void PixelText::Refresh()
{
    this->dirty = false;
    this->characters->Clear();
    int32_t num = 0;
    int32_t num2 = 1;
    Microsoft::Xna::Framework::Vector2 zero = Microsoft::Xna::Framework::Vector2::get_Zero();
    for (int32_t i = 0; i < this->text.get_Length(); i++)
    {
        if (this->text[i] == u'\n')
        {
            zero.X = 0.f;
            zero.Y += (float)this->size->LineHeight;
            num2++;
        }
        System::SharedPtr<PixelFontCharacter> pixelFontCharacter = this->size->Get((int32_t)this->text[i]);
        if (pixelFontCharacter != nullptr)
        {
            this->characters->Add([&]{ auto tmp_0 = PixelText::Char(); tmp_0.Offset = zero + Microsoft::Xna::Framework::Vector2((float)pixelFontCharacter->XOffset, (float)pixelFontCharacter->YOffset); tmp_0.CharData = pixelFontCharacter; tmp_0.Bounds = pixelFontCharacter->Texture->get_ClipRect(); return tmp_0; }());
            if (zero.X > (float)num)
            {
                num = (int32_t)zero.X;
            }
            zero.X += (float)pixelFontCharacter->XAdvance;
        }
    }
    this->set_Width(num);
    this->set_Height(num2 * this->size->LineHeight);
}

void PixelText::Render()
{
    if (this->dirty)
    {
        this->Refresh();
    }
    for (int32_t i = 0; i < this->characters->get_Count(); i++)
    {
        this->characters->idx_get(i).CharData->Texture->Draw(this->Position + this->characters->idx_get(i).Offset, Microsoft::Xna::Framework::Vector2::get_Zero(), this->Color);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PixelText::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Component::GetSharedMembers(result);
    
    result.Add("Monocle::PixelText::Position", this->Position);
    result.Add("Monocle::PixelText::Color", this->Color);
    result.Add("Monocle::PixelText::Scale", this->Scale);
    result.Add("Monocle::PixelText::characters", this->characters);
    result.Add("Monocle::PixelText::font", this->font);
    result.Add("Monocle::PixelText::size", this->size);
}
#endif

} // namespace Monocle
