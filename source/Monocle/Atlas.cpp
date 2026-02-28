#include "Monocle/Atlas.h"

#include <xml/xml_node_list.h>
#include <xml/xml_element.h>
#include <xml/xml_document.h>
#include <system/string_comparer.h>
#include <system/object_ext.h>
#include <system/io/search_option.h>
#include <system/io/path.h>
#include <system/io/file_stream.h>
#include <system/io/file.h>
#include <system/io/directory.h>
#include <system/io/binary_reader.h>
#include <system/exceptions.h>
#include <system/details/dispose_guard.h>
#include <system/convert.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>

#include "Monocle/VirtualTexture.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1283467154u, ::Monocle::Atlas, ThisTypeBaseTypesInfo);

System::SharedPtr<Atlas> Atlas::FromAtlas(System::String path, Atlas::AtlasDataFormat format)
{
    System::SharedPtr<Atlas> atlas = System::MakeObject<Atlas>();
    atlas->Sources = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<VirtualTexture>>>();
    Atlas::ReadAtlasData(atlas, path, format);
    return atlas;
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
void Atlas::ReadAtlasData(System::SharedPtr<Atlas> atlas, System::String path, Atlas::AtlasDataFormat format)
{
    switch (format)
    {
        case Monocle::Atlas::AtlasDataFormat::TexturePacker_Sparrow:
            {
                System::SharedPtr<System::Xml::XmlElement> xmlElement = Calc::LoadContentXML(path)->idx_get(u"TextureAtlas");
                System::String path2 = Calc::Attr(xmlElement, u"imagePath", u"");
                System::SharedPtr<VirtualTexture> virtualTexture = VirtualContent::CreateTexture(System::IO::Path::Combine(System::IO::Path::GetDirectoryName(path), path2));
                System::SharedPtr<MTexture> parent = System::MakeObject<MTexture>(virtualTexture);
                atlas->Sources->Add(virtualTexture);
                {
                    System::SharedPtr<System::Collections::IEnumerator> enumerator = xmlElement->GetElementsByTagName(u"SubTexture")->GetEnumerator();
                    // Clearing resources under 'using' statement
                    System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                    // ------------------------------------------
                    
                    try
                    {
                        while (enumerator->MoveNext())
                        {
                            System::SharedPtr<System::Object> obj = enumerator->get_Current();
                            System::SharedPtr<System::Xml::XmlElement> xml = System::ExplicitCast<System::Xml::XmlElement>(obj);
                            System::String text = Calc::Attr(xml, u"name");
                            Microsoft::Xna::Framework::Rectangle clipRect = Calc::Rect(xml);
                            if (Calc::HasAttr(xml, u"frameX"))
                            {
                                atlas->textures->idx_set(text, System::MakeObject<MTexture>(parent, text, clipRect, Microsoft::Xna::Framework::Vector2((float)(-(float)Calc::AttrInt(xml, u"frameX")), (float)(-(float)Calc::AttrInt(xml, u"frameY"))), Calc::AttrInt(xml, u"frameWidth"), Calc::AttrInt(xml, u"frameHeight")));
                            }
                            else
                            {
                                atlas->textures->idx_set(text, System::MakeObject<MTexture>(parent, text, clipRect));
                            }
                        }
                        return;
                    }
                    catch(...)
                    {
                        __dispose_guard_0.SetCurrentException(std::current_exception());
                    }
                }
                break;
            }
        
        case Monocle::Atlas::AtlasDataFormat::CrunchXml:
            break;
        
        case Monocle::Atlas::AtlasDataFormat::CrunchBinary:
            goto IL_2CC;
        
        case Monocle::Atlas::AtlasDataFormat::CrunchXmlOrBinary:
            goto IL_88F;
        
        case Monocle::Atlas::AtlasDataFormat::CrunchBinaryNoAtlas:
            goto IL_3FA;
        
        case Monocle::Atlas::AtlasDataFormat::Packer:
            goto IL_521;
        
        case Monocle::Atlas::AtlasDataFormat::PackerNoAtlas:
            goto IL_6D8;
        
        default: 
            throw System::NotImplementedException();
        
    }
    {
        System::SharedPtr<System::Collections::IEnumerator> enumerator = Calc::LoadContentXML(path)->idx_get(u"atlas")->GetEnumerator();
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_1({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                System::SharedPtr<System::Object> obj2 = enumerator->get_Current();
                System::SharedPtr<System::Xml::XmlElement> xmlElement2 = System::ExplicitCast<System::Xml::XmlElement>(obj2);
                System::String str = Calc::Attr(xmlElement2, u"n", u"");
                System::SharedPtr<VirtualTexture> virtualTexture2 = VirtualContent::CreateTexture(System::IO::Path::Combine(System::IO::Path::GetDirectoryName(path), str + u".png"));
                System::SharedPtr<MTexture> parent2 = System::MakeObject<MTexture>(virtualTexture2);
                atlas->Sources->Add(virtualTexture2);
                
                {
                    auto obj3_enumerator = (xmlElement2)->GetEnumerator();
                    while (obj3_enumerator->MoveNext())
                    {
                        auto&& obj3 = obj3_enumerator->get_Current();
                        
                        System::SharedPtr<System::Xml::XmlElement> xml2 = System::ExplicitCast<System::Xml::XmlElement>(obj3);
                        System::String text2 = Calc::Attr(xml2, u"n");
                        Microsoft::Xna::Framework::Rectangle clipRect2(Calc::AttrInt(xml2, u"x"), Calc::AttrInt(xml2, u"y"), Calc::AttrInt(xml2, u"w"), Calc::AttrInt(xml2, u"h"));
                        if (Calc::HasAttr(xml2, u"fx"))
                        {
                            atlas->textures->idx_set(text2, System::MakeObject<MTexture>(parent2, text2, clipRect2, Microsoft::Xna::Framework::Vector2((float)(-(float)Calc::AttrInt(xml2, u"fx")), (float)(-(float)Calc::AttrInt(xml2, u"fy"))), Calc::AttrInt(xml2, u"fw"), Calc::AttrInt(xml2, u"fh")));
                        }
                        else
                        {
                            atlas->textures->idx_set(text2, System::MakeObject<MTexture>(parent2, text2, clipRect2));
                        }
                    }
                }
            }
            return;
        }
        catch(...)
        {
            __dispose_guard_1.SetCurrentException(std::current_exception());
        }
    }
    IL_2CC:
    {
        System::SharedPtr<System::IO::FileStream> fileStream = System::IO::File::OpenRead(System::IO::Path::Combine(Engine::get_ContentDirectory(), path));
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_2({ fileStream});
        // ------------------------------------------
        
        try
        {
            System::SharedPtr<System::IO::BinaryReader> binaryReader = System::MakeObject<System::IO::BinaryReader>(fileStream);
            int16_t num = binaryReader->ReadInt16();
            for (int32_t i = 0; i < (int32_t)num; i++)
            {
                System::String str2 = Calc::ReadNullTerminatedString(binaryReader);
                System::SharedPtr<VirtualTexture> virtualTexture3 = VirtualContent::CreateTexture(System::IO::Path::Combine(System::IO::Path::GetDirectoryName(path), str2 + u".png"));
                atlas->Sources->Add(virtualTexture3);
                System::SharedPtr<MTexture> parent3 = System::MakeObject<MTexture>(virtualTexture3);
                int16_t num2 = binaryReader->ReadInt16();
                for (int32_t j = 0; j < (int32_t)num2; j++)
                {
                    System::String text3 = Calc::ReadNullTerminatedString(binaryReader);
                    int16_t x = binaryReader->ReadInt16();
                    int16_t y = binaryReader->ReadInt16();
                    int16_t width = binaryReader->ReadInt16();
                    int16_t height = binaryReader->ReadInt16();
                    int16_t num3 = binaryReader->ReadInt16();
                    int16_t num4 = binaryReader->ReadInt16();
                    int16_t width2 = binaryReader->ReadInt16();
                    int16_t height2 = binaryReader->ReadInt16();
                    atlas->textures->idx_set(text3, System::MakeObject<MTexture>(parent3, text3, Microsoft::Xna::Framework::Rectangle((int32_t)x, (int32_t)y, (int32_t)width, (int32_t)height), Microsoft::Xna::Framework::Vector2((float)(-(float)num3), (float)(-(float)num4)), (int32_t)width2, (int32_t)height2));
                }
            }
            return;
        }
        catch(...)
        {
            __dispose_guard_2.SetCurrentException(std::current_exception());
        }
    }
    IL_3FA:
    {
        System::SharedPtr<System::IO::FileStream> fileStream2 = System::IO::File::OpenRead(System::IO::Path::Combine(Engine::get_ContentDirectory(), path + u".bin"));
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_3({ fileStream2});
        // ------------------------------------------
        
        try
        {
            System::SharedPtr<System::IO::BinaryReader> binaryReader2 = System::MakeObject<System::IO::BinaryReader>(fileStream2);
            int16_t num5 = binaryReader2->ReadInt16();
            for (int32_t k = 0; k < (int32_t)num5; k++)
            {
                System::String path3 = Calc::ReadNullTerminatedString(binaryReader2);
                System::String path4 = System::IO::Path::Combine(System::IO::Path::GetDirectoryName(path), path3);
                int16_t num6 = binaryReader2->ReadInt16();
                for (int32_t l = 0; l < (int32_t)num6; l++)
                {
                    System::String text4 = Calc::ReadNullTerminatedString(binaryReader2);
                    binaryReader2->ReadInt16();
                    binaryReader2->ReadInt16();
                    binaryReader2->ReadInt16();
                    binaryReader2->ReadInt16();
                    int16_t num7 = binaryReader2->ReadInt16();
                    int16_t num8 = binaryReader2->ReadInt16();
                    int16_t frameWidth = binaryReader2->ReadInt16();
                    int16_t frameHeight = binaryReader2->ReadInt16();
                    System::SharedPtr<VirtualTexture> virtualTexture4 = VirtualContent::CreateTexture(System::IO::Path::Combine(path4, text4 + u".png"));
                    atlas->Sources->Add(virtualTexture4);
                    atlas->textures->idx_set(text4, System::MakeObject<MTexture>(virtualTexture4, Microsoft::Xna::Framework::Vector2((float)(-(float)num7), (float)(-(float)num8)), (int32_t)frameWidth, (int32_t)frameHeight));
                }
            }
            return;
        }
        catch(...)
        {
            __dispose_guard_3.SetCurrentException(std::current_exception());
        }
    }
    IL_521:
    {
        System::SharedPtr<System::IO::FileStream> fileStream3 = System::IO::File::OpenRead(System::IO::Path::Combine(Engine::get_ContentDirectory(), path + u".meta"));
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_4({ fileStream3});
        // ------------------------------------------
        
        try
        {
            System::SharedPtr<System::IO::BinaryReader> binaryReader3 = System::MakeObject<System::IO::BinaryReader>(fileStream3);
            binaryReader3->ReadInt32();
            binaryReader3->ReadString();
            binaryReader3->ReadInt32();
            int16_t num9 = binaryReader3->ReadInt16();
            for (int32_t m = 0; m < (int32_t)num9; m++)
            {
                System::String str3 = binaryReader3->ReadString();
                System::SharedPtr<VirtualTexture> virtualTexture5 = VirtualContent::CreateTexture(System::IO::Path::Combine(System::IO::Path::GetDirectoryName(path), str3 + u".data"));
                atlas->Sources->Add(virtualTexture5);
                System::SharedPtr<MTexture> parent4 = System::MakeObject<MTexture>(virtualTexture5);
                int16_t num10 = binaryReader3->ReadInt16();
                for (int32_t n = 0; n < (int32_t)num10; n++)
                {
                    System::String text5 = binaryReader3->ReadString().Replace(u'\\', u'/');
                    int16_t x2 = binaryReader3->ReadInt16();
                    int16_t y2 = binaryReader3->ReadInt16();
                    int16_t width3 = binaryReader3->ReadInt16();
                    int16_t height3 = binaryReader3->ReadInt16();
                    int16_t num11 = binaryReader3->ReadInt16();
                    int16_t num12 = binaryReader3->ReadInt16();
                    int16_t width4 = binaryReader3->ReadInt16();
                    int16_t height4 = binaryReader3->ReadInt16();
                    atlas->textures->idx_set(text5, System::MakeObject<MTexture>(parent4, text5, Microsoft::Xna::Framework::Rectangle((int32_t)x2, (int32_t)y2, (int32_t)width3, (int32_t)height3), Microsoft::Xna::Framework::Vector2((float)(-(float)num11), (float)(-(float)num12)), (int32_t)width4, (int32_t)height4));
                }
            }
            if (fileStream3->get_Position() < fileStream3->get_Length() && binaryReader3->ReadString() == u"LINKS")
            {
                int16_t num13 = binaryReader3->ReadInt16();
                for (int32_t num14 = 0; num14 < (int32_t)num13; num14++)
                {
                    System::String key = binaryReader3->ReadString();
                    System::String value = binaryReader3->ReadString();
                    atlas->links->Add(key, value);
                }
            }
            return;
        }
        catch(...)
        {
            __dispose_guard_4.SetCurrentException(std::current_exception());
        }
    }
    IL_6D8:
    {
        System::SharedPtr<System::IO::FileStream> fileStream4 = System::IO::File::OpenRead(System::IO::Path::Combine(Engine::get_ContentDirectory(), path + u".meta"));
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_5({ fileStream4});
        // ------------------------------------------
        
        try
        {
            System::SharedPtr<System::IO::BinaryReader> binaryReader4 = System::MakeObject<System::IO::BinaryReader>(fileStream4);
            binaryReader4->ReadInt32();
            binaryReader4->ReadString();
            binaryReader4->ReadInt32();
            int16_t num15 = binaryReader4->ReadInt16();
            for (int32_t num16 = 0; num16 < (int32_t)num15; num16++)
            {
                System::String path5 = binaryReader4->ReadString();
                System::String path6 = System::IO::Path::Combine(System::IO::Path::GetDirectoryName(path), path5);
                int16_t num17 = binaryReader4->ReadInt16();
                for (int32_t num18 = 0; num18 < (int32_t)num17; num18++)
                {
                    System::String text6 = binaryReader4->ReadString().Replace(u'\\', u'/');
                    binaryReader4->ReadInt16();
                    binaryReader4->ReadInt16();
                    binaryReader4->ReadInt16();
                    binaryReader4->ReadInt16();
                    int16_t num19 = binaryReader4->ReadInt16();
                    int16_t num20 = binaryReader4->ReadInt16();
                    int16_t frameWidth2 = binaryReader4->ReadInt16();
                    int16_t frameHeight2 = binaryReader4->ReadInt16();
                    System::SharedPtr<VirtualTexture> virtualTexture6 = VirtualContent::CreateTexture(System::IO::Path::Combine(path6, text6 + u".data"));
                    atlas->Sources->Add(virtualTexture6);
                    atlas->textures->idx_set(text6, System::MakeObject<MTexture>(virtualTexture6, Microsoft::Xna::Framework::Vector2((float)(-(float)num19), (float)(-(float)num20)), (int32_t)frameWidth2, (int32_t)frameHeight2));
                    atlas->textures->idx_get(text6)->AtlasPath = text6;
                }
            }
            if (fileStream4->get_Position() < fileStream4->get_Length() && binaryReader4->ReadString() == u"LINKS")
            {
                int16_t num21 = binaryReader4->ReadInt16();
                for (int32_t num22 = 0; num22 < (int32_t)num21; num22++)
                {
                    System::String key2 = binaryReader4->ReadString();
                    System::String value2 = binaryReader4->ReadString();
                    atlas->links->Add(key2, value2);
                }
            }
            return;
        }
        catch(...)
        {
            __dispose_guard_5.SetCurrentException(std::current_exception());
        }
    }
    IL_88F:
    if (System::IO::File::Exists(System::IO::Path::Combine(Engine::get_ContentDirectory(), path + u".bin")))
    {
        Atlas::ReadAtlasData(atlas, path + u".bin", Monocle::Atlas::AtlasDataFormat::CrunchBinary);
        return;
    }
    Atlas::ReadAtlasData(atlas, path + u".xml", Monocle::Atlas::AtlasDataFormat::CrunchXml);
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::SharedPtr<Atlas> Atlas::FromMultiAtlas(System::String rootPath, System::ArrayPtr<System::String> dataPath, Atlas::AtlasDataFormat format)
{
    System::SharedPtr<Atlas> atlas = System::MakeObject<Atlas>();
    atlas->Sources = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<VirtualTexture>>>();
    for (int32_t i = 0; i < dataPath->get_Length(); i++)
    {
        Atlas::ReadAtlasData(atlas, System::IO::Path::Combine(rootPath, dataPath[i]), format);
    }
    return atlas;
}

System::SharedPtr<Atlas> Atlas::FromMultiAtlas(System::String rootPath, System::String filename, Atlas::AtlasDataFormat format)
{
    System::SharedPtr<Atlas> atlas = System::MakeObject<Atlas>();
    atlas->Sources = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<VirtualTexture>>>();
    int32_t num = 0;
    for (; ; )
    {
        System::String text = System::IO::Path::Combine(rootPath, filename + System::Convert::ToString(num) + u".xml");
        if (!System::IO::File::Exists(System::IO::Path::Combine(Engine::get_ContentDirectory(), text)))
        {
            break;
        }
        Atlas::ReadAtlasData(atlas, text, format);
        num++;
    }
    return atlas;
}

System::SharedPtr<Atlas> Atlas::FromDirectory(System::String path)
{
    System::SharedPtr<Atlas> atlas = System::MakeObject<Atlas>();
    atlas->Sources = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<VirtualTexture>>>();
    System::String contentDirectory = Engine::get_ContentDirectory();
    int32_t length = contentDirectory.get_Length();
    System::String text = System::IO::Path::Combine(contentDirectory, path);
    int32_t length2 = text.get_Length();
    
    {
        for (System::String text2 : System::IO::Directory::GetFiles(text, u"*", System::IO::SearchOption::AllDirectories))
        {
            System::String extension = System::IO::Path::GetExtension(text2);
            if (!(extension != u".png") || !(extension != u".xnb"))
            {
                System::SharedPtr<VirtualTexture> virtualTexture = VirtualContent::CreateTexture(text2.Substring(length + 1));
                atlas->Sources->Add(virtualTexture);
                System::String text3 = text2.Substring(length2 + 1);
                text3 = text3.Substring(0, text3.get_Length() - 4);
                text3 = text3.Replace(u'\\', u'/');
                atlas->textures->Add(text3, System::MakeObject<MTexture>(virtualTexture));
            }
        }
        
    }
    return atlas;
}

System::SharedPtr<MTexture> Atlas::idx_get(System::String id)
{
    return this->textures->idx_get(id);
}

void Atlas::idx_set(System::String id, System::SharedPtr<MTexture> value)
{
    this->textures->idx_set(id, value);
}

bool Atlas::Has(System::String id)
{
    return this->textures->ContainsKey(id);
}

System::SharedPtr<MTexture> Atlas::GetOrDefault(System::String id, System::SharedPtr<MTexture> defaultTexture)
{
    if (System::String::IsNullOrEmpty(id) || !this->Has(id))
    {
        return defaultTexture;
    }
    return this->textures->idx_get(id);
}

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> Atlas::GetAtlasSubtextures(System::String key)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> list;
    if (!this->orderedTexturesCache->TryGetValue(key, list))
    {
        list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MTexture>>>();
        int32_t num = 0;
        for (; ; )
        {
            System::SharedPtr<MTexture> atlasSubtextureFromAtlasAt = this->GetAtlasSubtextureFromAtlasAt(key, num);
            if (atlasSubtextureFromAtlasAt == nullptr)
            {
                break;
            }
            list->Add(atlasSubtextureFromAtlasAt);
            num++;
        }
        this->orderedTexturesCache->Add(key, list);
    }
    return list;
}

System::SharedPtr<MTexture> Atlas::GetAtlasSubtextureFromCacheAt(System::String key, int32_t index)
{
    return this->orderedTexturesCache->idx_get(key)->idx_get(index);
}

System::SharedPtr<MTexture> Atlas::GetAtlasSubtextureFromAtlasAt(System::String key, int32_t index)
{
    if (index == 0 && this->textures->ContainsKey(key))
    {
        return this->textures->idx_get(key);
    }
    System::String text = System::Convert::ToString(index);
    int32_t length = text.get_Length();
    while (text.get_Length() < length + 6)
    {
        System::SharedPtr<MTexture> result;
        if (this->textures->TryGetValue(key + text, result))
        {
            return result;
        }
        text = System::String(u"0") + text;
    }
    return nullptr;
}

System::SharedPtr<MTexture> Atlas::GetAtlasSubtexturesAt(System::String key, int32_t index)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> list;
    if (this->orderedTexturesCache->TryGetValue(key, list))
    {
        return list->idx_get(index);
    }
    return this->GetAtlasSubtextureFromAtlasAt(key, index);
}

System::SharedPtr<MTexture> Atlas::GetLinkedTexture(System::String key)
{
    System::String key2;
    System::SharedPtr<MTexture> result;
    if (key != nullptr && this->links->TryGetValue(key, key2) && this->textures->TryGetValue(key2, result))
    {
        return result;
    }
    return nullptr;
}

void Atlas::Dispose()
{
    
    {
        auto virtualTexture_enumerator = (this->Sources)->GetEnumerator();
        while (virtualTexture_enumerator->MoveNext())
        {
            auto&& virtualTexture = virtualTexture_enumerator->get_Current();
            
            virtualTexture->Dispose();
        }
    }
    this->Sources->Clear();
    this->textures->Clear();
}

Atlas::Atlas()
    : textures(System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<MTexture>>>(System::StringComparer::get_OrdinalIgnoreCase()))
    , orderedTexturesCache(System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>>>>())
    , links(System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::String>>())
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Atlas::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Atlas::Sources", this->Sources);
    result.Add("Monocle::Atlas::textures", this->textures);
    result.Add("Monocle::Atlas::orderedTexturesCache", this->orderedTexturesCache);
    result.Add("Monocle::Atlas::links", this->links);
}
#endif

} // namespace Monocle
