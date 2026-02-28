#include "Monocle/Calc.h"

#include <xml/xml_node_list.h>
#include <xml/xml_node.h>
#include <xml/xml_document.h>
#include <system/timespan.h>
#include <system/text/string_builder.h>
#include <system/string_extra.h>
#include <system/string_comparison.h>
#include <system/string.h>
#include <system/reflection/field_info.h>
#include <system/primitive_types.h>
#include <system/multi_array.h>
#include <system/linq/enumerable.h>
#include <system/io/path.h>
#include <system/io/file.h>
#include <system/io/binary_reader.h>
#include <system/globalization/culture_info.h>
#include <system/func.h>
#include <system/diagnostics/stopwatch.h>
#include <system/details/dispose_guard.h>
#include <system/convert.h>
#include <system/collections/stack.h>
#include <system/collections/ienumerator_ng.h>
#include <system/char.h>
#include <system/boxed_value.h>
#include <functional>

#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"

namespace Monocle {

System::SharedPtr<System::Random> Calc::Random;
System::SharedPtr<System::Collections::Generic::Stack<System::SharedPtr<System::Random>>> Calc::randomStack;
System::ArrayPtr<int32_t> Calc::shakeVectorOffsets;
const float Calc::Right = 0.f;
const float Calc::Up = -1.5707964f;
const float Calc::Left = 3.1415927f;
const float Calc::Down = 1.5707964f;
const float Calc::UpRight = -0.7853982f;
const float Calc::UpLeft = -2.3561945f;
const float Calc::DownRight = 0.7853982f;
const float Calc::DownLeft = 2.3561945f;
const float Calc::DegToRad = 0.017453292f;
const float Calc::RadToDeg = 57.295776f;
const float Calc::DtR = 0.017453292f;
const float Calc::RtD = 57.295776f;
const float Calc::Circle = 6.2831855f;
const float Calc::HalfCircle = 3.1415927f;
const float Calc::QuarterCircle = 1.5707964f;
const float Calc::EighthCircle = 0.7853982f;
const System::String Calc::Hex = u"0123456789ABCDEF";
System::SharedPtr<System::Diagnostics::Stopwatch> Calc::stopwatch;

Calc::__StaticConstructor__ Calc::s_constructor__;

int32_t Calc::EnumLength(const System::TypeInfo& e)
{
    return System::BoxedValueBase::GetNames(e)->get_Length();
}

bool Calc::StartsWith(System::String str, System::String match)
{
    return str.IndexOf(match) == 0;
}

bool Calc::EndsWith(System::String str, System::String match)
{
    return str.LastIndexOf(match) == str.get_Length() - match.get_Length();
}

bool Calc::IsIgnoreCase(System::String str, const System::ArrayPtr<System::String>& matches)
{
    if (System::String::IsNullOrEmpty(str))
    {
        return false;
    }
    
    {
        for (System::String value : matches)
        {
            if (str.Equals(value, System::StringComparison::InvariantCultureIgnoreCase))
            {
                return true;
            }
        }
        
    }
    return false;
}

System::String Calc::ToString(int32_t num, int32_t minDigits)
{
    System::String text = System::Convert::ToString(num);
    while (text.get_Length() < minDigits)
    {
        text = System::String(u"0") + text;
    }
    return text;
}

System::ArrayPtr<System::String> Calc::SplitLines(System::String text, System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, int32_t maxLineWidth, char16_t newLine /* = u'\n'*/)
{
    System::SharedPtr<System::Collections::Generic::List<System::String>> list = System::MakeObject<System::Collections::Generic::List<System::String>>();
    
    {
        for (System::String text2 : text.Split(System::MakeArray<char16_t>({newLine})))
        {
            System::String text3 = u"";
            
            {
                for (System::String text4 : text2.Split(System::MakeArray<char16_t>({u' '})))
                {
                    if (font->MeasureString(text3 + u" " + text4).X > (float)maxLineWidth)
                    {
                        list->Add(text3);
                        text3 = text4;
                    }
                    else
                    {
                        if (text3 != u"")
                        {
                            text3 += u" ";
                        }
                        text3 += text4;
                    }
                }
                
            }
            list->Add(text3);
        }
        
    }
    return list->ToArray();
}

void Calc::PushRandom(int32_t newSeed)
{
    Calc::randomStack->Push(Calc::Random);
    Calc::Random = System::MakeObject<System::Random>(newSeed);
}

void Calc::PushRandom(System::SharedPtr<System::Random> random)
{
    Calc::randomStack->Push(Calc::Random);
    Calc::Random = random;
}

void Calc::PushRandom()
{
    Calc::randomStack->Push(Calc::Random);
    Calc::Random = System::MakeObject<System::Random>();
}

void Calc::PopRandom()
{
    Calc::Random = Calc::randomStack->Pop();
}

int32_t Calc::Range(System::SharedPtr<System::Random> random, int32_t min, int32_t max)
{
    return min + random->Next(max - min);
}

float Calc::Range(System::SharedPtr<System::Random> random, float min, float max)
{
    return min + Calc::NextFloat(random, max - min);
}

Microsoft::Xna::Framework::Vector2 Calc::Range(System::SharedPtr<System::Random> random, Microsoft::Xna::Framework::Vector2 min, Microsoft::Xna::Framework::Vector2 max)
{
    return min + Microsoft::Xna::Framework::Vector2(Calc::NextFloat(random, max.X - min.X), Calc::NextFloat(random, max.Y - min.Y));
}

int32_t Calc::Facing(System::SharedPtr<System::Random> random)
{
    if (Calc::NextFloat(random) >= 0.5f)
    {
        return 1;
    }
    return -1;
}

bool Calc::Chance(System::SharedPtr<System::Random> random, float chance)
{
    return Calc::NextFloat(random) < chance;
}

float Calc::NextFloat(System::SharedPtr<System::Random> random)
{
    return (float)random->NextDouble();
}

float Calc::NextFloat(System::SharedPtr<System::Random> random, float max)
{
    return Calc::NextFloat(random) * max;
}

float Calc::NextAngle(System::SharedPtr<System::Random> random)
{
    return Calc::NextFloat(random) * 6.2831855f;
}

Microsoft::Xna::Framework::Vector2 Calc::ShakeVector(System::SharedPtr<System::Random> random)
{
    return Microsoft::Xna::Framework::Vector2((float)Calc::Choose(random, Calc::shakeVectorOffsets), (float)Calc::Choose(random, Calc::shakeVectorOffsets));
}

Microsoft::Xna::Framework::Vector2 Calc::ClosestTo(System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> list, Microsoft::Xna::Framework::Vector2 to)
{
    Microsoft::Xna::Framework::Vector2 result = list->idx_get(0);
    float num = Microsoft::Xna::Framework::Vector2::DistanceSquared(list->idx_get(0), to);
    for (int32_t i = 1; i < list->get_Count(); i++)
    {
        float num2 = Microsoft::Xna::Framework::Vector2::DistanceSquared(list->idx_get(i), to);
        if (num2 < num)
        {
            num = num2;
            result = list->idx_get(i);
        }
    }
    return result;
}

Microsoft::Xna::Framework::Vector2 Calc::ClosestTo(System::ArrayPtr<Microsoft::Xna::Framework::Vector2> list, Microsoft::Xna::Framework::Vector2 to)
{
    Microsoft::Xna::Framework::Vector2 result = list[0];
    float num = Microsoft::Xna::Framework::Vector2::DistanceSquared(list[0], to);
    for (int32_t i = 1; i < list->get_Length(); i++)
    {
        float num2 = Microsoft::Xna::Framework::Vector2::DistanceSquared(list[i], to);
        if (num2 < num)
        {
            num = num2;
            result = list[i];
        }
    }
    return result;
}

Microsoft::Xna::Framework::Vector2 Calc::ClosestTo(System::ArrayPtr<Microsoft::Xna::Framework::Vector2> list, Microsoft::Xna::Framework::Vector2 to, int32_t& index)
{
    index = 0;
    Microsoft::Xna::Framework::Vector2 result = list[0];
    float num = Microsoft::Xna::Framework::Vector2::DistanceSquared(list[0], to);
    for (int32_t i = 1; i < list->get_Length(); i++)
    {
        float num2 = Microsoft::Xna::Framework::Vector2::DistanceSquared(list[i], to);
        if (num2 < num)
        {
            index = i;
            num = num2;
            result = list[i];
        }
    }
    return result;
}

Microsoft::Xna::Framework::Color Calc::Invert(Microsoft::Xna::Framework::Color color)
{
    return Microsoft::Xna::Framework::Color((int32_t)(std::numeric_limits<uint8_t>::max() - color.get_R()), (int32_t)(std::numeric_limits<uint8_t>::max() - color.get_G()), (int32_t)(std::numeric_limits<uint8_t>::max() - color.get_B()), (int32_t)color.get_A());
}

Microsoft::Xna::Framework::Color Calc::HexToColor(System::String hex)
{
    int32_t num = 0;
    if (hex.get_Length() >= 1 && hex[0] == u'#')
    {
        num = 1;
    }
    if (hex.get_Length() - num >= 6)
    {
        float r = (float)(Calc::HexToByte(hex[num]) * 16 + Calc::HexToByte(hex[num + 1])) / 255.f;
        float g = (float)(Calc::HexToByte(hex[num + 2]) * 16 + Calc::HexToByte(hex[num + 3])) / 255.f;
        float b = (float)(Calc::HexToByte(hex[num + 4]) * 16 + Calc::HexToByte(hex[num + 5])) / 255.f;
        return Microsoft::Xna::Framework::Color(r, g, b);
    }
    int32_t hex2;
    if (System::Int32::TryParse(hex.Substring(num), hex2))
    {
        return Calc::HexToColor(hex2);
    }
    return Microsoft::Xna::Framework::Color::get_White();
}

Microsoft::Xna::Framework::Color Calc::HexToColor(int32_t hex)
{
    return [&]{ auto tmp_0 = Microsoft::Xna::Framework::Color(); tmp_0.set_A(std::numeric_limits<uint8_t>::max()); tmp_0.set_R((uint8_t)(static_cast<int32_t>(hex >> 16))); tmp_0.set_G((uint8_t)(static_cast<int32_t>(hex >> 8))); tmp_0.set_B((uint8_t)hex); return tmp_0; }();
}

Microsoft::Xna::Framework::Color Calc::HsvToColor(float hue, float s, float v)
{
    int32_t num = (int32_t)(hue * 360.f);
    float num2 = s * v;
    float num3 = num2 * (1.f - System::Math::Abs(System::Math::Modulus((float)num / 60.f,2.f) - 1.f));
    float num4 = v - num2;
    if (num < 60)
    {
        return Microsoft::Xna::Framework::Color(num4 + num2, num4 + num3, num4);
    }
    if (num < 120)
    {
        return Microsoft::Xna::Framework::Color(num4 + num3, num4 + num2, num4);
    }
    if (num < 180)
    {
        return Microsoft::Xna::Framework::Color(num4, num4 + num2, num4 + num3);
    }
    if (num < 240)
    {
        return Microsoft::Xna::Framework::Color(num4, num4 + num3, num4 + num2);
    }
    if (num < 300)
    {
        return Microsoft::Xna::Framework::Color(num4 + num3, num4, num4 + num2);
    }
    return Microsoft::Xna::Framework::Color(num4 + num2, num4, num4 + num3);
}

System::String Calc::ShortGameplayFormat(System::TimeSpan time)
{
    if (time.get_TotalHours() >= 1.0)
    {
        return System::Convert::ToString((int32_t)time.get_TotalHours()) + u":" + time.ToString(u"mm\\:ss\\.fff");
    }
    return time.ToString(u"m\\:ss\\.fff");
}

System::String Calc::LongGameplayFormat(System::TimeSpan time)
{
    System::SharedPtr<System::Text::StringBuilder> stringBuilder = System::MakeObject<System::Text::StringBuilder>();
    if (time.get_TotalDays() >= 2.0)
    {
        stringBuilder->Append((int32_t)time.get_TotalDays());
        stringBuilder->Append(u" days, ");
    }
    else if (time.get_TotalDays() >= 1.0)
    {
        stringBuilder->Append(u"1 day, ");
    }
    stringBuilder->Append(System::Convert::ToString((time.get_TotalHours() - (double)((int32_t)time.get_TotalDays() * 24)), u"0.0"));
    stringBuilder->Append(u" hours");
    return stringBuilder->ToString();
}

int32_t Calc::Digits(int32_t num)
{
    int32_t num2 = 1;
    int32_t num3 = 10;
    while (num >= num3)
    {
        num2++;
        num3 *= 10;
    }
    return num2;
}

uint8_t Calc::HexToByte(char16_t c)
{
    return (uint8_t)System::String(u"0123456789ABCDEF").IndexOf(System::Char::ToUpper(c));
}

float Calc::Percent(float num, float zeroAt, float oneAt)
{
    return Microsoft::Xna::Framework::MathHelper::Clamp((num - zeroAt) / (oneAt - zeroAt), 0.f, 1.f);
}

float Calc::SignThreshold(float value, float threshold)
{
    if (System::Math::Abs(value) >= threshold)
    {
        return (float)System::Math::Sign(value);
    }
    return 0.f;
}

float Calc::Min(const System::ArrayPtr<float>& values)
{
    float num = values[0];
    for (int32_t i = 1; i < values->get_Length(); i++)
    {
        num = Microsoft::Xna::Framework::MathHelper::Min(values[i], num);
    }
    return num;
}

float Calc::Max(const System::ArrayPtr<float>& values)
{
    float num = values[0];
    for (int32_t i = 1; i < values->get_Length(); i++)
    {
        num = Microsoft::Xna::Framework::MathHelper::Max(values[i], num);
    }
    return num;
}

int32_t Calc::Max(int32_t a, int32_t b, int32_t c, int32_t d)
{
    return System::Math::Max(System::Math::Max(System::Math::Max(a, b), c), d);
}

float Calc::ToRad(float f)
{
    return f * 0.017453292f;
}

float Calc::ToDeg(float f)
{
    return f * 57.295776f;
}

int32_t Calc::Axis(bool negative, bool positive, int32_t both /* = 0*/)
{
    if (negative)
    {
        if (positive)
        {
            return both;
        }
        return -1;
    }
    else
    {
        if (positive)
        {
            return 1;
        }
        return 0;
    }
}

int32_t Calc::Clamp(int32_t value, int32_t min, int32_t max)
{
    return System::Math::Min(System::Math::Max(value, min), max);
}

float Calc::Clamp(float value, float min, float max)
{
    return System::Math::Min(System::Math::Max(value, min), max);
}

float Calc::YoYo(float value)
{
    if (value <= 0.5f)
    {
        return value * 2.f;
    }
    return 1.f - (value - 0.5f) * 2.f;
}

float Calc::Map(float val, float min, float max, float newMin /* = 0.f*/, float newMax /* = 1.f*/)
{
    return (val - min) / (max - min) * (newMax - newMin) + newMin;
}

float Calc::SineMap(float counter, float newMin, float newMax)
{
    return Calc::Map((float)System::Math::Sin((double)counter), -1.f, 1.f, newMin, newMax);
}

float Calc::ClampedMap(float val, float min, float max, float newMin /* = 0.f*/, float newMax /* = 1.f*/)
{
    return Microsoft::Xna::Framework::MathHelper::Clamp((val - min) / (max - min), 0.f, 1.f) * (newMax - newMin) + newMin;
}

float Calc::LerpSnap(float value1, float value2, float amount, float snapThreshold /* = 0.1f*/)
{
    float num = Microsoft::Xna::Framework::MathHelper::Lerp(value1, value2, amount);
    if (System::Math::Abs(num - value2) < snapThreshold)
    {
        return value2;
    }
    return num;
}

float Calc::LerpClamp(float value1, float value2, float lerp)
{
    return Microsoft::Xna::Framework::MathHelper::Lerp(value1, value2, Microsoft::Xna::Framework::MathHelper::Clamp(lerp, 0.f, 1.f));
}

Microsoft::Xna::Framework::Vector2 Calc::LerpSnap(Microsoft::Xna::Framework::Vector2 value1, Microsoft::Xna::Framework::Vector2 value2, float amount, float snapThresholdSq /* = 0.1f*/)
{
    Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2::Lerp(value1, value2, amount);
    if ((vector - value2).LengthSquared() < snapThresholdSq)
    {
        return value2;
    }
    return vector;
}

Microsoft::Xna::Framework::Vector2 Calc::Sign(Microsoft::Xna::Framework::Vector2 vec)
{
    return Microsoft::Xna::Framework::Vector2((float)System::Math::Sign(vec.X), (float)System::Math::Sign(vec.Y));
}

Microsoft::Xna::Framework::Vector2 Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2 vec)
{
    return Calc::SafeNormalize(vec, Microsoft::Xna::Framework::Vector2::get_Zero());
}

Microsoft::Xna::Framework::Vector2 Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2 vec, float length)
{
    return Calc::SafeNormalize(vec, Microsoft::Xna::Framework::Vector2::get_Zero(), length);
}

Microsoft::Xna::Framework::Vector2 Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2 vec, Microsoft::Xna::Framework::Vector2 ifZero)
{
    if (vec == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        return ifZero;
    }
    vec.Normalize();
    return vec;
}

Microsoft::Xna::Framework::Vector2 Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2 vec, Microsoft::Xna::Framework::Vector2 ifZero, float length)
{
    if (vec == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        return ifZero * length;
    }
    vec.Normalize();
    return vec * length;
}

Microsoft::Xna::Framework::Vector2 Calc::TurnRight(Microsoft::Xna::Framework::Vector2 vec)
{
    return Microsoft::Xna::Framework::Vector2(-vec.Y, vec.X);
}

float Calc::ReflectAngle(float angle, float axis /* = 0.f*/)
{
    return -(angle + axis) - axis;
}

float Calc::ReflectAngle(float angleRadians, Microsoft::Xna::Framework::Vector2 axis)
{
    return Calc::ReflectAngle(angleRadians, Calc::Angle(axis));
}

Microsoft::Xna::Framework::Vector2 Calc::ClosestPointOnLine(Microsoft::Xna::Framework::Vector2 lineA, Microsoft::Xna::Framework::Vector2 lineB, Microsoft::Xna::Framework::Vector2 closestTo)
{
    Microsoft::Xna::Framework::Vector2 vector = lineB - lineA;
    float num = Microsoft::Xna::Framework::Vector2::Dot(closestTo - lineA, vector) / Microsoft::Xna::Framework::Vector2::Dot(vector, vector);
    num = Microsoft::Xna::Framework::MathHelper::Clamp(num, 0.f, 1.f);
    return lineA + vector * num;
}

Microsoft::Xna::Framework::Vector2 Calc::Round(Microsoft::Xna::Framework::Vector2 vec)
{
    return Microsoft::Xna::Framework::Vector2((float)System::Math::Round((double)vec.X), (float)System::Math::Round((double)vec.Y));
}

float Calc::Snap(float value, float increment)
{
    return (float)System::Math::Round((double)(value / increment)) * increment;
}

float Calc::Snap(float value, float increment, float offset)
{
    return (float)System::Math::Round((double)((value - offset) / increment)) * increment + offset;
}

float Calc::WrapAngleDeg(float angleDegrees)
{
    return (System::Math::Modulus((angleDegrees * (float)System::Math::Sign(angleDegrees) + 180.f),360.f) - 180.f) * (float)System::Math::Sign(angleDegrees);
}

float Calc::WrapAngle(float angleRadians)
{
    return (System::Math::Modulus((angleRadians * (float)System::Math::Sign(angleRadians) + 3.1415927f),6.2831855f) - 3.1415927f) * (float)System::Math::Sign(angleRadians);
}

Microsoft::Xna::Framework::Vector2 Calc::AngleToVector(float angleRadians, float length)
{
    return Microsoft::Xna::Framework::Vector2((float)System::Math::Cos((double)angleRadians) * length, (float)System::Math::Sin((double)angleRadians) * length);
}

float Calc::AngleApproach(float val, float target, float maxMove)
{
    float value = Calc::AngleDiff(val, target);
    if (System::Math::Abs(value) < maxMove)
    {
        return target;
    }
    return val + Microsoft::Xna::Framework::MathHelper::Clamp(value, -maxMove, maxMove);
}

float Calc::AngleLerp(float startAngle, float endAngle, float percent)
{
    return startAngle + Calc::AngleDiff(startAngle, endAngle) * percent;
}

float Calc::Approach(float val, float target, float maxMove)
{
    if (val <= target)
    {
        return System::Math::Min(val + maxMove, target);
    }
    return System::Math::Max(val - maxMove, target);
}

float Calc::AngleDiff(float radiansA, float radiansB)
{
    float num;
    for (num = radiansB - radiansA; num > 3.1415927f; num -= 6.2831855f)
    {
    }
    while (num <= -3.1415927f)
    {
        num += 6.2831855f;
    }
    return num;
}

float Calc::AbsAngleDiff(float radiansA, float radiansB)
{
    return System::Math::Abs(Calc::AngleDiff(radiansA, radiansB));
}

int32_t Calc::SignAngleDiff(float radiansA, float radiansB)
{
    return System::Math::Sign(Calc::AngleDiff(radiansA, radiansB));
}

float Calc::Angle(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to)
{
    return (float)System::Math::Atan2((double)(to.Y - from.Y), (double)(to.X - from.X));
}

Microsoft::Xna::Framework::Color Calc::ToggleColors(Microsoft::Xna::Framework::Color current, Microsoft::Xna::Framework::Color a, Microsoft::Xna::Framework::Color b)
{
    if (current == a)
    {
        return b;
    }
    return a;
}

float Calc::ShorterAngleDifference(float currentAngle, float angleA, float angleB)
{
    if (System::Math::Abs(Calc::AngleDiff(currentAngle, angleA)) < System::Math::Abs(Calc::AngleDiff(currentAngle, angleB)))
    {
        return angleA;
    }
    return angleB;
}

float Calc::ShorterAngleDifference(float currentAngle, float angleA, float angleB, float angleC)
{
    if (System::Math::Abs(Calc::AngleDiff(currentAngle, angleA)) < System::Math::Abs(Calc::AngleDiff(currentAngle, angleB)))
    {
        return Calc::ShorterAngleDifference(currentAngle, angleA, angleC);
    }
    return Calc::ShorterAngleDifference(currentAngle, angleB, angleC);
}

bool Calc::BetweenInterval(float val, float interval)
{
    return System::Math::Modulus(val,(interval * 2.f)) > interval;
}

bool Calc::OnInterval(float val, float prevVal, float interval)
{
    return (int32_t)(prevVal / interval) != (int32_t)(val / interval);
}

Microsoft::Xna::Framework::Vector2 Calc::Toward(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, float length)
{
    if (from == to)
    {
        return Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    return Calc::SafeNormalize((to - from), length);
}

Microsoft::Xna::Framework::Vector2 Calc::Toward(System::SharedPtr<Entity> from, System::SharedPtr<Entity> to, float length)
{
    return Calc::Toward(from->Position, to->Position, length);
}

Microsoft::Xna::Framework::Vector2 Calc::Perpendicular(Microsoft::Xna::Framework::Vector2 vector)
{
    return Microsoft::Xna::Framework::Vector2(-vector.Y, vector.X);
}

float Calc::Angle(Microsoft::Xna::Framework::Vector2 vector)
{
    return (float)System::Math::Atan2((double)vector.Y, (double)vector.X);
}

Microsoft::Xna::Framework::Vector2 Calc::Clamp(Microsoft::Xna::Framework::Vector2 val, float minX, float minY, float maxX, float maxY)
{
    return Microsoft::Xna::Framework::Vector2(Microsoft::Xna::Framework::MathHelper::Clamp(val.X, minX, maxX), Microsoft::Xna::Framework::MathHelper::Clamp(val.Y, minY, maxY));
}

Microsoft::Xna::Framework::Vector2 Calc::Floor(Microsoft::Xna::Framework::Vector2 val)
{
    return Microsoft::Xna::Framework::Vector2((float)((int32_t)System::Math::Floor((double)val.X)), (float)((int32_t)System::Math::Floor((double)val.Y)));
}

Microsoft::Xna::Framework::Vector2 Calc::Ceiling(Microsoft::Xna::Framework::Vector2 val)
{
    return Microsoft::Xna::Framework::Vector2((float)((int32_t)System::Math::Ceiling((double)val.X)), (float)((int32_t)System::Math::Ceiling((double)val.Y)));
}

Microsoft::Xna::Framework::Vector2 Calc::Abs(Microsoft::Xna::Framework::Vector2 val)
{
    return Microsoft::Xna::Framework::Vector2(System::Math::Abs(val.X), System::Math::Abs(val.Y));
}

Microsoft::Xna::Framework::Vector2 Calc::Approach(Microsoft::Xna::Framework::Vector2 val, Microsoft::Xna::Framework::Vector2 target, float maxMove)
{
    if (maxMove == 0.f || val == target)
    {
        return val;
    }
    Microsoft::Xna::Framework::Vector2 value = target - val;
    if (value.Length() < maxMove)
    {
        return target;
    }
    value.Normalize();
    return val + value * maxMove;
}

Microsoft::Xna::Framework::Vector2 Calc::FourWayNormal(Microsoft::Xna::Framework::Vector2 vec)
{
    if (vec == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        return Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    vec = Calc::AngleToVector((float)System::Math::Floor((double)((Calc::Angle(vec) + 0.7853982f) / 1.5707964f)) * 1.5707964f, 1.f);
    if (System::Math::Abs(vec.X) < 0.5f)
    {
        vec.X = 0.f;
    }
    else
    {
        vec.X = (float)System::Math::Sign(vec.X);
    }
    if (System::Math::Abs(vec.Y) < 0.5f)
    {
        vec.Y = 0.f;
    }
    else
    {
        vec.Y = (float)System::Math::Sign(vec.Y);
    }
    return vec;
}

Microsoft::Xna::Framework::Vector2 Calc::EightWayNormal(Microsoft::Xna::Framework::Vector2 vec)
{
    if (vec == Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        return Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    vec = Calc::AngleToVector((float)System::Math::Floor((double)((Calc::Angle(vec) + 0.3926991f) / 0.7853982f)) * 0.7853982f, 1.f);
    if (System::Math::Abs(vec.X) < 0.5f)
    {
        vec.X = 0.f;
    }
    else if (System::Math::Abs(vec.Y) < 0.5f)
    {
        vec.Y = 0.f;
    }
    return vec;
}

Microsoft::Xna::Framework::Vector2 Calc::SnappedNormal(Microsoft::Xna::Framework::Vector2 vec, float slices)
{
    float num = 6.2831855f / slices;
    return Calc::AngleToVector((float)System::Math::Floor((double)((Calc::Angle(vec) + num / 2.f) / num)) * num, 1.f);
}

Microsoft::Xna::Framework::Vector2 Calc::Snapped(Microsoft::Xna::Framework::Vector2 vec, float slices)
{
    float num = 6.2831855f / slices;
    return Calc::AngleToVector((float)System::Math::Floor((double)((Calc::Angle(vec) + num / 2.f) / num)) * num, vec.Length());
}

Microsoft::Xna::Framework::Vector2 Calc::XComp(Microsoft::Xna::Framework::Vector2 vec)
{
    return Microsoft::Xna::Framework::Vector2::get_UnitX() * vec.X;
}

Microsoft::Xna::Framework::Vector2 Calc::YComp(Microsoft::Xna::Framework::Vector2 vec)
{
    return Microsoft::Xna::Framework::Vector2::get_UnitY() * vec.Y;
}

System::ArrayPtr<Microsoft::Xna::Framework::Vector2> Calc::ParseVector2List(System::String list, char16_t seperator /* = u'|'*/)
{
    System::ArrayPtr<System::String> array = list.Split(System::MakeArray<char16_t>({seperator}));
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array2 = System::MakeArray<Microsoft::Xna::Framework::Vector2>(array->get_Length());
    for (int32_t i = 0; i < array->get_Length(); i++)
    {
        System::ArrayPtr<System::String> array3 = array[i].Split(System::MakeArray<char16_t>({u','}));
        array2[i] = Microsoft::Xna::Framework::Vector2((float)System::Convert::ToInt32(array3[0]), (float)System::Convert::ToInt32(array3[1]));
    }
    return array2;
}

Microsoft::Xna::Framework::Vector2 Calc::Rotate(Microsoft::Xna::Framework::Vector2 vec, float angleRadians)
{
    return Calc::AngleToVector(Calc::Angle(vec) + angleRadians, vec.Length());
}

Microsoft::Xna::Framework::Vector2 Calc::RotateTowards(Microsoft::Xna::Framework::Vector2 vec, float targetAngleRadians, float maxMoveRadians)
{
    return Calc::AngleToVector(Calc::AngleApproach(Calc::Angle(vec), targetAngleRadians, maxMoveRadians), vec.Length());
}

Microsoft::Xna::Framework::Vector3 Calc::RotateTowards(Microsoft::Xna::Framework::Vector3 from, Microsoft::Xna::Framework::Vector3 target, float maxRotationRadians)
{
    Microsoft::Xna::Framework::Vector3 vector = Microsoft::Xna::Framework::Vector3::Cross(from, target);
    float num = from.Length();
    float num2 = target.Length();
    float w = (float)System::Math::Sqrt((double)(num * num * (num2 * num2))) + Microsoft::Xna::Framework::Vector3::Dot(from, target);
    Microsoft::Xna::Framework::Quaternion quaternion(vector.X, vector.Y, vector.Z, w);
    if (quaternion.Length() <= maxRotationRadians)
    {
        return target;
    }
    quaternion.Normalize();
    quaternion *= maxRotationRadians;
    return Microsoft::Xna::Framework::Vector3::Transform(from, quaternion);
}

Microsoft::Xna::Framework::Vector2 Calc::XZ(Microsoft::Xna::Framework::Vector3 vector)
{
    return Microsoft::Xna::Framework::Vector2(vector.X, vector.Z);
}

Microsoft::Xna::Framework::Vector3 Calc::Approach(Microsoft::Xna::Framework::Vector3 v, Microsoft::Xna::Framework::Vector3 target, float amount)
{
    if (amount > (target - v).Length())
    {
        return target;
    }
    return v + Calc::SafeNormalize((target - v)) * amount;
}

Microsoft::Xna::Framework::Vector3 Calc::SafeNormalize(Microsoft::Xna::Framework::Vector3 v)
{
    float num = v.Length();
    if (num > 0.f)
    {
        return v / num;
    }
    return Microsoft::Xna::Framework::Vector3::get_Zero();
}

System::ArrayPtr<std::vector<int32_t>> Calc::ReadCSVIntGrid(System::String csv, int32_t width, int32_t height)
{
    System::ArrayPtr<std::vector<int32_t>> array = System::MakeArray<std::vector<int32_t>>(width);
    RESIZE_MARRAY_INIT(i1, array->data(), height, 0)
    RESIZE_MARRAY_END()
    
    for (int32_t i = 0; i < width; i++)
    {
        for (int32_t j = 0; j < height; j++)
        {
            array[i][j] = -1;
        }
    }
    System::ArrayPtr<System::String> array2 = csv.Split(System::MakeArray<char16_t>({u'\n'}));
    int32_t num = 0;
    while (num < height && num < array2->get_Length())
    {
        System::ArrayPtr<System::String> array3 = array2[num].Split(System::MakeArray<char16_t>({u','}), System::StringSplitOptions::RemoveEmptyEntries);
        int32_t num2 = 0;
        while (num2 < width && num2 < array3->get_Length())
        {
            array[num2][num] = System::Convert::ToInt32(array3[num2]);
            num2++;
        }
        num++;
    }
    return array;
}

System::ArrayPtr<int32_t> Calc::ReadCSVInt(System::String csv)
{
    if (csv == u"")
    {
        return System::MakeArray<int32_t>(0, 0);
    }
    System::ArrayPtr<System::String> array = csv.Split(System::MakeArray<char16_t>({u','}));
    System::ArrayPtr<int32_t> array2 = System::MakeArray<int32_t>(array->get_Length(), 0);
    for (int32_t i = 0; i < array->get_Length(); i++)
    {
        array2[i] = System::Convert::ToInt32(array[i].Trim());
    }
    return array2;
}

System::ArrayPtr<int32_t> Calc::ReadCSVIntWithTricks(System::String csv)
{
    if (csv == u"")
    {
        return System::MakeArray<int32_t>(0, 0);
    }
    System::ArrayPtr<System::String> array = csv.Split(System::MakeArray<char16_t>({u','}));
    System::SharedPtr<System::Collections::Generic::List<int32_t>> list = System::MakeObject<System::Collections::Generic::List<int32_t>>();
    
    {
        for (System::String text : array)
        {
            if (text.IndexOf(u'-') != -1)
            {
                System::ArrayPtr<System::String> array3 = text.Split(System::MakeArray<char16_t>({u'-'}));
                int32_t num = System::Convert::ToInt32(array3[0]);
                int32_t num2 = System::Convert::ToInt32(array3[1]);
                for (int32_t num3 = num; num3 != num2; num3 += System::Math::Sign(num2 - num))
                {
                    list->Add(num3);
                }
                list->Add(num2);
            }
            else if (text.IndexOf(u'*') != -1)
            {
                System::ArrayPtr<System::String> array4 = text.Split(System::MakeArray<char16_t>({u'*'}));
                int32_t item = System::Convert::ToInt32(array4[0]);
                int32_t num4 = System::Convert::ToInt32(array4[1]);
                for (int32_t j = 0; j < num4; j++)
                {
                    list->Add(item);
                }
            }
            else
            {
                list->Add(System::Convert::ToInt32(text));
            }
        }
        
    }
    return list->ToArray();
}

System::ArrayPtr<System::String> Calc::ReadCSV(System::String csv)
{
    if (csv == u"")
    {
        return System::MakeArray<System::String>(0);
    }
    System::ArrayPtr<System::String> array = csv.Split(System::MakeArray<char16_t>({u','}));
    for (int32_t i = 0; i < array->get_Length(); i++)
    {
        array[i] = array[i].Trim();
    }
    return array;
}

System::String Calc::IntGridToCSV(System::ArrayPtr<std::vector<int32_t>> data)
{
    System::SharedPtr<System::Text::StringBuilder> stringBuilder = System::MakeObject<System::Text::StringBuilder>();
    System::SharedPtr<System::Collections::Generic::List<int32_t>> list = System::MakeObject<System::Collections::Generic::List<int32_t>>();
    int32_t num = 0;
    for (int32_t i = 0; i < data->GetLength(1); i++)
    {
        int32_t num2 = 0;
        for (int32_t j = 0; j < data->GetLength(0); j++)
        {
            if (data[j][i] == -1)
            {
                num2++;
            }
            else
            {
                for (int32_t k = 0; k < num; k++)
                {
                    stringBuilder->Append(u'\n');
                }
                for (int32_t l = 0; l < num2; l++)
                {
                    list->Add(-1);
                }
                num = (num2 = 0);
                list->Add(data[j][i]);
            }
        }
        if (list->get_Count() > 0)
        {
            stringBuilder->Append(System::String::Join<int32_t>(u",", list));
            list->Clear();
        }
        num++;
    }
    return stringBuilder->ToString();
}

System::ArrayPtr<std::vector<bool>> Calc::GetBitData(System::String data, char16_t rowSep /* = u'\n'*/)
{
    int32_t num = 0;
    for (int32_t i = 0; i < data.get_Length(); i++)
    {
        if (data[i] == u'1' || data[i] == u'0')
        {
            num++;
        }
        else if (data[i] == rowSep)
        {
            break;
        }
    }
    int32_t num2 = data.LINQ_Count(static_cast<System::Func<char16_t, bool>>(static_cast<std::function<bool(char16_t c)>>([](char16_t c) -> bool
    {
        return c == u'\n';
    }))) + 1;
    System::ArrayPtr<std::vector<bool>> array = System::MakeArray<std::vector<bool>>(num);
    RESIZE_MARRAY_INIT(i1, array->data(), num2, false)
    RESIZE_MARRAY_END()
    
    int32_t num3 = 0;
    int32_t num4 = 0;
    
    {
        const System::String& str_ = data;
        for (int i_ = 0; i_ < str_.get_Length(); ++i_)
        {
            char16_t c2 = str_[i_];
            
            if (c2 != u'\n')
            {
                if (c2 != u'0')
                {
                    if (c2 == u'1')
                    {
                        array[num3][num4] = true;
                        num3++;
                    }
                }
                else
                {
                    array[num3][num4] = false;
                    num3++;
                }
            }
            else
            {
                num3 = 0;
                num4++;
            }
        }}
    return array;
}

void Calc::CombineBitData(System::ArrayPtr<std::vector<bool>> combineInto, System::String data, char16_t rowSep /* = u'\n'*/)
{
    int32_t num = 0;
    int32_t num2 = 0;
    
    {
        const System::String& str_ = data;
        for (int i_ = 0; i_ < str_.get_Length(); ++i_)
        {
            char16_t c = str_[i_];
            
            if (c != u'\n')
            {
                if (c != u'0')
                {
                    if (c == u'1')
                    {
                        combineInto[num][num2] = true;
                        num++;
                    }
                }
                else
                {
                    num++;
                }
            }
            else
            {
                num = 0;
                num2++;
            }
        }}
}

void Calc::CombineBitData(System::ArrayPtr<std::vector<bool>> combineInto, System::ArrayPtr<std::vector<bool>> data)
{
    for (int32_t i = 0; i < combineInto->GetLength(0); i++)
    {
        for (int32_t j = 0; j < combineInto->GetLength(1); j++)
        {
            if (data[i][j])
            {
                combineInto[i][j] = true;
            }
        }
    }
}

System::ArrayPtr<int32_t> Calc::ConvertStringArrayToIntArray(System::ArrayPtr<System::String> strings)
{
    System::ArrayPtr<int32_t> array = System::MakeArray<int32_t>(strings->get_Length(), 0);
    for (int32_t i = 0; i < strings->get_Length(); i++)
    {
        array[i] = System::Convert::ToInt32(strings[i]);
    }
    return array;
}

System::ArrayPtr<float> Calc::ConvertStringArrayToFloatArray(System::ArrayPtr<System::String> strings)
{
    System::ArrayPtr<float> array = System::MakeArray<float>(strings->get_Length(), 0.0f);
    for (int32_t i = 0; i < strings->get_Length(); i++)
    {
        array[i] = System::Convert::ToSingle(strings[i], System::Globalization::CultureInfo::get_InvariantCulture());
    }
    return array;
}

bool Calc::FileExists(System::String filename)
{
    return System::IO::File::Exists(filename);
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
System::SharedPtr<System::Xml::XmlDocument> Calc::LoadContentXML(System::String filename)
{
    System::SharedPtr<System::Xml::XmlDocument> xmlDocument = System::MakeObject<System::Xml::XmlDocument>();
    {
        System::SharedPtr<System::IO::Stream> stream = Microsoft::Xna::Framework::TitleContainer::OpenStream(System::IO::Path::Combine(Engine::get_Instance()->get_Content()->get_RootDirectory(), filename));
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ stream});
        // ------------------------------------------
        
        try
        {
            xmlDocument->Load(stream);
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return xmlDocument;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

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
System::SharedPtr<System::Xml::XmlDocument> Calc::LoadXML(System::String filename)
{
    System::SharedPtr<System::Xml::XmlDocument> xmlDocument = System::MakeObject<System::Xml::XmlDocument>();
    {
        System::SharedPtr<System::IO::FileStream> fileStream = System::IO::File::OpenRead(filename);
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ fileStream});
        // ------------------------------------------
        
        try
        {
            xmlDocument->Load(fileStream);
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return xmlDocument;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

bool Calc::ContentXMLExists(System::String filename)
{
    return System::IO::File::Exists(System::IO::Path::Combine(Engine::get_ContentDirectory(), filename));
}

bool Calc::XMLExists(System::String filename)
{
    return System::IO::File::Exists(filename);
}

bool Calc::HasAttr(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName)
{
    return xml->get_Attributes()->idx_get(attributeName) != nullptr;
}

System::String Calc::Attr(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName)
{
    return xml->get_Attributes()->idx_get(attributeName)->get_InnerText();
}

System::String Calc::Attr(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, System::String defaultValue)
{
    if (!Calc::HasAttr(xml, attributeName))
    {
        return defaultValue;
    }
    return xml->get_Attributes()->idx_get(attributeName)->get_InnerText();
}

int32_t Calc::AttrInt(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName)
{
    return System::Convert::ToInt32(xml->get_Attributes()->idx_get(attributeName)->get_InnerText());
}

int32_t Calc::AttrInt(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, int32_t defaultValue)
{
    if (!Calc::HasAttr(xml, attributeName))
    {
        return defaultValue;
    }
    return System::Convert::ToInt32(xml->get_Attributes()->idx_get(attributeName)->get_InnerText());
}

float Calc::AttrFloat(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName)
{
    return System::Convert::ToSingle(xml->get_Attributes()->idx_get(attributeName)->get_InnerText(), System::Globalization::CultureInfo::get_InvariantCulture());
}

float Calc::AttrFloat(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, float defaultValue)
{
    if (!Calc::HasAttr(xml, attributeName))
    {
        return defaultValue;
    }
    return System::Convert::ToSingle(xml->get_Attributes()->idx_get(attributeName)->get_InnerText(), System::Globalization::CultureInfo::get_InvariantCulture());
}

Microsoft::Xna::Framework::Vector3 Calc::AttrVector3(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName)
{
    System::ArrayPtr<System::String> array = Calc::Attr(xml, attributeName).Split(System::MakeArray<char16_t>({u','}));
    float x = System::Single::Parse(array[0].Trim(), System::Globalization::CultureInfo::get_InvariantCulture());
    float y = System::Single::Parse(array[1].Trim(), System::Globalization::CultureInfo::get_InvariantCulture());
    float z = System::Single::Parse(array[2].Trim(), System::Globalization::CultureInfo::get_InvariantCulture());
    return Microsoft::Xna::Framework::Vector3(x, y, z);
}

Microsoft::Xna::Framework::Vector2 Calc::AttrVector2(System::SharedPtr<System::Xml::XmlElement> xml, System::String xAttributeName, System::String yAttributeName)
{
    return Microsoft::Xna::Framework::Vector2(Calc::AttrFloat(xml, xAttributeName), Calc::AttrFloat(xml, yAttributeName));
}

Microsoft::Xna::Framework::Vector2 Calc::AttrVector2(System::SharedPtr<System::Xml::XmlElement> xml, System::String xAttributeName, System::String yAttributeName, Microsoft::Xna::Framework::Vector2 defaultValue)
{
    return Microsoft::Xna::Framework::Vector2(Calc::AttrFloat(xml, xAttributeName, defaultValue.X), Calc::AttrFloat(xml, yAttributeName, defaultValue.Y));
}

bool Calc::AttrBool(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName)
{
    return System::Convert::ToBoolean(xml->get_Attributes()->idx_get(attributeName)->get_InnerText());
}

bool Calc::AttrBool(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, bool defaultValue)
{
    if (!Calc::HasAttr(xml, attributeName))
    {
        return defaultValue;
    }
    return Calc::AttrBool(xml, attributeName);
}

char16_t Calc::AttrChar(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName)
{
    return System::Convert::ToChar(xml->get_Attributes()->idx_get(attributeName)->get_InnerText());
}

char16_t Calc::AttrChar(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, char16_t defaultValue)
{
    if (!Calc::HasAttr(xml, attributeName))
    {
        return defaultValue;
    }
    return Calc::AttrChar(xml, attributeName);
}

Microsoft::Xna::Framework::Color Calc::AttrHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName)
{
    return Calc::HexToColor(Calc::Attr(xml, attributeName));
}

Microsoft::Xna::Framework::Color Calc::AttrHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, Microsoft::Xna::Framework::Color defaultValue)
{
    if (!Calc::HasAttr(xml, attributeName))
    {
        return defaultValue;
    }
    return Calc::AttrHexColor(xml, attributeName);
}

Microsoft::Xna::Framework::Color Calc::AttrHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, System::String defaultValue)
{
    if (!Calc::HasAttr(xml, attributeName))
    {
        return Calc::HexToColor(defaultValue);
    }
    return Calc::AttrHexColor(xml, attributeName);
}

Microsoft::Xna::Framework::Vector2 Calc::Position(System::SharedPtr<System::Xml::XmlElement> xml)
{
    return Microsoft::Xna::Framework::Vector2(Calc::AttrFloat(xml, u"x"), Calc::AttrFloat(xml, u"y"));
}

Microsoft::Xna::Framework::Vector2 Calc::Position(System::SharedPtr<System::Xml::XmlElement> xml, Microsoft::Xna::Framework::Vector2 defaultPosition)
{
    return Microsoft::Xna::Framework::Vector2(Calc::AttrFloat(xml, u"x", defaultPosition.X), Calc::AttrFloat(xml, u"y", defaultPosition.Y));
}

int32_t Calc::X(System::SharedPtr<System::Xml::XmlElement> xml)
{
    return Calc::AttrInt(xml, u"x");
}

int32_t Calc::X(System::SharedPtr<System::Xml::XmlElement> xml, int32_t defaultX)
{
    return Calc::AttrInt(xml, u"x", defaultX);
}

int32_t Calc::Y(System::SharedPtr<System::Xml::XmlElement> xml)
{
    return Calc::AttrInt(xml, u"y");
}

int32_t Calc::Y(System::SharedPtr<System::Xml::XmlElement> xml, int32_t defaultY)
{
    return Calc::AttrInt(xml, u"y", defaultY);
}

int32_t Calc::Width(System::SharedPtr<System::Xml::XmlElement> xml)
{
    return Calc::AttrInt(xml, u"width");
}

int32_t Calc::Width(System::SharedPtr<System::Xml::XmlElement> xml, int32_t defaultWidth)
{
    return Calc::AttrInt(xml, u"width", defaultWidth);
}

int32_t Calc::Height(System::SharedPtr<System::Xml::XmlElement> xml)
{
    return Calc::AttrInt(xml, u"height");
}

int32_t Calc::Height(System::SharedPtr<System::Xml::XmlElement> xml, int32_t defaultHeight)
{
    return Calc::AttrInt(xml, u"height", defaultHeight);
}

Microsoft::Xna::Framework::Rectangle Calc::Rect(System::SharedPtr<System::Xml::XmlElement> xml)
{
    return Microsoft::Xna::Framework::Rectangle(Calc::X(xml), Calc::Y(xml), Calc::Width(xml), Calc::Height(xml));
}

int32_t Calc::ID(System::SharedPtr<System::Xml::XmlElement> xml)
{
    return Calc::AttrInt(xml, u"id");
}

int32_t Calc::InnerInt(System::SharedPtr<System::Xml::XmlElement> xml)
{
    return System::Convert::ToInt32(xml->get_InnerText());
}

float Calc::InnerFloat(System::SharedPtr<System::Xml::XmlElement> xml)
{
    return System::Convert::ToSingle(xml->get_InnerText(), System::Globalization::CultureInfo::get_InvariantCulture());
}

bool Calc::InnerBool(System::SharedPtr<System::Xml::XmlElement> xml)
{
    return System::Convert::ToBoolean(xml->get_InnerText());
}

Microsoft::Xna::Framework::Color Calc::InnerHexColor(System::SharedPtr<System::Xml::XmlElement> xml)
{
    return Calc::HexToColor(xml->get_InnerText());
}

bool Calc::HasChild(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName)
{
    return xml->idx_get(childName) != nullptr;
}

System::String Calc::ChildText(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName)
{
    return xml->idx_get(childName)->get_InnerText();
}

System::String Calc::ChildText(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, System::String defaultValue)
{
    if (Calc::HasChild(xml, childName))
    {
        return xml->idx_get(childName)->get_InnerText();
    }
    return defaultValue;
}

int32_t Calc::ChildInt(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName)
{
    return Calc::InnerInt(xml->idx_get(childName));
}

int32_t Calc::ChildInt(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, int32_t defaultValue)
{
    if (Calc::HasChild(xml, childName))
    {
        return Calc::InnerInt(xml->idx_get(childName));
    }
    return defaultValue;
}

float Calc::ChildFloat(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName)
{
    return Calc::InnerFloat(xml->idx_get(childName));
}

float Calc::ChildFloat(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, float defaultValue)
{
    if (Calc::HasChild(xml, childName))
    {
        return Calc::InnerFloat(xml->idx_get(childName));
    }
    return defaultValue;
}

bool Calc::ChildBool(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName)
{
    return Calc::InnerBool(xml->idx_get(childName));
}

bool Calc::ChildBool(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, bool defaultValue)
{
    if (Calc::HasChild(xml, childName))
    {
        return Calc::InnerBool(xml->idx_get(childName));
    }
    return defaultValue;
}

Microsoft::Xna::Framework::Color Calc::ChildHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName)
{
    return Calc::HexToColor(xml->idx_get(childName)->get_InnerText());
}

Microsoft::Xna::Framework::Color Calc::ChildHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, Microsoft::Xna::Framework::Color defaultValue)
{
    if (Calc::HasChild(xml, childName))
    {
        return Calc::HexToColor(xml->idx_get(childName)->get_InnerText());
    }
    return defaultValue;
}

Microsoft::Xna::Framework::Color Calc::ChildHexColor(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, System::String defaultValue)
{
    if (Calc::HasChild(xml, childName))
    {
        return Calc::HexToColor(xml->idx_get(childName)->get_InnerText());
    }
    return Calc::HexToColor(defaultValue);
}

Microsoft::Xna::Framework::Vector2 Calc::ChildPosition(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName)
{
    return Calc::Position(xml->idx_get(childName));
}

Microsoft::Xna::Framework::Vector2 Calc::ChildPosition(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, Microsoft::Xna::Framework::Vector2 defaultValue)
{
    if (Calc::HasChild(xml, childName))
    {
        return Calc::Position(xml->idx_get(childName), defaultValue);
    }
    return defaultValue;
}

Microsoft::Xna::Framework::Vector2 Calc::FirstNode(System::SharedPtr<System::Xml::XmlElement> xml)
{
    if (xml->idx_get(u"node") == nullptr)
    {
        return Microsoft::Xna::Framework::Vector2::get_Zero();
    }
    return Microsoft::Xna::Framework::Vector2((float)((int32_t)Calc::AttrFloat(xml->idx_get(u"node"), u"x")), (float)((int32_t)Calc::AttrFloat(xml->idx_get(u"node"), u"y")));
}

System::Nullable<Microsoft::Xna::Framework::Vector2> Calc::FirstNodeNullable(System::SharedPtr<System::Xml::XmlElement> xml)
{
    if (xml->idx_get(u"node") == nullptr)
    {
        return nullptr;
    }
    return System::Nullable<Microsoft::Xna::Framework::Vector2>(Microsoft::Xna::Framework::Vector2((float)((int32_t)Calc::AttrFloat(xml->idx_get(u"node"), u"x")), (float)((int32_t)Calc::AttrFloat(xml->idx_get(u"node"), u"y"))));
}

System::Nullable<Microsoft::Xna::Framework::Vector2> Calc::FirstNodeNullable(System::SharedPtr<System::Xml::XmlElement> xml, Microsoft::Xna::Framework::Vector2 offset)
{
    if (xml->idx_get(u"node") == nullptr)
    {
        return nullptr;
    }
    return System::Nullable<Microsoft::Xna::Framework::Vector2>(Microsoft::Xna::Framework::Vector2((float)((int32_t)Calc::AttrFloat(xml->idx_get(u"node"), u"x")), (float)((int32_t)Calc::AttrFloat(xml->idx_get(u"node"), u"y"))) + offset);
}

System::ArrayPtr<Microsoft::Xna::Framework::Vector2> Calc::Nodes(System::SharedPtr<System::Xml::XmlElement> xml, bool includePosition /* = false*/)
{
    System::SharedPtr<System::Xml::XmlNodeList> elementsByTagName = xml->GetElementsByTagName(u"node");
    if (elementsByTagName != nullptr)
    {
        System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array;
        if (includePosition)
        {
            array = System::MakeArray<Microsoft::Xna::Framework::Vector2>(elementsByTagName->get_Count() + 1);
            array[0] = Calc::Position(xml);
            for (int32_t i = 0; i < elementsByTagName->get_Count(); i++)
            {
                array[i + 1] = Microsoft::Xna::Framework::Vector2((float)System::Convert::ToInt32(elementsByTagName->idx_get(i)->get_Attributes()->idx_get(u"x")->get_InnerText()), (float)System::Convert::ToInt32(elementsByTagName->idx_get(i)->get_Attributes()->idx_get(u"y")->get_InnerText()));
            }
        }
        else
        {
            array = System::MakeArray<Microsoft::Xna::Framework::Vector2>(elementsByTagName->get_Count());
            for (int32_t j = 0; j < elementsByTagName->get_Count(); j++)
            {
                array[j] = Microsoft::Xna::Framework::Vector2((float)System::Convert::ToInt32(elementsByTagName->idx_get(j)->get_Attributes()->idx_get(u"x")->get_InnerText()), (float)System::Convert::ToInt32(elementsByTagName->idx_get(j)->get_Attributes()->idx_get(u"y")->get_InnerText()));
            }
        }
        return array;
    }
    if (!includePosition)
    {
        return System::MakeArray<Microsoft::Xna::Framework::Vector2>(0);
    }
    return System::MakeArray<Microsoft::Xna::Framework::Vector2>({Calc::Position(xml)});
}

System::ArrayPtr<Microsoft::Xna::Framework::Vector2> Calc::Nodes(System::SharedPtr<System::Xml::XmlElement> xml, Microsoft::Xna::Framework::Vector2 offset, bool includePosition /* = false*/)
{
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array = Calc::Nodes(xml, includePosition);
    for (int32_t i = 0; i < array->get_Length(); i++)
    {
        array[i] += offset;
    }
    return array;
}

Microsoft::Xna::Framework::Vector2 Calc::GetNode(System::SharedPtr<System::Xml::XmlElement> xml, int32_t nodeNum)
{
    return Calc::Nodes(xml, false)->idx_get(nodeNum);
}

System::Nullable<Microsoft::Xna::Framework::Vector2> Calc::GetNodeNullable(System::SharedPtr<System::Xml::XmlElement> xml, int32_t nodeNum)
{
    if (Calc::Nodes(xml, false)->get_Length() > nodeNum)
    {
        return System::Nullable<Microsoft::Xna::Framework::Vector2>(Calc::Nodes(xml, false)->idx_get(nodeNum));
    }
    return nullptr;
}

void Calc::SetAttr(System::SharedPtr<System::Xml::XmlElement> xml, System::String attributeName, System::SharedPtr<System::Object> setTo)
{
    System::SharedPtr<System::Xml::XmlAttribute> xmlAttribute;
    if (Calc::HasAttr(xml, attributeName))
    {
        xmlAttribute = xml->get_Attributes()->idx_get(attributeName);
    }
    else
    {
        xmlAttribute = xml->get_OwnerDocument()->CreateAttribute(attributeName);
        xml->get_Attributes()->Append(xmlAttribute);
    }
    xmlAttribute->set_Value(System::ObjectExt::ToString(setTo));
}

void Calc::SetChild(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName, System::SharedPtr<System::Object> setTo)
{
    System::SharedPtr<System::Xml::XmlElement> xmlElement;
    if (Calc::HasChild(xml, childName))
    {
        xmlElement = xml->idx_get(childName);
    }
    else
    {
        xmlElement = xml->get_OwnerDocument()->CreateElement(nullptr, childName, xml->get_NamespaceURI());
        xml->AppendChild(xmlElement);
    }
    xmlElement->set_InnerText(System::ObjectExt::ToString(setTo));
}

System::SharedPtr<System::Xml::XmlElement> Calc::CreateChild(System::SharedPtr<System::Xml::XmlDocument> doc, System::String childName)
{
    System::SharedPtr<System::Xml::XmlElement> xmlElement = doc->CreateElement(nullptr, childName, doc->get_NamespaceURI());
    doc->AppendChild(xmlElement);
    return xmlElement;
}

System::SharedPtr<System::Xml::XmlElement> Calc::CreateChild(System::SharedPtr<System::Xml::XmlElement> xml, System::String childName)
{
    System::SharedPtr<System::Xml::XmlElement> xmlElement = xml->get_OwnerDocument()->CreateElement(nullptr, childName, xml->get_NamespaceURI());
    xml->AppendChild(xmlElement);
    return xmlElement;
}

int32_t Calc::SortLeftToRight(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b)
{
    return (int32_t)((a->get_X() - b->get_X()) * 100.f);
}

int32_t Calc::SortRightToLeft(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b)
{
    return (int32_t)((b->get_X() - a->get_X()) * 100.f);
}

int32_t Calc::SortTopToBottom(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b)
{
    return (int32_t)((a->get_Y() - b->get_Y()) * 100.f);
}

int32_t Calc::SortBottomToTop(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b)
{
    return (int32_t)((b->get_Y() - a->get_Y()) * 100.f);
}

int32_t Calc::SortByDepth(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b)
{
    return a->get_Depth() - b->get_Depth();
}

int32_t Calc::SortByDepthReversed(System::SharedPtr<Entity> a, System::SharedPtr<Entity> b)
{
    return b->get_Depth() - a->get_Depth();
}

void Calc::Log()
{
}

void Calc::TimeLog()
{
}

void Calc::Log(const System::ArrayPtr<System::SharedPtr<System::Object>>& obj)
{
    for (System::SharedPtr<System::Object> obj2 : obj)
    {
    }
    
}

void Calc::TimeLog(System::SharedPtr<System::Object> obj)
{
}

void Calc::Dissect(System::SharedPtr<System::Object> obj)
{
    for (System::SharedPtr<System::Reflection::FieldInfo> fieldInfo : System::ObjectExt::GetType(obj).GetFields())
    {
    }
    
}

void Calc::StartTimer()
{
    Calc::stopwatch = System::MakeObject<System::Diagnostics::Stopwatch>();
    Calc::stopwatch->Start();
}

void Calc::EndTimer()
{
    if (Calc::stopwatch != nullptr)
    {
        Calc::stopwatch->Stop();
        System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"Timer: "), System::ExplicitCast<System::Object>(Calc::stopwatch->get_ElapsedTicks()), System::ExplicitCast<System::Object>(u" ticks, or "), System::ExplicitCast<System::Object>(System::Convert::ToString(System::TimeSpan::FromTicks(Calc::stopwatch->get_ElapsedTicks()).get_TotalSeconds(), u"00.0000000")), System::ExplicitCast<System::Object>(u" seconds")}));
        Calc::stopwatch.reset();
    }
}

System::String Calc::ConvertPath(System::String path)
{
    return path.Replace(u'/', System::IO::Path::DirectorySeparatorChar).Replace(u'\\', System::IO::Path::DirectorySeparatorChar);
}

System::String Calc::ReadNullTerminatedString(System::SharedPtr<System::IO::BinaryReader> stream)
{
    System::String text = u"";
    char16_t c;
    while ((c = stream->ReadChar()) != u'\0')
    {
        text += System::Convert::ToString(c);
    }
    return text;
}

System::SharedPtr<System::Collections::IEnumerator> Calc::Do(const System::ArrayPtr<System::SharedPtr<System::Collections::IEnumerator>>& numerators)
{
    if (numerators->get_Length() == 0)
    {
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    if (numerators->get_Length() == 1)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return numerators [0];
        
    }
    else
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Coroutine>>> routines = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Coroutine>>>();
        
        {
            for (System::SharedPtr<System::Collections::IEnumerator> functionCall : numerators)
            {
                routines->Add(System::MakeObject<Coroutine>(functionCall, true));
            }
            
        }
        for (; ; )
        {
            bool flag = false;
            
            {
                auto coroutine_enumerator = (routines)->GetEnumerator();
                while (coroutine_enumerator->MoveNext())
                {
                    auto&& coroutine = coroutine_enumerator->get_Current();
                    
                    coroutine->Update();
                    if (!coroutine->get_Finished())
                    {
                        flag = true;
                    }
                }
            }
            if (!flag)
            {
                break;
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        routines.reset();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Microsoft::Xna::Framework::Rectangle Calc::ClampTo(Microsoft::Xna::Framework::Rectangle rect, Microsoft::Xna::Framework::Rectangle clamp)
{
    if (rect.X < clamp.X)
    {
        rect.Width -= clamp.X - rect.X;
        rect.X = clamp.X;
    }
    if (rect.Y < clamp.Y)
    {
        rect.Height -= clamp.Y - rect.Y;
        rect.Y = clamp.Y;
    }
    if (rect.get_Right() > clamp.get_Right())
    {
        rect.Width = clamp.get_Right() - rect.X;
    }
    if (rect.get_Bottom() > clamp.get_Bottom())
    {
        rect.Height = clamp.get_Bottom() - rect.Y;
    }
    return rect;
}

Calc::__StaticConstructor__::__StaticConstructor__()
{
    Random = System::MakeObject<System::Random>();
    randomStack = System::MakeObject<System::Collections::Generic::Stack<System::SharedPtr<System::Random>>>();
    shakeVectorOffsets = System::MakeArray<int32_t>({-1, -1, 0, 1, 1});
}

} // namespace Monocle
