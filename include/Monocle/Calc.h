#pragma once

#include <xml/xml_serializer.h>
#include <xml/xml_element.h>
#include <xml/xml_attribute_collection.h>
#include <xml/xml_attribute.h>
#include <system/type_info.h>
#include <system/reflection/method_info.h>
#include <system/reflection/binding_flags.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/math.h>
#include <system/io/stream.h>
#include <system/io/file_stream.h>
#include <system/io/file_share.h>
#include <system/io/file_mode.h>
#include <system/io/file_access.h>
#include <system/exceptions.h>
#include <system/enum_helpers.h>
#include <system/enum.h>
#include <system/delegate.h>
#include <system/constraints.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/ienumerable.h>
#include <system/array.h>
#include <cstdint>

#include "Monocle/Pnt.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
namespace Graphics
{
class SpriteFont;
} // namespace Graphics
class Rectangle;
class Vector3;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class Stack;
} // namespace Generic
class IEnumerator;
} // namespace Collections
namespace Diagnostics
{
class Stopwatch;
} // namespace Diagnostics
namespace IO
{
class BinaryReader;
} // namespace IO
class TimeSpan;
namespace Xml
{
class XmlDocument;
} // namespace Xml
} // namespace System

namespace Monocle {

// Token: 0x02000121 RID: 289
class Calc
{
    typedef Calc ThisType;
    
public:

    static System::SharedPtr<System::Random> Random;
    static const float Right;
    static const float Up;
    static const float Left;
    static const float Down;
    static const float UpRight;
    static const float UpLeft;
    static const float DownRight;
    static const float DownLeft;
    static const float DegToRad;
    static const float RadToDeg;
    static const float DtR;
    static const float RtD;
    static const float Circle;
    static const float HalfCircle;
    static const float QuarterCircle;
    static const float EighthCircle;
    
    static int32_t EnumLength(const System::TypeInfo& e);
    template <typename T>
    static T StringToEnum(System::String str)
    {
        assert_is_cs_struct(T);
        
        if (System::Enum<T>::IsDefined(str))
        {
            return System::ExplicitCast<T>((System::ExplicitCast<System::Object>(System::Enum<T>::Parse(str))));
        }
        throw System::Exception(u"The string cannot be converted to the enum type.");
    }
    
    template <typename T>
    static System::ArrayPtr<T> StringsToEnums(System::ArrayPtr<System::String> strs)
    {
        assert_is_cs_struct(T);
        
        System::ArrayPtr<T> array = System::MakeArray<T>(strs->get_Length());
        for (int32_t i = 0; i < strs->get_Length(); i++)
        {
            array[i] = Calc::StringToEnum<T>(strs[i]);
        }
        return array;
    }
    
    template <typename T>
    static bool EnumHasString(System::String str)
    {
        assert_is_cs_struct(T);
        
        return System::Enum<T>::IsDefined(str);
    }
    
    static bool StartsWith(System::String str, System::String match);
    static bool EndsWith(System::String str, System::String match);
    static bool IsIgnoreCase(System::String str, const System::ArrayPtr<System::String>& matches);
    static System::String ToString(int32_t num, int32_t minDigits);
    static System::ArrayPtr<System::String> SplitLines(System::String text, System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, int32_t maxLineWidth, char16_t newLine = u'\n');
    template <typename T>
    static int32_t Count(T target, T a, T b)
    {
        int32_t num = 0;
        if (System::ObjectExt::Equals(a, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(b, target))
        {
            num++;
        }
        return num;
    }
    
    template <typename T>
    static int32_t Count(T target, T a, T b, T c)
    {
        int32_t num = 0;
        if (System::ObjectExt::Equals(a, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(b, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(c, target))
        {
            num++;
        }
        return num;
    }
    
    template <typename T>
    static int32_t Count(T target, T a, T b, T c, T d)
    {
        int32_t num = 0;
        if (System::ObjectExt::Equals(a, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(b, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(c, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(d, target))
        {
            num++;
        }
        return num;
    }
    
    template <typename T>
    static int32_t Count(T target, T a, T b, T c, T d, T e)
    {
        int32_t num = 0;
        if (System::ObjectExt::Equals(a, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(b, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(c, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(d, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(e, target))
        {
            num++;
        }
        return num;
    }
    
    template <typename T>
    static int32_t Count(T target, T a, T b, T c, T d, T e, T f)
    {
        int32_t num = 0;
        if (System::ObjectExt::Equals(a, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(b, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(c, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(d, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(e, target))
        {
            num++;
        }
        if (System::ObjectExt::Equals(f, target))
        {
            num++;
        }
        return num;
    }
    
    template <typename T>
    static T GiveMe(int32_t index, T a, T b)
    {
        if (index == 0)
        {
            return a;
        }
        if (index != 1)
        {
            throw System::Exception(u"Index was out of range!");
        }
        return b;
    }
    
    template <typename T>
    static T GiveMe(int32_t index, T a, T b, T c)
    {
        switch (index)
        {
            case 0:
                return a;
            
            case 1:
                return b;
            
            case 2:
                return c;
            
            default: 
                throw System::Exception(u"Index was out of range!");
            
        }
    }
    
    template <typename T>
    static T GiveMe(int32_t index, T a, T b, T c, T d)
    {
        switch (index)
        {
            case 0:
                return a;
            
            case 1:
                return b;
            
            case 2:
                return c;
            
            case 3:
                return d;
            
            default: 
                throw System::Exception(u"Index was out of range!");
            
        }
    }
    
    template <typename T>
    static T GiveMe(int32_t index, T a, T b, T c, T d, T e)
    {
        switch (index)
        {
            case 0:
                return a;
            
            case 1:
                return b;
            
            case 2:
                return c;
            
            case 3:
                return d;
            
            case 4:
                return e;
            
            default: 
                throw System::Exception(u"Index was out of range!");
            
        }
    }
    
    template <typename T>
    static T GiveMe(int32_t index, T a, T b, T c, T d, T e, T f)
    {
        switch (index)
        {
            case 0:
                return a;
            
            case 1:
                return b;
            
            case 2:
                return c;
            
            case 3:
                return d;
            
            case 4:
                return e;
            
            case 5:
                return f;
            
            default: 
                throw System::Exception(u"Index was out of range!");
            
        }
    }
    
    static void PushRandom(int32_t newSeed);
    static void PushRandom(System::SharedPtr<System::Random> random);
    static void PushRandom();
    static void PopRandom();
    template <typename T>
    static T Choose(System::SharedPtr<System::Random> random, T a, T b)
    {
        return Calc::GiveMe<T>(random->Next(2), a, b);
    }
    
    template <typename T>
    static T Choose(System::SharedPtr<System::Random> random, T a, T b, T c)
    {
        return Calc::GiveMe<T>(random->Next(3), a, b, c);
    }
    
    template <typename T>
    static T Choose(System::SharedPtr<System::Random> random, T a, T b, T c, T d)
    {
        return Calc::GiveMe<T>(random->Next(4), a, b, c, d);
    }
    
    template <typename T>
    static T Choose(System::SharedPtr<System::Random> random, T a, T b, T c, T d, T e)
    {
        return Calc::GiveMe<T>(random->Next(5), a, b, c, d, e);
    }
    
    template <typename T>
    static T Choose(System::SharedPtr<System::Random> random, T a, T b, T c, T d, T e, T f)
    {
        return Calc::GiveMe<T>(random->Next(6), a, b, c, d, e, f);
    }
    
    template <typename T>
    static T Choose(System::SharedPtr<System::Random> random, const System::ArrayPtr<T>& choices)
    {
        return choices[random->Next(choices->get_Length())];
    }
    
    template <typename T>
    static T Choose(System::SharedPtr<System::Random> random, System::SharedPtr<System::Collections::Generic::List<T>> choices)
    {
        return choices->idx_get(random->Next(choices->get_Count()));
    }
    
    static int32_t Range(System::SharedPtr<System::Random> random, int32_t min, int32_t max);
    static float Range(System::SharedPtr<System::Random> random, float min, float max);
    static Microsoft::Xna::Framework::Vector2 Range(System::SharedPtr<System::Random> random, Microsoft::Xna::Framework::Vector2 min, Microsoft::Xna::Framework::Vector2 max);
    static int32_t Facing(System::SharedPtr<System::Random> random);
    static bool Chance(System::SharedPtr<System::Random> random, float chance);
    static float NextFloat(System::SharedPtr<System::Random> random);
    static float NextFloat(System::SharedPtr<System::Random> random, float max);
    static float NextAngle(System::SharedPtr<System::Random> random);
    static Microsoft::Xna::Framework::Vector2 ShakeVector(System::SharedPtr<System::Random> random);
    static Microsoft::Xna::Framework::Vector2 ClosestTo(System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> list, Microsoft::Xna::Framework::Vector2 to);
    static Microsoft::Xna::Framework::Vector2 ClosestTo(System::ArrayPtr<Microsoft::Xna::Framework::Vector2> list, Microsoft::Xna::Framework::Vector2 to);
    static Microsoft::Xna::Framework::Vector2 ClosestTo(System::ArrayPtr<Microsoft::Xna::Framework::Vector2> list, Microsoft::Xna::Framework::Vector2 to, int32_t& index);
    template <typename T>
    static void Shuffle(System::SharedPtr<System::Collections::Generic::List<T>> list, System::SharedPtr<System::Random> random)
    {
        int32_t num = list->get_Count();
        while (--num > 0)
        {
            T value = list->idx_get(num);
            int32_t index;
            list->idx_set(num, list->idx_get(index = random->Next(num + 1)));
            list->idx_set(index, value);
        }
    }
    
    template <typename T>
    static void Shuffle(System::SharedPtr<System::Collections::Generic::List<T>> list)
    {
        Calc::Shuffle(list, Calc::Random);
    }
    
    template <typename T>
    static void ShuffleSetFirst(System::SharedPtr<System::Collections::Generic::List<T>> list, System::SharedPtr<System::Random> random, T first)
    {
        int32_t num = 0;
        while (list->Contains(first))
        {
            list->Remove(first);
            num++;
        }
        Calc::Shuffle(list, random);
        for (int32_t i = 0; i < num; i++)
        {
            list->Insert(0, first);
        }
    }
    
    template <typename T>
    static void ShuffleSetFirst(System::SharedPtr<System::Collections::Generic::List<T>> list, T first)
    {
        Calc::ShuffleSetFirst(list, Calc::Random, first);
    }
    
    template <typename T>
    static void ShuffleNotFirst(System::SharedPtr<System::Collections::Generic::List<T>> list, System::SharedPtr<System::Random> random, T notFirst)
    {
        int32_t num = 0;
        while (list->Contains(notFirst))
        {
            list->Remove(notFirst);
            num++;
        }
        Calc::Shuffle(list, random);
        for (int32_t i = 0; i < num; i++)
        {
            list->Insert(random->Next(list->get_Count() - 1) + 1, notFirst);
        }
    }
    
    template <typename T>
    static void ShuffleNotFirst(System::SharedPtr<System::Collections::Generic::List<T>> list, T notFirst)
    {
        Calc::ShuffleNotFirst(list, Calc::Random, notFirst);
    }
    
    static Microsoft::Xna::Framework::Color Invert(Microsoft::Xna::Framework::Color color);
    static Microsoft::Xna::Framework::Color HexToColor(System::String hex);
    static Microsoft::Xna::Framework::Color HexToColor(int32_t hex);
    static Microsoft::Xna::Framework::Color HsvToColor(float hue, float s, float v);
    static System::String ShortGameplayFormat(System::TimeSpan time);
    static System::String LongGameplayFormat(System::TimeSpan time);
    static int32_t Digits(int32_t num);
    static uint8_t HexToByte(char16_t c);
    static float Percent(float num, float zeroAt, float oneAt);
    static float SignThreshold(float value, float threshold);
    static float Min(const System::ArrayPtr<float>& values);
    static float Max(const System::ArrayPtr<float>& values);
    static int32_t Max(int32_t a, int32_t b, int32_t c, int32_t d);
    static float ToRad(float f);
    static float ToDeg(float f);
    static int32_t Axis(bool negative, bool positive, int32_t both = 0);
    static int32_t Clamp(int32_t value, int32_t min, int32_t max);
    static float Clamp(float value, float min, float max);
    static float YoYo(float value);
    static float Map(float val, float min, float max, float newMin = 0.f, float newMax = 1.f);
    static float SineMap(float counter, float newMin, float newMax);
    static float ClampedMap(float val, float min, float max, float newMin = 0.f, float newMax = 1.f);
    static float LerpSnap(float value1, float value2, float amount, float snapThreshold = 0.1f);
    static float LerpClamp(float value1, float value2, float lerp);
    static Microsoft::Xna::Framework::Vector2 LerpSnap(Microsoft::Xna::Framework::Vector2 value1, Microsoft::Xna::Framework::Vector2 value2, float amount, float snapThresholdSq = 0.1f);
    static Microsoft::Xna::Framework::Vector2 Sign(Microsoft::Xna::Framework::Vector2 vec);
    static Microsoft::Xna::Framework::Vector2 SafeNormalize(Microsoft::Xna::Framework::Vector2 vec);
    static Microsoft::Xna::Framework::Vector2 SafeNormalize(Microsoft::Xna::Framework::Vector2 vec, float length);
    static Microsoft::Xna::Framework::Vector2 SafeNormalize(Microsoft::Xna::Framework::Vector2 vec, Microsoft::Xna::Framework::Vector2 ifZero);
    static Microsoft::Xna::Framework::Vector2 SafeNormalize(Microsoft::Xna::Framework::Vector2 vec, Microsoft::Xna::Framework::Vector2 ifZero, float length);
    static Microsoft::Xna::Framework::Vector2 TurnRight(Microsoft::Xna::Framework::Vector2 vec);
    static float ReflectAngle(float angle, float axis = 0.f);
    static float ReflectAngle(float angleRadians, Microsoft::Xna::Framework::Vector2 axis);
    static Microsoft::Xna::Framework::Vector2 ClosestPointOnLine(Microsoft::Xna::Framework::Vector2 lineA, Microsoft::Xna::Framework::Vector2 lineB, Microsoft::Xna::Framework::Vector2 closestTo);
    static Microsoft::Xna::Framework::Vector2 Round(Microsoft::Xna::Framework::Vector2 vec);
    static float Snap(float value, float increment);
    static float Snap(float value, float increment, float offset);
    static float WrapAngleDeg(float angleDegrees);
    static float WrapAngle(float angleRadians);
    static Microsoft::Xna::Framework::Vector2 AngleToVector(float angleRadians, float length);
    static float AngleApproach(float val, float target, float maxMove);
    static float AngleLerp(float startAngle, float endAngle, float percent);
    static float Approach(float val, float target, float maxMove);
    static float AngleDiff(float radiansA, float radiansB);
    static float AbsAngleDiff(float radiansA, float radiansB);
    static int32_t SignAngleDiff(float radiansA, float radiansB);
    static float Angle(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to);
    static Microsoft::Xna::Framework::Color ToggleColors(Microsoft::Xna::Framework::Color current, Microsoft::Xna::Framework::Color a, Microsoft::Xna::Framework::Color b);
    static float ShorterAngleDifference(float currentAngle, float angleA, float angleB);
    static float ShorterAngleDifference(float currentAngle, float angleA, float angleB, float angleC);
    template <typename T>
    static bool IsInRange(System::ArrayPtr<T> array, int32_t index)
    {
        return index >= 0 && index < array->get_Length();
    }
    
    template <typename T>
    static bool IsInRange(System::SharedPtr<System::Collections::Generic::List<T>> list, int32_t index)
    {
        return index >= 0 && index < list->get_Count();
    }
    
    template <typename T>
    static System::ArrayPtr<T> Array(const System::ArrayPtr<T>& items)
    {
        return items;
    }
    
    template <typename T>
    static System::ArrayPtr<T> VerifyLength(System::ArrayPtr<T> array, int32_t length)
    {
        if (array == nullptr)
        {
            return System::MakeArray<T>(length);
        }
        if (array->get_Length() != length)
        {
            System::ArrayPtr<T> array2 = System::MakeArray<T>(length);
            for (int32_t i = 0; i < System::Math::Min(length, array->get_Length()); i++)
            {
                array2[i] = array[i];
            }
            return array2;
        }
        return array;
    }
    
    template <typename T>
    static System::ArrayPtr<System::ArrayPtr<T>> VerifyLength(System::ArrayPtr<System::ArrayPtr<T>> array, int32_t length0, int32_t length1)
    {
        array = Calc::VerifyLength(array, length0);
        for (int32_t i = 0; i < array->get_Length(); i++)
        {
            array[i] = Calc::VerifyLength(array[i], length1);
        }
        return array;
    }
    
    static bool BetweenInterval(float val, float interval);
    static bool OnInterval(float val, float prevVal, float interval);
    static Microsoft::Xna::Framework::Vector2 Toward(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, float length);
    static Microsoft::Xna::Framework::Vector2 Toward(System::SharedPtr<Entity> from, System::SharedPtr<Entity> to, float length);
    static Microsoft::Xna::Framework::Vector2 Perpendicular(Microsoft::Xna::Framework::Vector2 vector);
    static float Angle(Microsoft::Xna::Framework::Vector2 vector);
    static Microsoft::Xna::Framework::Vector2 Clamp(Microsoft::Xna::Framework::Vector2 val, float minX, float minY, float maxX, float maxY);
    static Microsoft::Xna::Framework::Vector2 Floor(Microsoft::Xna::Framework::Vector2 val);
    static Microsoft::Xna::Framework::Vector2 Ceiling(Microsoft::Xna::Framework::Vector2 val);
    static Microsoft::Xna::Framework::Vector2 Abs(Microsoft::Xna::Framework::Vector2 val);
    static Microsoft::Xna::Framework::Vector2 Approach(Microsoft::Xna::Framework::Vector2 val, Microsoft::Xna::Framework::Vector2 target, float maxMove);
    static Microsoft::Xna::Framework::Vector2 FourWayNormal(Microsoft::Xna::Framework::Vector2 vec);
    static Microsoft::Xna::Framework::Vector2 EightWayNormal(Microsoft::Xna::Framework::Vector2 vec);
    static Microsoft::Xna::Framework::Vector2 SnappedNormal(Microsoft::Xna::Framework::Vector2 vec, float slices);
    static Microsoft::Xna::Framework::Vector2 Snapped(Microsoft::Xna::Framework::Vector2 vec, float slices);
    static Microsoft::Xna::Framework::Vector2 XComp(Microsoft::Xna::Framework::Vector2 vec);
    static Microsoft::Xna::Framework::Vector2 YComp(Microsoft::Xna::Framework::Vector2 vec);
    static System::ArrayPtr<Microsoft::Xna::Framework::Vector2> ParseVector2List(System::String list, char16_t seperator = u'|');
    static Microsoft::Xna::Framework::Vector2 Rotate(Microsoft::Xna::Framework::Vector2 vec, float angleRadians);
    static Microsoft::Xna::Framework::Vector2 RotateTowards(Microsoft::Xna::Framework::Vector2 vec, float targetAngleRadians, float maxMoveRadians);
    static Microsoft::Xna::Framework::Vector3 RotateTowards(Microsoft::Xna::Framework::Vector3 from, Microsoft::Xna::Framework::Vector3 target, float maxRotationRadians);
    static Microsoft::Xna::Framework::Vector2 XZ(Microsoft::Xna::Framework::Vector3 vector);
    static Microsoft::Xna::Framework::Vector3 Approach(Microsoft::Xna::Framework::Vector3 v, Microsoft::Xna::Framework::Vector3 target, float amount);
    static Microsoft::Xna::Framework::Vector3 SafeNormalize(Microsoft::Xna::Framework::Vector3 v);
    static System::ArrayPtr<std::vector<int32_t>> ReadCSVIntGrid(System::String csv, int32_t width, int32_t height);
    static System::ArrayPtr<int32_t> ReadCSVInt(System::String csv);
    static System::ArrayPtr<int32_t> ReadCSVIntWithTricks(System::String csv);
    static System::ArrayPtr<System::String> ReadCSV(System::String csv);
    static System::String IntGridToCSV(System::ArrayPtr<std::vector<int32_t>> data);
    static System::ArrayPtr<std::vector<bool>> GetBitData(System::String data, char16_t rowSep = u'\n');
    static void CombineBitData(System::ArrayPtr<std::vector<bool>> combineInto, System::String data, char16_t rowSep = u'\n');
    static void CombineBitData(System::ArrayPtr<std::vector<bool>> combineInto, System::ArrayPtr<std::vector<bool>> data);
    static System::ArrayPtr<int32_t> ConvertStringArrayToIntArray(System::ArrayPtr<System::String> strings);
    static System::ArrayPtr<float> ConvertStringArrayToFloatArray(System::ArrayPtr<System::String> strings);
    static bool FileExists(System::String filename);
    template <typename T>
    static bool SaveFile(T obj, System::String filename)
    {
        assert_is_constructable(T);
        
        System::SharedPtr<System::IO::Stream> stream = System::MakeObject<System::IO::FileStream>(filename, System::IO::FileMode::Create, System::IO::FileAccess::Write, System::IO::FileShare::None);
        bool result;
        try
        {
            System::MakeObject<System::Xml::Serialization::XmlSerializer>(System::ObjectExt::GetType<T>())->Serialize(stream, System::ExplicitCast<System::Object>(obj));
            stream->Close();
            result = true;
        }
        catch (...)
        {
            stream->Close();
            result = false;
        }
        
        return result;
    }
    
    template <typename T>
    static bool LoadFile(System::String filename, T& data)
    {
        assert_is_constructable(T);
        
        System::SharedPtr<System::IO::Stream> stream = System::MakeObject<System::IO::FileStream>(filename, System::IO::FileMode::Open, System::IO::FileAccess::Read, System::IO::FileShare::Read);
        bool result;
        try
        {
            T t = System::ExplicitCast<T>((System::ExplicitCast<System::Object>(System::MakeObject<System::Xml::Serialization::XmlSerializer>(System::ObjectExt::GetType<T>())->Deserialize(stream))));
            stream->Close();
            data = t;
            result = true;
        }
        catch (...)
        {
            stream->Close();
            result = false;
        }
        
        return result;
    }
    
    static System::SharedPtr<System::Xml::XmlDocument> LoadContentXML(System::String filename);
    static System::SharedPtr<System::Xml::XmlDocument> LoadXML(System::String filename);
    static bool ContentXMLExists(System::String filename);
    static bool XMLExists(System::String filename);
    static bool HasAttr(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName);
    static System::String Attr(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName);
    static System::String Attr(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, System::String defaultValue);
    static int32_t AttrInt(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName);
    static int32_t AttrInt(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, int32_t defaultValue);
    static float AttrFloat(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName);
    static float AttrFloat(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, float defaultValue);
    static Microsoft::Xna::Framework::Vector3 AttrVector3(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName);
    static Microsoft::Xna::Framework::Vector2 AttrVector2(System::SharedPtr<System::Xml::XmlElement> xml, System::String xAttributeName, System::String yAttributeName);
    static Microsoft::Xna::Framework::Vector2 AttrVector2(System::SharedPtr<System::Xml::XmlElement> xml, System::String xAttributeName, System::String yAttributeName, Microsoft::Xna::Framework::Vector2 defaultValue);
    static bool AttrBool(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName);
    static bool AttrBool(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, bool defaultValue);
    static char16_t AttrChar(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName);
    static char16_t AttrChar(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, char16_t defaultValue);
    template <typename T>
    static T AttrEnum(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName)
    {
        assert_is_cs_struct(T);
        
        if (System::Enum<T>::IsDefined(xml->get_Attributes()->idx_get(attributeName)->get_InnerText()))
        {
            return System::ExplicitCast<T>((System::ExplicitCast<System::Object>(System::Enum<T>::Parse(xml->get_Attributes()->idx_get(attributeName)->get_InnerText()))));
        }
        throw System::Exception(u"The attribute value cannot be converted to the enum type.");
    }
    
    template <typename T>
    static T AttrEnum(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, T defaultValue)
    {
        assert_is_cs_struct(T);
        
        if (!Calc::HasAttr(xml, attributeName))
        {
            return defaultValue;
        }
        return Calc::AttrEnum(xml, attributeName);
    }
    
    static Microsoft::Xna::Framework::Color AttrHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName);
    static Microsoft::Xna::Framework::Color AttrHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, Microsoft::Xna::Framework::Color defaultValue);
    static Microsoft::Xna::Framework::Color AttrHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, System::String defaultValue);
    static Microsoft::Xna::Framework::Vector2 Position(System::SharedPtr<System::Xml::XmlElement> xml);
    static Microsoft::Xna::Framework::Vector2 Position(System::SharedPtr<System::Xml::XmlElement> xml, Microsoft::Xna::Framework::Vector2 defaultPosition);
    static int32_t X(System::SharedPtr<System::Xml::XmlElement> xml);
    static int32_t X(System::SharedPtr<System::Xml::XmlElement> xml, int32_t defaultX);
    static int32_t Y(System::SharedPtr<System::Xml::XmlElement> xml);
    static int32_t Y(System::SharedPtr<System::Xml::XmlElement> xml, int32_t defaultY);
    static int32_t Width(System::SharedPtr<System::Xml::XmlElement> xml);
    static int32_t Width(System::SharedPtr<System::Xml::XmlElement> xml, int32_t defaultWidth);
    static int32_t Height(System::SharedPtr<System::Xml::XmlElement> xml);
    static int32_t Height(System::SharedPtr<System::Xml::XmlElement> xml, int32_t defaultHeight);
    static Microsoft::Xna::Framework::Rectangle Rect(System::SharedPtr<System::Xml::XmlElement> xml);
    static int32_t ID(System::SharedPtr<System::Xml::XmlElement> xml);
    static int32_t InnerInt(System::SharedPtr<System::Xml::XmlElement> xml);
    static float InnerFloat(System::SharedPtr<System::Xml::XmlElement> xml);
    static bool InnerBool(System::SharedPtr<System::Xml::XmlElement> xml);
    template <typename T>
    static T InnerEnum(System::SharedPtr<System::Xml::XmlElement> xml)
    {
        assert_is_cs_struct(T);
        
        if (System::Enum<T>::IsDefined(xml->get_InnerText()))
        {
            return System::ExplicitCast<T>((System::ExplicitCast<System::Object>(System::Enum<T>::Parse(xml->get_InnerText()))));
        }
        throw System::Exception(u"The attribute value cannot be converted to the enum type.");
    }
    
    static Microsoft::Xna::Framework::Color InnerHexColor(System::SharedPtr<System::Xml::XmlElement> xml);
    static bool HasChild(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName);
    static System::String ChildText(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName);
    static System::String ChildText(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, System::String defaultValue);
    static int32_t ChildInt(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName);
    static int32_t ChildInt(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, int32_t defaultValue);
    static float ChildFloat(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName);
    static float ChildFloat(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, float defaultValue);
    static bool ChildBool(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName);
    static bool ChildBool(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, bool defaultValue);
    template <typename T>
    static T ChildEnum(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName)
    {
        assert_is_cs_struct(T);
        
        if (System::Enum<T>::IsDefined(xml->idx_get(childName)->get_InnerText()))
        {
            return System::ExplicitCast<T>((System::ExplicitCast<System::Object>(System::Enum<T>::Parse(xml->idx_get(childName)->get_InnerText()))));
        }
        throw System::Exception(u"The attribute value cannot be converted to the enum type.");
    }
    
    template <typename T>
    static T ChildEnum(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, T defaultValue)
    {
        assert_is_cs_struct(T);
        
        if (!Calc::HasChild(xml, childName))
        {
            return defaultValue;
        }
        if (System::Enum<T>::IsDefined(xml->idx_get(childName)->get_InnerText()))
        {
            return System::ExplicitCast<T>((System::ExplicitCast<System::Object>(System::Enum<T>::Parse(xml->idx_get(childName)->get_InnerText()))));
        }
        throw System::Exception(u"The attribute value cannot be converted to the enum type.");
    }
    
    static Microsoft::Xna::Framework::Color ChildHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName);
    static Microsoft::Xna::Framework::Color ChildHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, Microsoft::Xna::Framework::Color defaultValue);
    static Microsoft::Xna::Framework::Color ChildHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, System::String defaultValue);
    static Microsoft::Xna::Framework::Vector2 ChildPosition(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName);
    static Microsoft::Xna::Framework::Vector2 ChildPosition(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, Microsoft::Xna::Framework::Vector2 defaultValue);
    static Microsoft::Xna::Framework::Vector2 FirstNode(System::SharedPtr<System::Xml::XmlElement> xml);
    static System::Nullable<Microsoft::Xna::Framework::Vector2> FirstNodeNullable(System::SharedPtr<System::Xml::XmlElement> xml);
    static System::Nullable<Microsoft::Xna::Framework::Vector2> FirstNodeNullable(System::SharedPtr<System::Xml::XmlElement> xml, Microsoft::Xna::Framework::Vector2 offset);
    static System::ArrayPtr<Microsoft::Xna::Framework::Vector2> Nodes(System::SharedPtr<System::Xml::XmlElement> xml, bool includePosition = false);
    static System::ArrayPtr<Microsoft::Xna::Framework::Vector2> Nodes(System::SharedPtr<System::Xml::XmlElement> xml, Microsoft::Xna::Framework::Vector2 offset, bool includePosition = false);
    static Microsoft::Xna::Framework::Vector2 GetNode(System::SharedPtr<System::Xml::XmlElement> xml, int32_t nodeNum);
    static System::Nullable<Microsoft::Xna::Framework::Vector2> GetNodeNullable(System::SharedPtr<System::Xml::XmlElement> xml, int32_t nodeNum);
    static void SetAttr(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, System::SharedPtr<System::Object> setTo);
    static void SetChild(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, System::SharedPtr<System::Object> setTo);
    static System::SharedPtr<System::Xml::XmlElement> CreateChild(System::SharedPtr<System::Xml::XmlDocument> doc, System::String childName);
    static System::SharedPtr<System::Xml::XmlElement> CreateChild(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName);
    static int32_t SortLeftToRight(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b);
    static int32_t SortRightToLeft(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b);
    static int32_t SortTopToBottom(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b);
    static int32_t SortBottomToTop(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b);
    static int32_t SortByDepth(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b);
    static int32_t SortByDepthReversed(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b);
    static void Log();
    static void TimeLog();
    static void Log(const System::ArrayPtr<System::SharedPtr<System::Object>>& obj);
    static void TimeLog(System::SharedPtr<System::Object> obj);
    template <typename T>
    static void LogEach(System::SharedPtr<System::Collections::Generic::IEnumerable<T>> collection)
    {
        auto t_enumerator = (collection)->GetEnumerator();
        while (t_enumerator->MoveNext())
        {
            auto&& t = t_enumerator->get_Current();
            
        }
    }
    
    static void Dissect(System::SharedPtr<System::Object> obj);
    static void StartTimer();
    static void EndTimer();
    template <typename T>
    static System::SharedPtr<System::Delegate> GetMethod(System::SharedPtr<System::Object> obj, System::String method)
    {
        assert_is_cs_class(T);
        
        if (System::ObjectExt::GetType(obj).GetMethod(method, System::Reflection::BindingFlags::Instance | System::Reflection::BindingFlags::Public | System::Reflection::BindingFlags::NonPublic) == nullptr)
        {
            return nullptr;
        }
        return System::Delegate::CreateDelegate(System::ObjectExt::GetType<T>(), obj, method);
    }
    
    template <typename T>
    static T At(System::ArrayPtr<std::vector<T>> arr, Pnt at)
    {
        return arr[at.X][at.Y];
    }
    
    static System::String ConvertPath(System::String path);
    static System::String ReadNullTerminatedString(System::SharedPtr<System::IO::BinaryReader> stream);
    static System::SharedPtr<System::Collections::IEnumerator> Do(const System::ArrayPtr<System::SharedPtr<System::Collections::IEnumerator>>& numerators);
    static Microsoft::Xna::Framework::Rectangle ClampTo(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Rectangle clamp);
    
private:

    static System::SharedPtr<System::Collections::Generic::Stack<System::SharedPtr<System::Random>>> randomStack;
    static System::ArrayPtr<int32_t> shakeVectorOffsets;
    static const System::String Hex;
    static System::SharedPtr<System::Diagnostics::Stopwatch> stopwatch;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
public:
    Calc() = delete;
};

} // namespace Monocle


