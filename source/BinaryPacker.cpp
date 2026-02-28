#include "BinaryPacker.h"

#include <xml/xml_node_list.h>
#include <xml/xml_node.h>
#include <xml/xml_element.h>
#include <xml/xml_document.h>
#include <xml/xml_attribute_collection.h>
#include <xml/xml_attribute.h>
#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/io/path.h>
#include <system/io/file_stream.h>
#include <system/io/file_mode.h>
#include <system/io/file.h>
#include <system/io/binary_writer.h>
#include <system/io/binary_reader.h>
#include <system/globalization/number_styles.h>
#include <system/globalization/culture_info.h>
#include <system/enum_helpers.h>
#include <system/details/dispose_guard.h>
#include <system/convert.h>
#include <system/collections/list.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>
#include <system/collections/dictionary.h>

#include "RunLengthEncoding.h"

namespace Celeste {

RTTI_INFO_IMPL_HASH(4024805100u, ::Celeste::BinaryPacker::Element, ThisTypeBaseTypesInfo);

bool BinaryPacker::Element::HasAttr(System::String name)
{
    return this->Attributes != nullptr && this->Attributes->ContainsKey(name);
}

System::String BinaryPacker::Element::Attr(System::String name, System::String defaultValue /* = u""*/)
{
    System::SharedPtr<System::Object> obj;
    if (this->Attributes == nullptr || !this->Attributes->TryGetValue(name, obj))
    {
        obj = System::ExplicitCast<System::Object>(defaultValue);
    }
    return System::ObjectExt::ToString(obj);
}

bool BinaryPacker::Element::AttrBool(System::String name, bool defaultValue /* = false*/)
{
    System::SharedPtr<System::Object> obj;
    if (this->Attributes == nullptr || !this->Attributes->TryGetValue(name, obj))
    {
        obj = System::ExplicitCast<System::Object>(defaultValue);
    }
    if (System::ObjectExt::Is<bool>(obj))
    {
        return System::ExplicitCast<bool>(obj);
    }
    return System::Boolean::Parse(System::ObjectExt::ToString(obj));
}

float BinaryPacker::Element::AttrFloat(System::String name, float defaultValue /* = 0.f*/)
{
    System::SharedPtr<System::Object> obj;
    if (this->Attributes == nullptr || !this->Attributes->TryGetValue(name, obj))
    {
        obj = System::ExplicitCast<System::Object>(defaultValue);
    }
    if (System::ObjectExt::Is<float>(obj))
    {
        return System::ExplicitCast<float>(obj);
    }
    return System::Single::Parse(System::ObjectExt::ToString(obj), System::Globalization::CultureInfo::get_InvariantCulture());
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BinaryPacker::Element::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::BinaryPacker::Element::Attributes", this->Attributes);
    result.Add("Celeste::BinaryPacker::Element::Children", this->Children);
}
#endif


System::SharedPtr<System::Collections::Generic::HashSet<System::String>> BinaryPacker::IgnoreAttributes;
System::String BinaryPacker::InnerTextAttributeName = u"innerText";
System::String BinaryPacker::OutputFileExtension = u".bin";
System::SharedPtr<System::Collections::Generic::Dictionary<System::String, int16_t>> BinaryPacker::stringValue = System::MakeObject<System::Collections::Generic::Dictionary<System::String, int16_t>>();
System::ArrayPtr<System::String> BinaryPacker::stringLookup;
int16_t BinaryPacker::stringCounter = 0;

BinaryPacker::__StaticConstructor__ BinaryPacker::s_constructor__;

void BinaryPacker::ToBinary(System::String filename, System::String outdir /* = nullptr*/)
{
    System::String extension = System::IO::Path::GetExtension(filename);
    if (outdir != nullptr)
    {
        System::IO::Path::Combine(System::MakeArray<System::String>({outdir + System::IO::Path::GetFileName(filename)}));
    }
    filename.Replace(extension, BinaryPacker::OutputFileExtension);
    System::SharedPtr<System::Xml::XmlDocument> xmlDocument = System::MakeObject<System::Xml::XmlDocument>();
    xmlDocument->Load(filename);
    System::SharedPtr<System::Xml::XmlElement> rootElement;
    
    {
        auto obj_enumerator = (xmlDocument->get_ChildNodes())->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            if (System::ObjectExt::Is<System::Xml::XmlElement>(obj))
            {
                rootElement = (System::AsCast<System::Xml::XmlElement>(obj));
                break;
            }
        }
    }
    BinaryPacker::ToBinary(rootElement, outdir);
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
void BinaryPacker::ToBinary(System::SharedPtr<System::Xml::XmlElement> rootElement, System::String outfilename)
{
    BinaryPacker::stringValue->Clear();
    BinaryPacker::stringCounter = 0;
    BinaryPacker::CreateLookupTable(rootElement);
    BinaryPacker::AddLookupValue(BinaryPacker::InnerTextAttributeName);
    {
        System::SharedPtr<System::IO::FileStream> fileStream = System::MakeObject<System::IO::FileStream>(outfilename, System::IO::FileMode::Create);
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ fileStream});
        // ------------------------------------------
        
        try
        {
            System::SharedPtr<System::IO::BinaryWriter> binaryWriter = System::MakeObject<System::IO::BinaryWriter>(fileStream);
            binaryWriter->Write(u"CELESTE MAP");
            binaryWriter->Write(System::IO::Path::GetFileNameWithoutExtension(outfilename));
            binaryWriter->Write((int16_t)BinaryPacker::stringValue->get_Count());
            
            {
                auto keyValuePair_enumerator = (BinaryPacker::stringValue)->GetEnumerator();
                while (keyValuePair_enumerator->MoveNext())
                {
                    auto&& keyValuePair = keyValuePair_enumerator->get_Current();
                    
                    binaryWriter->Write(keyValuePair.get_Key());
                }
            }
            BinaryPacker::WriteElement(binaryWriter, rootElement);
            binaryWriter->Flush();
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void BinaryPacker::CreateLookupTable(System::SharedPtr<System::Xml::XmlElement> element)
{
    BinaryPacker::AddLookupValue(element->get_Name());
    
    {
        auto obj_enumerator = (element->get_Attributes())->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            System::SharedPtr<System::Xml::XmlAttribute> xmlAttribute = System::ExplicitCast<System::Xml::XmlAttribute>(obj);
            if (!BinaryPacker::IgnoreAttributes->Contains(xmlAttribute->get_Name()))
            {
                BinaryPacker::AddLookupValue(xmlAttribute->get_Name());
                uint8_t b;
                System::SharedPtr<System::Object> obj2;
                if (BinaryPacker::ParseValue(xmlAttribute->get_Value(), b, obj2) && b == 5)
                {
                    BinaryPacker::AddLookupValue(xmlAttribute->get_Value());
                }
            }
        }
    }
    
    {
        auto obj3_enumerator = (element->get_ChildNodes())->GetEnumerator();
        while (obj3_enumerator->MoveNext())
        {
            auto&& obj3 = obj3_enumerator->get_Current();
            
            if (System::ObjectExt::Is<System::Xml::XmlElement>(obj3))
            {
                BinaryPacker::CreateLookupTable(System::AsCast<System::Xml::XmlElement>(obj3));
            }
        }
    }
}

void BinaryPacker::AddLookupValue(System::String name)
{
    if (!BinaryPacker::stringValue->ContainsKey(name))
    {
        BinaryPacker::stringValue->Add(name, BinaryPacker::stringCounter);
        BinaryPacker::stringCounter += 1;
    }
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
void BinaryPacker::WriteElement(System::SharedPtr<System::IO::BinaryWriter> writer, System::SharedPtr<System::Xml::XmlElement> element)
{
    int32_t num = 0;
    {
        System::SharedPtr<System::Collections::IEnumerator> enumerator = element->get_ChildNodes()->GetEnumerator();
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (System::ObjectExt::Is<System::Xml::XmlElement>(enumerator->get_Current()))
                {
                    num++;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    int32_t num2 = 0;
    
    {
        auto obj_enumerator = (element->get_Attributes())->GetEnumerator();
        while (obj_enumerator->MoveNext())
        {
            auto&& obj = obj_enumerator->get_Current();
            
            System::SharedPtr<System::Xml::XmlAttribute> xmlAttribute = System::ExplicitCast<System::Xml::XmlAttribute>(obj);
            if (!BinaryPacker::IgnoreAttributes->Contains(xmlAttribute->get_Name()))
            {
                num2++;
            }
        }
    }
    if (element->get_InnerText().get_Length() > 0 && num == 0)
    {
        num2++;
    }
    writer->Write(BinaryPacker::stringValue->idx_get(element->get_Name()));
    writer->Write((uint8_t)num2);
    
    {
        auto obj2_enumerator = (element->get_Attributes())->GetEnumerator();
        while (obj2_enumerator->MoveNext())
        {
            auto&& obj2 = obj2_enumerator->get_Current();
            
            System::SharedPtr<System::Xml::XmlAttribute> xmlAttribute2 = System::ExplicitCast<System::Xml::XmlAttribute>(obj2);
            if (!BinaryPacker::IgnoreAttributes->Contains(xmlAttribute2->get_Name()))
            {
                uint8_t value;
                System::SharedPtr<System::Object> obj3;
                BinaryPacker::ParseValue(xmlAttribute2->get_Value(), value, obj3);
                writer->Write(BinaryPacker::stringValue->idx_get(xmlAttribute2->get_Name()));
                writer->Write(value);
                switch (value)
                {
                    case 0:
                        writer->Write(System::ExplicitCast<bool>(obj3));
                        break;
                    
                    case 1:
                        writer->Write(System::ExplicitCast<uint8_t>(obj3));
                        break;
                    
                    case 2:
                        writer->Write(System::ExplicitCast<int16_t>(obj3));
                        break;
                    
                    case 3:
                        writer->Write(System::ExplicitCast<int32_t>(obj3));
                        break;
                    
                    case 4:
                        writer->Write(System::ExplicitCast<float>(obj3));
                        break;
                    
                    case 5:
                        writer->Write(BinaryPacker::stringValue->idx_get(System::ExplicitCast<System::String>(obj3)));
                        break;
                    
                }
            }
        }
    }
    if (element->get_InnerText().get_Length() > 0 && num == 0)
    {
        writer->Write(BinaryPacker::stringValue->idx_get(BinaryPacker::InnerTextAttributeName));
        if (element->get_Name() == u"solids" || element->get_Name() == u"bg")
        {
            System::ArrayPtr<uint8_t> array = RunLengthEncoding::Encode(element->get_InnerText());
            writer->Write(7);
            writer->Write((int16_t)array->get_Length());
            writer->Write(array);
        }
        else
        {
            writer->Write(6);
            writer->Write(element->get_InnerText());
        }
    }
    writer->Write((int16_t)num);
    
    {
        auto obj4_enumerator = (element->get_ChildNodes())->GetEnumerator();
        while (obj4_enumerator->MoveNext())
        {
            auto&& obj4 = obj4_enumerator->get_Current();
            
            if (System::ObjectExt::Is<System::Xml::XmlElement>(obj4))
            {
                BinaryPacker::WriteElement(writer, System::AsCast<System::Xml::XmlElement>(obj4));
            }
        }
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

bool BinaryPacker::ParseValue(System::String value, uint8_t& type, System::SharedPtr<System::Object>& result)
{
    bool flag;
    uint8_t b;
    int16_t num;
    int32_t num2;
    float num3;
    if (System::Boolean::TryParse(value, flag))
    {
        type = 0;
        result = System::ExplicitCast<System::Object>(flag);
    }
    else if (System::Byte::TryParse(value, b))
    {
        type = 1;
        result = System::ExplicitCast<System::Object>(b);
    }
    else if (System::Int16::TryParse(value, num))
    {
        type = 2;
        result = System::ExplicitCast<System::Object>(num);
    }
    else if (System::Int32::TryParse(value, num2))
    {
        type = 3;
        result = System::ExplicitCast<System::Object>(num2);
    }
    else if (System::Single::TryParse(value, System::Globalization::NumberStyles::AllowLeadingWhite | System::Globalization::NumberStyles::AllowTrailingWhite | System::Globalization::NumberStyles::AllowLeadingSign | System::Globalization::NumberStyles::AllowDecimalPoint, System::Globalization::CultureInfo::get_InvariantCulture(), num3))
    {
        type = 4;
        result = System::ExplicitCast<System::Object>(num3);
    }
    else
    {
        type = 5;
        result = System::ExplicitCast<System::Object>(value);
    }
    return true;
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
System::SharedPtr<BinaryPacker::Element> BinaryPacker::FromBinary(System::String filename)
{
    System::SharedPtr<BinaryPacker::Element> element;
    {
        System::SharedPtr<System::IO::FileStream> fileStream = System::IO::File::OpenRead(filename);
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ fileStream});
        // ------------------------------------------
        
        try
        {
            System::SharedPtr<System::IO::BinaryReader> binaryReader = System::MakeObject<System::IO::BinaryReader>(fileStream);
            binaryReader->ReadString();
            System::String package = binaryReader->ReadString();
            int16_t num = binaryReader->ReadInt16();
            BinaryPacker::stringLookup = System::MakeArray<System::String>((int32_t)num);
            for (int32_t i = 0; i < (int32_t)num; i++)
            {
                BinaryPacker::stringLookup[i] = binaryReader->ReadString();
            }
            element = BinaryPacker::ReadElement(binaryReader);
            element->Package = package;
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return element;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::SharedPtr<BinaryPacker::Element> BinaryPacker::ReadElement(System::SharedPtr<System::IO::BinaryReader> reader)
{
    System::SharedPtr<BinaryPacker::Element> element = System::MakeObject<BinaryPacker::Element>();
    element->Name = BinaryPacker::stringLookup[(int32_t)reader->ReadInt16()];
    uint8_t b = reader->ReadByte();
    if (b > 0)
    {
        element->Attributes = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Object>>>();
    }
    for (int32_t i = 0; i < (int32_t)b; i++)
    {
        System::String key = BinaryPacker::stringLookup[(int32_t)reader->ReadInt16()];
        uint8_t b2 = reader->ReadByte();
        System::SharedPtr<System::Object> value;
        if (b2 == 0)
        {
            value = System::ExplicitCast<System::Object>(reader->ReadBoolean());
        }
        else if (b2 == 1)
        {
            value = System::ExplicitCast<System::Object>(System::Convert::ToInt32(reader->ReadByte()));
        }
        else if (b2 == 2)
        {
            value = System::ExplicitCast<System::Object>(System::Convert::ToInt32(reader->ReadInt16()));
        }
        else if (b2 == 3)
        {
            value = System::ExplicitCast<System::Object>(reader->ReadInt32());
        }
        else if (b2 == 4)
        {
            value = System::ExplicitCast<System::Object>(reader->ReadSingle());
        }
        else if (b2 == 5)
        {
            value = System::ExplicitCast<System::Object>(BinaryPacker::stringLookup[(int32_t)reader->ReadInt16()]);
        }
        else if (b2 == 6)
        {
            value = System::ExplicitCast<System::Object>(reader->ReadString());
        }
        else if (b2 == 7)
        {
            int16_t count = reader->ReadInt16();
            value = System::ExplicitCast<System::Object>(RunLengthEncoding::Decode(reader->ReadBytes((int32_t)count)));
        }
        element->Attributes->Add(key, value);
    }
    int16_t num = reader->ReadInt16();
    if (num > 0)
    {
        element->Children = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<BinaryPacker::Element>>>();
    }
    for (int32_t j = 0; j < (int32_t)num; j++)
    {
        element->Children->Add(BinaryPacker::ReadElement(reader));
    }
    return element;
}

BinaryPacker::__StaticConstructor__::__StaticConstructor__()
{
    IgnoreAttributes = [&]
    {
        auto collection_0 = System::MakeObject<System::Collections::Generic::HashSet<System::String>>();
        collection_0->Add(u"_eid");
        return collection_0;
    }();
}

} // namespace Celeste
