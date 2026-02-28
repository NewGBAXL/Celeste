#include "Monocle/PixelFont.h"

#include <xml/xml_element.h>
#include <xml/xml_document.h>
#include <system/io/path.h>
#include <system/comparison.h>
#include <system/collections/list.h>
#include <system/collections/dictionary.h>
#include <functional>

#include "Monocle/VirtualTexture.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/PixelFontSize.h"
#include "Monocle/PixelFontCharacter.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1605949212u, ::Monocle::PixelFont, ThisTypeBaseTypesInfo);

PixelFont::PixelFont(System::String face)
    : Sizes(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<PixelFontSize>>>())
    , managedTextures(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<VirtualTexture>>>())
{
    this->Face = face;
}

System::SharedPtr<PixelFontSize> PixelFont::AddFontSize(System::String path, System::SharedPtr<Atlas> atlas /* = nullptr*/, bool outline /* = false*/)
{
    System::SharedPtr<System::Xml::XmlElement> data = Calc::LoadXML(path)->idx_get(u"font");
    return this->AddFontSize(path, data, atlas, outline);
}

System::SharedPtr<PixelFontSize> PixelFont::AddFontSize(System::String path, System::SharedPtr<System::Xml::XmlElement> data, System::SharedPtr<Atlas> atlas /* = nullptr*/, bool outline /* = false*/)
{
    float num = Calc::AttrFloat(data->idx_get(u"info"), u"size");
    
    {
        auto pixelFontSize_enumerator = (this->Sizes)->GetEnumerator();
        while (pixelFontSize_enumerator->MoveNext())
        {
            auto&& pixelFontSize = pixelFontSize_enumerator->get_Current();
            
            if (pixelFontSize->Size == num)
            {
                return pixelFontSize;
            }
        }
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MTexture>>>();
    
    {
        auto obj_enumerator = (data->idx_get(u"pages"))->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            System::String text = Calc::Attr((System::ExplicitCast<System::Xml::XmlElement>(obj)), u"file");
            System::String fileNameWithoutExtension = System::IO::Path::GetFileNameWithoutExtension(text);
            if (atlas != nullptr && atlas->Has(fileNameWithoutExtension))
            {
                list->Add(atlas->idx_get(fileNameWithoutExtension));
            }
            else
            {
                System::SharedPtr<VirtualTexture> virtualTexture = VirtualContent::CreateTexture(System::IO::Path::Combine(System::IO::Path::GetDirectoryName(path).Substring(Engine::get_ContentDirectory().get_Length() + 1), text));
                list->Add(System::MakeObject<MTexture>(virtualTexture));
                this->managedTextures->Add(virtualTexture);
            }
        }
    }
    System::SharedPtr<PixelFontSize> pixelFontSize2 = System::MakeObject<PixelFontSize>();
    pixelFontSize2->Textures = list;
    pixelFontSize2->Characters = System::MakeObject<System::Collections::Generic::Dictionary<int32_t, System::SharedPtr<PixelFontCharacter>>>();
    pixelFontSize2->LineHeight = Calc::AttrInt(data->idx_get(u"common"), u"lineHeight");
    pixelFontSize2->Size = num;
    pixelFontSize2->Outline = outline;
    
    {
        auto obj2_enumerator = (data->idx_get(u"chars"))->GetEnumerator();
        while (obj2_enumerator->MoveNext())
        {
            auto&& obj2 = obj2_enumerator->get_Current();
            
            System::SharedPtr<System::Xml::XmlElement> xml = System::ExplicitCast<System::Xml::XmlElement>(obj2);
            int32_t num2 = Calc::AttrInt(xml, u"id");
            int32_t index = Calc::AttrInt(xml, u"page", 0);
            pixelFontSize2->Characters->Add(num2, System::MakeObject<PixelFontCharacter>(num2, list->idx_get(index), xml));
        }
    }
    if (data->idx_get(u"kernings") != nullptr)
    {
        auto obj3_enumerator = (data->idx_get(u"kernings"))->GetEnumerator();
        while (obj3_enumerator->MoveNext())
        {
            auto&& obj3 = obj3_enumerator->get_Current();
            
            System::SharedPtr<System::Xml::XmlElement> xml2 = System::ExplicitCast<System::Xml::XmlElement>(obj3);
            int32_t key = Calc::AttrInt(xml2, u"first");
            int32_t key2 = Calc::AttrInt(xml2, u"second");
            int32_t value = Calc::AttrInt(xml2, u"amount");
            System::SharedPtr<PixelFontCharacter> pixelFontCharacter;
            if (pixelFontSize2->Characters->TryGetValue(key, pixelFontCharacter))
            {
                pixelFontCharacter->Kerning->Add(key2, value);
            }
        }
    }
    this->Sizes->Add(pixelFontSize2);
    this->Sizes->Sort(static_cast<System::Comparison<System::SharedPtr<PixelFontSize>>>(static_cast<std::function<int32_t(System::SharedPtr<PixelFontSize> a, System::SharedPtr<PixelFontSize> b)>>([](System::SharedPtr<PixelFontSize> a, System::SharedPtr<PixelFontSize> b) -> int32_t
    {
        return System::Math::Sign(a->Size - b->Size);
    })), true);
    return pixelFontSize2;
}

System::SharedPtr<PixelFontSize> PixelFont::Get(float size)
{
    int32_t i = 0;
    int32_t num = this->Sizes->get_Count() - 1;
    while (i < num)
    {
        if (this->Sizes->idx_get(i)->Size >= size)
        {
            return this->Sizes->idx_get(i);
        }
        i++;
    }
    return this->Sizes->idx_get(this->Sizes->get_Count() - 1);
}

bool PixelFont::Has(float size)
{
    int32_t i = 0;
    int32_t num = this->Sizes->get_Count() - 1;
    while (i < num)
    {
        if (this->Sizes->idx_get(i)->Size == size)
        {
            return true;
        }
        i++;
    }
    return false;
}

void PixelFont::Draw(float baseSize, char16_t character, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color)
{
    System::SharedPtr<PixelFontSize> pixelFontSize = this->Get(baseSize * System::Math::Max(scale.X, scale.Y));
    scale *= baseSize / pixelFontSize->Size;
    pixelFontSize->Draw(character, position, justify, scale, color);
}

void PixelFont::Draw(float baseSize, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke, Microsoft::Xna::Framework::Color strokeColor)
{
    System::SharedPtr<PixelFontSize> pixelFontSize = this->Get(baseSize * System::Math::Max(scale.X, scale.Y));
    scale *= baseSize / pixelFontSize->Size;
    pixelFontSize->Draw(text, position, justify, scale, color, edgeDepth, edgeColor, stroke, strokeColor);
}

void PixelFont::Draw(float baseSize, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color)
{
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::get_One();
    System::SharedPtr<PixelFontSize> pixelFontSize = this->Get(baseSize * System::Math::Max(vector.X, vector.Y));
    vector *= baseSize / pixelFontSize->Size;
    pixelFontSize->Draw(text, position, Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One(), color, 0.f, Microsoft::Xna::Framework::Color::get_Transparent(), 0.f, Microsoft::Xna::Framework::Color::get_Transparent());
}

void PixelFont::Draw(float baseSize, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color)
{
    System::SharedPtr<PixelFontSize> pixelFontSize = this->Get(baseSize * System::Math::Max(scale.X, scale.Y));
    scale *= baseSize / pixelFontSize->Size;
    pixelFontSize->Draw(text, position, justify, scale, color, 0.f, Microsoft::Xna::Framework::Color::get_Transparent(), 0.f, Microsoft::Xna::Framework::Color::get_Transparent());
}

void PixelFont::DrawOutline(float baseSize, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float stroke, Microsoft::Xna::Framework::Color strokeColor)
{
    System::SharedPtr<PixelFontSize> pixelFontSize = this->Get(baseSize * System::Math::Max(scale.X, scale.Y));
    scale *= baseSize / pixelFontSize->Size;
    pixelFontSize->Draw(text, position, justify, scale, color, 0.f, Microsoft::Xna::Framework::Color::get_Transparent(), stroke, strokeColor);
}

void PixelFont::DrawEdgeOutline(float baseSize, System::String text, Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 justify, Microsoft::Xna::Framework::Vector2 scale, Microsoft::Xna::Framework::Color color, float edgeDepth, Microsoft::Xna::Framework::Color edgeColor, float stroke /* = 0.f*/, Microsoft::Xna::Framework::Color strokeColor /* = System::Default<Microsoft::Xna::Framework::Color>()*/)
{
    System::SharedPtr<PixelFontSize> pixelFontSize = this->Get(baseSize * System::Math::Max(scale.X, scale.Y));
    scale *= baseSize / pixelFontSize->Size;
    pixelFontSize->Draw(text, position, justify, scale, color, edgeDepth, edgeColor, stroke, strokeColor);
}

void PixelFont::Dispose()
{
    
    {
        auto virtualTexture_enumerator = (this->managedTextures)->GetEnumerator();
        while (virtualTexture_enumerator->MoveNext())
        {
            auto&& virtualTexture = virtualTexture_enumerator->get_Current();
            
            virtualTexture->Dispose();
        }
    }
    this->Sizes->Clear();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PixelFont::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::PixelFont::Sizes", this->Sizes);
    result.Add("Monocle::PixelFont::managedTextures", this->managedTextures);
}
#endif

} // namespace Monocle
