#include "Monocle/SpriteBank.h"

#include <xml/xml_node_list.h>
#include <xml/xml_node.h>
#include <xml/xml_element.h>
#include <xml/xml_document.h>
#include <system/string_comparer.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/exceptions.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>

#include "Monocle/SpriteData.h"
#include "Monocle/Sprite.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2088109850u, ::Monocle::SpriteBank, ThisTypeBaseTypesInfo);

SpriteBank::SpriteBank(System::SharedPtr<Monocle::Atlas> atlas, System::SharedPtr<System::Xml::XmlDocument> xml)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Atlas = atlas;
    this->XML = xml;
    this->SpriteData = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Monocle::SpriteData>>>(System::StringComparer::get_OrdinalIgnoreCase());
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Xml::XmlElement>>> dictionary = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Xml::XmlElement>>>();
    
    {
        auto obj_enumerator = (this->XML->idx_get(u"Sprites")->get_ChildNodes())->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            if (System::ObjectExt::Is<System::Xml::XmlElement>(obj))
            {
                System::SharedPtr<System::Xml::XmlElement> xmlElement = System::AsCast<System::Xml::XmlElement>(obj);
                dictionary->Add(xmlElement->get_Name(), xmlElement);
                if (this->SpriteData->ContainsKey(xmlElement->get_Name()))
                {
                    throw System::Exception(System::String(u"Duplicate sprite name in SpriteData: '") + xmlElement->get_Name() + u"'!");
                }
                System::SharedPtr<Monocle::SpriteData> spriteData = this->SpriteData->idx_set(xmlElement->get_Name(), System::MakeObject<Monocle::SpriteData>(this->Atlas));
                if (Calc::HasAttr(xmlElement, u"copy"))
                {
                    spriteData->Add(dictionary->idx_get(Calc::Attr(xmlElement, u"copy")), Calc::Attr(xmlElement, u"path"));
                }
                spriteData->Add(xmlElement, nullptr);
            }
        }
    }
}

SpriteBank::SpriteBank(System::SharedPtr<Monocle::Atlas> atlas, System::String xmlPath)
    : SpriteBank(atlas, Calc::LoadContentXML(xmlPath))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

bool SpriteBank::Has(System::String id)
{
    return this->SpriteData->ContainsKey(id);
}

System::SharedPtr<Sprite> SpriteBank::Create(System::String id)
{
    if (this->SpriteData->ContainsKey(id))
    {
        return this->SpriteData->idx_get(id)->Create();
    }
    throw System::Exception(System::String(u"Missing animation name in SpriteData: '") + id + u"'!");
}

System::SharedPtr<Sprite> SpriteBank::CreateOn(System::SharedPtr<Sprite> sprite, System::String id)
{
    if (this->SpriteData->ContainsKey(id))
    {
        return this->SpriteData->idx_get(id)->CreateOn(sprite);
    }
    throw System::Exception(System::String(u"Missing animation name in SpriteData: '") + id + u"'!");
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SpriteBank::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::SpriteBank::Atlas", this->Atlas);
    result.Add("Monocle::SpriteBank::XML", this->XML);
    result.Add("Monocle::SpriteBank::SpriteData", this->SpriteData);
}
#endif

} // namespace Monocle
