#pragma once

#include <system/array.h>
#include <cstdint>

namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
} // namespace Collections
namespace IO
{
class BinaryReader;
class BinaryWriter;
} // namespace IO
namespace Xml
{
class XmlElement;
} // namespace Xml
} // namespace System

namespace Celeste {

// Token: 0x0200024E RID: 590
class BinaryPacker
{
    typedef BinaryPacker ThisType;
    
public:

    class Element : public System::Object
    {
        typedef Element ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String Package;
        System::String Name;
        System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Object>>> Attributes;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<BinaryPacker::Element>>> Children;
        
        bool HasAttr(System::String name);
        System::String Attr(System::String name, System::String defaultValue = u"");
        bool AttrBool(System::String name, bool defaultValue = false);
        float AttrFloat(System::String name, float defaultValue = 0.f);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static System::SharedPtr<System::Collections::Generic::HashSet<System::String>> IgnoreAttributes;
    static System::String InnerTextAttributeName;
    static System::String OutputFileExtension;
    
    static void ToBinary(System::String filename, System::String outdir = nullptr);
    static void ToBinary(System::SharedPtr<System::Xml::XmlElement> rootElement, System::String outfilename);
    static System::SharedPtr<BinaryPacker::Element> FromBinary(System::String filename);
    
private:

    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, int16_t>> stringValue;
    static System::ArrayPtr<System::String> stringLookup;
    static int16_t stringCounter;
    
    static void CreateLookupTable(System::SharedPtr<System::Xml::XmlElement> element);
    static void AddLookupValue(System::String name);
    static void WriteElement(System::SharedPtr<System::IO::BinaryWriter> writer, System::SharedPtr<System::Xml::XmlElement> element);
    static bool ParseValue(System::String value, uint8_t& type, System::SharedPtr<System::Object>& result);
    static System::SharedPtr<BinaryPacker::Element> ReadElement(System::SharedPtr<System::IO::BinaryReader> reader);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
public:
    BinaryPacker() = delete;
};

} // namespace Celeste


