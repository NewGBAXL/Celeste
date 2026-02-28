#include "Monocle/SpriteData.h"

#include <xml/xml_node_list.h>
#include <xml/xml_node.h>
#include <xml/xml_element.h>
#include <system/collections/list.h>
#include <system/collections/hashset.h>

#include "Monocle/SpriteDataSource.h"
#include "Monocle/Sprite.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Chooser.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3649677832u, ::Monocle::SpriteData, ThisTypeBaseTypesInfo);

SpriteData::SpriteData(System::SharedPtr<Monocle::Atlas> atlas)
    : Sources(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<SpriteDataSource>>>())
{
    this->Sprite = System::MakeObject<Monocle::Sprite>(atlas, u"");
    this->Atlas = atlas;
}

void SpriteData::Add(System::SharedPtr<System::Xml::XmlElement> xml, System::String overridePath /* = nullptr*/)
{
    System::SharedPtr<SpriteDataSource> spriteDataSource = System::MakeObject<SpriteDataSource>();
    spriteDataSource->XML = xml;
    spriteDataSource->Path = Calc::Attr(spriteDataSource->XML, u"path");
    spriteDataSource->OverridePath = overridePath;
    System::String text = System::String(u"Sprite '") + spriteDataSource->XML->get_Name() + u"': ";
    if (!Calc::HasAttr(spriteDataSource->XML, u"path") && System::String::IsNullOrEmpty(overridePath))
    {
        throw System::Exception(text + u"'path' is missing!");
    }
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> hashSet = System::MakeObject<System::Collections::Generic::HashSet<System::String>>();
    
    {
        auto obj_enumerator = (spriteDataSource->XML->GetElementsByTagName(u"Anim"))->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            System::SharedPtr<System::Xml::XmlElement> xml2 = System::ExplicitCast<System::Xml::XmlElement>(obj);
            this->CheckAnimXML(xml2, text, hashSet);
        }
    }
    
    {
        auto obj2_enumerator = (spriteDataSource->XML->GetElementsByTagName(u"Loop"))->GetEnumerator();
        while (obj2_enumerator->MoveNext())
        {
            auto&& obj2 = obj2_enumerator->get_Current();
            
            System::SharedPtr<System::Xml::XmlElement> xml3 = System::ExplicitCast<System::Xml::XmlElement>(obj2);
            this->CheckAnimXML(xml3, text, hashSet);
        }
    }
    if (Calc::HasAttr(spriteDataSource->XML, u"start") && !hashSet->Contains(Calc::Attr(spriteDataSource->XML, u"start")))
    {
        throw System::Exception(text + u"starting animation '" + Calc::Attr(spriteDataSource->XML, u"start") + u"' is missing!");
    }
    if (Calc::HasChild(spriteDataSource->XML, u"Justify") && Calc::HasChild(spriteDataSource->XML, u"Origin"))
    {
        throw System::Exception(text + u"has both Origin and Justify tags!");
    }
    System::String str = Calc::Attr(spriteDataSource->XML, u"path", u"");
    float defaultValue = Calc::AttrFloat(spriteDataSource->XML, u"delay", 0.f);
    
    {
        auto obj3_enumerator = (spriteDataSource->XML->GetElementsByTagName(u"Anim"))->GetEnumerator();
        while (obj3_enumerator->MoveNext())
        {
            auto&& obj3 = obj3_enumerator->get_Current();
            
            System::SharedPtr<System::Xml::XmlElement> xml4 = System::ExplicitCast<System::Xml::XmlElement>(obj3);
            System::SharedPtr<Chooser<System::String>> into;
            if (Calc::HasAttr(xml4, u"goto"))
            {
                into = Chooser<System::String>::FromString<System::String>(Calc::Attr(xml4, u"goto"));
            }
            else
            {
                into.reset();
            }
            System::String id = Calc::Attr(xml4, u"id");
            System::String text2 = Calc::Attr(xml4, u"path", u"");
            System::ArrayPtr<int32_t> frames = Calc::ReadCSVIntWithTricks(Calc::Attr(xml4, u"frames", u""));
            if (!System::String::IsNullOrEmpty(overridePath) && this->HasFrames(this->Atlas, overridePath + text2, frames))
            {
                text2 = overridePath + text2;
            }
            else
            {
                text2 = str + text2;
            }
            this->Sprite->Add(id, text2, Calc::AttrFloat(xml4, u"delay", defaultValue), into, frames);
        }
    }
    
    {
        auto obj4_enumerator = (spriteDataSource->XML->GetElementsByTagName(u"Loop"))->GetEnumerator();
        while (obj4_enumerator->MoveNext())
        {
            auto&& obj4 = obj4_enumerator->get_Current();
            
            System::SharedPtr<System::Xml::XmlElement> xml5 = System::ExplicitCast<System::Xml::XmlElement>(obj4);
            System::String id2 = Calc::Attr(xml5, u"id");
            System::String text3 = Calc::Attr(xml5, u"path", u"");
            System::ArrayPtr<int32_t> frames2 = Calc::ReadCSVIntWithTricks(Calc::Attr(xml5, u"frames", u""));
            if (!System::String::IsNullOrEmpty(overridePath) && this->HasFrames(this->Atlas, overridePath + text3, frames2))
            {
                text3 = overridePath + text3;
            }
            else
            {
                text3 = str + text3;
            }
            this->Sprite->AddLoop(id2, text3, Calc::AttrFloat(xml5, u"delay", defaultValue), frames2);
        }
    }
    if (Calc::HasChild(spriteDataSource->XML, u"Center"))
    {
        this->Sprite->CenterOrigin();
        this->Sprite->Justify = System::Nullable<Microsoft::Xna::Framework::Vector2>(Microsoft::Xna::Framework::Vector2(0.5f, 0.5f));
    }
    else if (Calc::HasChild(spriteDataSource->XML, u"Justify"))
    {
        this->Sprite->JustifyOrigin(Calc::ChildPosition(spriteDataSource->XML, u"Justify"));
        this->Sprite->Justify = System::Nullable<Microsoft::Xna::Framework::Vector2>(Calc::ChildPosition(spriteDataSource->XML, u"Justify"));
    }
    else if (Calc::HasChild(spriteDataSource->XML, u"Origin"))
    {
        this->Sprite->Origin = Calc::ChildPosition(spriteDataSource->XML, u"Origin");
    }
    if (Calc::HasChild(spriteDataSource->XML, u"Position"))
    {
        this->Sprite->Position = Calc::ChildPosition(spriteDataSource->XML, u"Position");
    }
    if (Calc::HasAttr(spriteDataSource->XML, u"start"))
    {
        this->Sprite->Play(Calc::Attr(spriteDataSource->XML, u"start"), false, false);
    }
    this->Sources->Add(spriteDataSource);
}

bool SpriteData::HasFrames(System::SharedPtr<Monocle::Atlas> atlas, System::String path, System::ArrayPtr<int32_t> frames /* = nullptr*/)
{
    if (frames == nullptr || frames->get_Length() == 0)
    {
        return atlas->GetAtlasSubtexturesAt(path, 0) != nullptr;
    }
    for (int32_t i = 0; i < frames->get_Length(); i++)
    {
        if (atlas->GetAtlasSubtexturesAt(path, frames[i]) == nullptr)
        {
            return false;
        }
    }
    return true;
}

void SpriteData::CheckAnimXML(System::SharedPtr<System::Xml::XmlElement> xml, System::String prefix, System::SharedPtr<System::Collections::Generic::HashSet<System::String>> ids)
{
    if (!Calc::HasAttr(xml, u"id"))
    {
        throw System::Exception(prefix + u"'id' is missing on " + xml->get_Name() + u"!");
    }
    if (ids->Contains(Calc::Attr(xml, u"id")))
    {
        throw System::Exception(prefix + u"multiple animations with id '" + Calc::Attr(xml, u"id") + u"'!");
    }
    ids->TryAdd(Calc::Attr(xml, u"id"));
}

System::SharedPtr<Monocle::Sprite> SpriteData::Create()
{
    return this->Sprite->CreateClone();
}

System::SharedPtr<Monocle::Sprite> SpriteData::CreateOn(System::SharedPtr<Monocle::Sprite> sprite)
{
    return this->Sprite->CloneInto(sprite);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SpriteData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::SpriteData::Sources", this->Sources);
    result.Add("Monocle::SpriteData::Sprite", this->Sprite);
    result.Add("Monocle::SpriteData::Atlas", this->Atlas);
}
#endif

} // namespace Monocle
