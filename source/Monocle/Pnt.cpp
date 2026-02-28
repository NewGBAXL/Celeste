#include "Monocle/Pnt.h"

#include <system/string_extra.h>
#include <system/object_ext.h>
#include <system/array.h>

namespace Monocle {

RTTI_INFO_IMPL_HASH(1751094877u, ::Monocle::Pnt, ThisTypeBaseTypesInfo);

Pnt Pnt::Zero = Pnt(0, 0);
Pnt Pnt::UnitX = Pnt(1, 0);
Pnt Pnt::UnitY = Pnt(0, 1);
Pnt Pnt::One = Pnt(1, 1);

Pnt::Pnt(int32_t x, int32_t y) : X(0), Y(0)
{
    (*this).X = x;
    (*this).Y = y;
}

bool operator ==(Pnt a, Pnt b)
{
    return a.X == b.X && a.Y == b.Y;
}

bool operator !=(Pnt a, Pnt b)
{
    return a.X != b.X || a.Y != b.Y;
}

Pnt operator +(Pnt a, Pnt b)
{
    return Pnt(a.X + b.X, a.Y + b.Y);
}

Pnt operator -(Pnt a, Pnt b)
{
    return Pnt(a.X - b.X, a.Y - b.Y);
}

Pnt operator *(Pnt a, Pnt b)
{
    return Pnt(a.X * b.X, a.Y * b.Y);
}

Pnt operator /(Pnt a, Pnt b)
{
    return Pnt(a.X / b.X, a.Y / b.Y);
}

Pnt operator %(Pnt a, Pnt b)
{
    return Pnt(a.X % b.X, a.Y % b.Y);
}

bool operator ==(Pnt a, int32_t b)
{
    return a.X == b && a.Y == b;
}

bool operator !=(Pnt a, int32_t b)
{
    return a.X != b || a.Y != b;
}

Pnt operator +(Pnt a, int32_t b)
{
    return Pnt(a.X + b, a.Y + b);
}

Pnt operator -(Pnt a, int32_t b)
{
    return Pnt(a.X - b, a.Y - b);
}

Pnt operator *(Pnt a, int32_t b)
{
    return Pnt(a.X * b, a.Y * b);
}

Pnt operator /(Pnt a, int32_t b)
{
    return Pnt(a.X / b, a.Y / b);
}

Pnt operator %(Pnt a, int32_t b)
{
    return Pnt(a.X % b, a.Y % b);
}

bool Pnt::Equals(System::SharedPtr<System::Object> obj)
{
    return false;
}

int32_t Pnt::GetHashCode() const
{
    return (*this).X * 10000 + (*this).Y;
}

System::String Pnt::ToString_NonConst()
{
    return System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"{ X: "), System::ExplicitCast<System::Object>((*this).X), System::ExplicitCast<System::Object>(u", Y: "), System::ExplicitCast<System::Object>((*this).Y), System::ExplicitCast<System::Object>(u" }")}));
}

Pnt::Pnt() : X(0), Y(0)
{
}

System::String Pnt::ToString() const
{
    using Type = typename std::remove_const<typename std::remove_reference<decltype(*this)>::type>::type;
    using TypePtr = typename std::add_pointer<Type>::type;
    return const_cast<TypePtr>(this)->ToString_NonConst();
}

} // namespace Monocle
