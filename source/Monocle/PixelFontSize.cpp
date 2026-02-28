#include "Monocle/PixelFontSize.h"

#include <system/text/string_builder.h>
#include <system/text/regularexpressions/regex.h>
#include <system/object_ext.h>
#include <system/collections/dictionary.h>
#include <system/char.h>
#include <system/array.h>

#include "Monocle/PixelFontCharacter.h"
#include "Monocle/MTexture.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3812647773u, ::Monocle::PixelFontSize, ThisTypeBaseTypesInfo);

System::String PixelFontSize::AutoNewline(System::String text, int32_t width)
{
    if (System::String::IsNullOrEmpty(text))
    {
        return text;
    }
    this->temp->Clear();
    System::ArrayPtr<System::String> array = System::Text::RegularExpressions::Regex::Split(text, u"(\\s)");
    float num = 0.f;
    System::ArrayPtr<System::String> array2 = array;
    int32_t i = 0;
    while (i < array2->get_Length())
    {
        System::String text2 = array2[i];
        float x = this->Measure(text2).X;
        if (x + num <= (float)width)
        {
            goto IL_6D;
        }
        this->temp->Append(u'\n');
        num = 0.f;
        if (!System::ObjectExt::Equals(text2, u" "))
        {
            goto IL_6D;
        }
        IL_128:
        i++;
        continue;
        IL_6D:
        if (x > (float)width)
        {
            int32_t j = 1;
            int32_t num2 = 0;
            while (j < text2.get_Length())
            {
                if (j - num2 > 1 && this->Measure(text2.Substring(num2, j - num2 - 1)).X > (float)width)
                {
                    this->temp->Append(text2.Substring(num2, j - num2 - 1));
                    this->temp->Append(u'\n');
                    num2 = j - 1;
                }
                j++;
            }
            System::String text3 = text2.Substring(num2, text2.get_Length() - num2);
            this->temp->Append(text3);
            num += this->Measure(text3).X;
            goto IL_128;
        }
        num += x;
        this->temp->Append(text2);
        goto IL_128;
    }
    return this->temp->ToString();
}

System::SharedPtr<PixelFontCharacter> PixelFontSize::Get(int32_t id)
{
    System::SharedPtr<PixelFontCharacter> result;
    if (this->Characters->TryGetValue(id, result))
    {
        return result;
    }
    return nullptr;
}

Microsoft::Xna::Framework::Vector2 PixelFontSize::Measure(char16_t text)
{
    System::SharedPtr<PixelFontCharacter> pixelFontCharacter;
    if (this->Characters->TryGetValue((int32_t)text, pixelFontCharacter))
    {
        return Microsoft::Xna::Framework::Vector2((float)pixelFontCharacter->XAdvance, (float)this->LineHeight);
    }
    return Microsoft::Xna::Framework::Vector2::get_Zero();
}

Microsoft::Xna::Framework::Vector2 PixelFontSize::Measure(System::String text)
{
    if (System::String::IsNullOrEmpty(text))
    {
        return Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    Microsoft::Xna::Framework::Vector2 vector(0.f, (float)this->LineHeight);
    float num = 0.f;
    for (int32_t i = 0; i < text.get_Length(); i++)
    {
        if (text[i] == u'\n')
        {
            vector.Y += (float)this->LineHeight;
            if (num > vector.X)
            {
                vector.X = num;
            }
            num = 0.f;
        }
        else
        {
            System::SharedPtr<PixelFontCharacter> pixelFontCharacter;
            if (this->Characters->TryGetValue((int32_t)text[i], pixelFontCharacter))
            {
                num += (float)pixelFontCharacter->XAdvance;
                int32_t num2;
                if (i < text.get_Length() - 1 && pixelFontCharacter->Kerning->TryGetValue((int32_t)text[i + 1], num2))
                {
                    num += (float)num2;
                }
            }
        }
    }
    if (num > vector.X)
    {
        vector.X = num;
    }
    return vector;
}

float PixelFontSize::WidthToNextLine(System::String text, int32_t start)
{
    if (System::String::IsNullOrEmpty(text))
    {
        return 0.f;
    }
    float num = 0.f;
    int32_t num2 = start;
    int32_t length = text.get_Length();
    while (num2 < length && text[num2] != u'\n')
    {
        System::SharedPtr<PixelFontCharacter> pixelFontCharacter;
        if (this->Characters->TryGetValue((int32_t)text[num2], pixelFontCharacter))
        {
            num += (float)pixelFontCharacter->XAdvance;
            int32_t num3;
            if (num2 < length - 1 && pixelFontCharacter->Kerning->TryGetValue((int32_t)text[num2 + 1], num3))
            {
                num += (float)num3;
            }
        }
        num2++;
    }
    return num;
}

float PixelFontSize::HeightOf(System::String text)
{
    if (System::String::IsNullOrEmpty(text))
    {
        return 0.f;
    }
    int32_t num = 1;
    if (text.IndexOf(u'\n') >= 0)
    {
        for (int32_t i = 0; i < text.get_Length(); i++)
        {
            if (text[i] == u'\n')
            {
                num++;
            }
        }
    }
    return (float)(num * this->LineHeight);
}

void PixelFontSize::Draw(char16_t character, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color)
{
    if (System::Char::IsWhiteSpace(character))
    {
        return;
    }
    System::SharedPtr<PixelFontCharacter> pixelFontCharacter;
    if (this->Characters->TryGetValue((int32_t)character, pixelFontCharacter))
    {
        Microsoft::Xna::Framework::Vector2 vector = this->Measure(character);
        Microsoft::Xna::Framework::Vector2 value(vector.X * justify.X, vector.Y * justify.Y);
        Microsoft::Xna::Framework::Vector2 val = position + (Microsoft::Xna::Framework::Vector2((float)pixelFontCharacter->XOffset, (float)pixelFontCharacter->YOffset) - value) * scale;
        pixelFontCharacter->Texture->Draw(Calc::Floor(val), Microsoft::Xna::Framework::Vector2::get_Zero(), color, scale);
    }
}

void PixelFontSize::Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke, Microsoft::Xna::Framework::Color strokeColor)
{
    if (System::String::IsNullOrEmpty(text))
    {
        return;
    }
    Microsoft::Xna::Framework::Vector2 zero = Microsoft::Xna::Framework::Vector2::get_Zero();
    float num = (justify.X != 0.f) ? this->WidthToNextLine(text, 0) : 0.f;
    Microsoft::Xna::Framework::Vector2 value(num * justify.X, this->HeightOf(text) * justify.Y);
    for (int32_t i = 0; i < text.get_Length(); i++)
    {
        if (text[i] == u'\n')
        {
            zero.X = 0.f;
            zero.Y += (float)this->LineHeight;
            if (justify.X != 0.f)
            {
                value.X = this->WidthToNextLine(text, i + 1) * justify.X;
            }
        }
        else
        {
            System::SharedPtr<PixelFontCharacter> pixelFontCharacter;
            if (this->Characters->TryGetValue((int32_t)text[i], pixelFontCharacter))
            {
                Microsoft::Xna::Framework::Vector2 vector = position + (zero + Microsoft::Xna::Framework::Vector2((float)pixelFontCharacter->XOffset, (float)pixelFontCharacter->YOffset) - value) * scale;
                if (stroke > 0.f && !this->Outline)
                {
                    if (edgeDepth > 0.f)
                    {
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(0.f, -stroke), Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                        for (float num2 = -stroke; num2 < edgeDepth + stroke; num2 += stroke)
                        {
                            pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(-stroke, num2), Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                            pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(stroke, num2), Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                        }
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(-stroke, edgeDepth + stroke), Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(0.f, edgeDepth + stroke), Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(stroke, edgeDepth + stroke), Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                    }
                    else
                    {
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(-1.f, -1.f) * stroke, Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(0.f, -1.f) * stroke, Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(1.f, -1.f) * stroke, Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(-1.f, 0.f) * stroke, Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(1.f, 0.f) * stroke, Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(-1.f, 1.f) * stroke, Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(0.f, 1.f) * stroke, Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                        pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2(1.f, 1.f) * stroke, Microsoft::Xna::Framework::Vector2::get_Zero(), strokeColor, scale);
                    }
                }
                if (edgeDepth > 0.f)
                {
                    pixelFontCharacter->Texture->Draw(vector + Microsoft::Xna::Framework::Vector2::get_UnitY() * edgeDepth, Microsoft::Xna::Framework::Vector2::get_Zero(), edgeColor, scale);
                }
                pixelFontCharacter->Texture->Draw(vector, Microsoft::Xna::Framework::Vector2::get_Zero(), color, scale);
                zero.X += (float)pixelFontCharacter->XAdvance;
                int32_t num3;
                if (i < text.get_Length() - 1 && pixelFontCharacter->Kerning->TryGetValue((int32_t)text[i + 1], num3))
                {
                    zero.X += (float)num3;
                }
            }
        }
    }
}

void PixelFontSize::Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color)
{
    this->Draw(text, position, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One(), color, 0.f, Microsoft::Xna::Framework::Color::get_Transparent(), 0.f, Microsoft::Xna::Framework::Color::get_Transparent());
}

void PixelFontSize::Draw(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color)
{
    this->Draw(text, position, justify, scale, color, 0.f, Microsoft::Xna::Framework::Color::get_Transparent(), 0.f, Microsoft::Xna::Framework::Color::get_Transparent());
}

void PixelFontSize::DrawOutline(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float stroke, Microsoft::Xna::Framework::Color strokeColor)
{
    this->Draw(text, position, justify, scale, color, 0.f, Microsoft::Xna::Framework::Color::get_Transparent(), stroke, strokeColor);
}

void PixelFontSize::DrawEdgeOutline(System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke /* = 0.f*/, Microsoft::Xna::Framework::Color strokeColor /* = System::Default<Microsoft::Xna::Framework::Color>()*/)
{
    this->Draw(text, position, justify, scale, color, edgeDepth, edgeColor, stroke, strokeColor);
}

PixelFontSize::PixelFontSize() : LineHeight(0), Size(0), Outline(false)
    , temp(System::MakeObject<System::Text::StringBuilder>())
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PixelFontSize::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::PixelFontSize::Textures", this->Textures);
    result.Add("Monocle::PixelFontSize::Characters", this->Characters);
    result.Add("Monocle::PixelFontSize::temp", this->temp);
}
#endif

} // namespace Monocle
