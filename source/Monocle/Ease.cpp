#include "Monocle/Ease.h"

#include <system/object.h>
#include <system/math.h>
#include <system/details/lambda_capture_holder.h>
#include <functional>

namespace Monocle {

Ease::Easer Ease::Linear = static_cast<std::function<float(float t)>>([](float t) -> float
{
    return t;
});
Ease::Easer Ease::SineIn;
Ease::Easer Ease::SineOut;
Ease::Easer Ease::SineInOut;
Ease::Easer Ease::QuadIn = static_cast<std::function<float(float t)>>([](float t) -> float
{
    return t * t;
});
Ease::Easer Ease::QuadOut;
Ease::Easer Ease::QuadInOut;
Ease::Easer Ease::CubeIn = static_cast<std::function<float(float t)>>([](float t) -> float
{
    return t * t * t;
});
Ease::Easer Ease::CubeOut;
Ease::Easer Ease::CubeInOut;
Ease::Easer Ease::QuintIn = static_cast<std::function<float(float t)>>([](float t) -> float
{
    return t * t * t * t * t;
});
Ease::Easer Ease::QuintOut;
Ease::Easer Ease::QuintInOut;
Ease::Easer Ease::ExpoIn;
Ease::Easer Ease::ExpoOut;
Ease::Easer Ease::ExpoInOut;
Ease::Easer Ease::BackIn = static_cast<std::function<float(float t)>>([](float t) -> float
{
    return t * t * (2.70158f * t - 1.70158f);
});
Ease::Easer Ease::BackOut;
Ease::Easer Ease::BackInOut;
Ease::Easer Ease::BigBackIn = static_cast<std::function<float(float t)>>([](float t) -> float
{
    return t * t * (4.f * t - 3.f);
});
Ease::Easer Ease::BigBackOut;
Ease::Easer Ease::BigBackInOut;
Ease::Easer Ease::ElasticIn = &Ease::_anonymous_method_0;
Ease::Easer Ease::ElasticOut = &Ease::_anonymous_method_1;
Ease::Easer Ease::ElasticInOut;
const float Ease::B1 = 0.36363637f;
const float Ease::B2 = 0.72727275f;
const float Ease::B3 = 0.54545456f;
const float Ease::B4 = 0.90909094f;
const float Ease::B5 = 0.8181818f;
const float Ease::B6 = 0.95454544f;
Ease::Easer Ease::BounceIn = &Ease::_anonymous_method_2;
Ease::Easer Ease::BounceOut = &Ease::_anonymous_method_3;
Ease::Easer Ease::BounceInOut = &Ease::_anonymous_method_4;

Ease::__StaticConstructor__ Ease::s_constructor__;

Ease::Easer Ease::Invert(Ease::Easer easer)
{
    System::Details::LambdaCaptureHolder<Ease::Easer> _lch_easer = easer;
    Ease::Easer& _easer = _lch_easer.GetCapture();
    return static_cast<Ease::Easer>(static_cast<std::function<float(float t)>>([_lch_easer, &_easer](float t) -> float
    {
        return 1.f - _easer(1.f - t);
    })).template AddHeldVariable<Ease::Easer>("_easer", _easer);
}

Ease::Easer Ease::Follow(Ease::Easer first, Ease::Easer second)
{
    System::Details::LambdaCaptureHolder<Ease::Easer> _lch_first = first;
    Ease::Easer& _first = _lch_first.GetCapture();
    System::Details::LambdaCaptureHolder<Ease::Easer> _lch_second = second;
    Ease::Easer& _second = _lch_second.GetCapture();
    return static_cast<Ease::Easer>(static_cast<std::function<float(float t)>>([_lch_second, &_second, _lch_first, &_first](float t) -> float
    {
        if (t > 0.5f)
        {
            return _second(t * 2.f - 1.f) / 2.f + 0.5f;
        }
        return _first(t * 2.f) / 2.f;
    })).template AddHeldVariable<Ease::Easer>("_second", _second).template AddHeldVariable<Ease::Easer>("_first", _first);
}

float Ease::UpDown(float eased)
{
    if (eased <= 0.5f)
    {
        return eased * 2.f;
    }
    return 1.f - (eased - 0.5f) * 2.f;
}

Ease::__StaticConstructor__::__StaticConstructor__()
{
    SineIn = static_cast<std::function<float(float t)>>([](float t) -> float
    {
        return -(float)System::Math::Cos((double)(1.5707964f * t)) + 1.f;
    });
    SineOut = static_cast<std::function<float(float t)>>([](float t) -> float
    {
        return (float)System::Math::Sin((double)(1.5707964f * t));
    });
    SineInOut = static_cast<std::function<float(float t)>>([](float t) -> float
    {
        return -(float)System::Math::Cos((double)(3.1415927f * t)) / 2.f + 0.5f;
    });
    QuadOut = Ease::Invert(Ease::QuadIn);
    QuadInOut = Ease::Follow(Ease::QuadIn, Ease::QuadOut);
    CubeOut = Ease::Invert(Ease::CubeIn);
    CubeInOut = Ease::Follow(Ease::CubeIn, Ease::CubeOut);
    QuintOut = Ease::Invert(Ease::QuintIn);
    QuintInOut = Ease::Follow(Ease::QuintIn, Ease::QuintOut);
    ExpoIn = static_cast<std::function<float(float t)>>([](float t) -> float
    {
        return (float)System::Math::Pow(2.0, (double)(10.f * (t - 1.f)));
    });
    ExpoOut = Ease::Invert(Ease::ExpoIn);
    ExpoInOut = Ease::Follow(Ease::ExpoIn, Ease::ExpoOut);
    BackOut = Ease::Invert(Ease::BackIn);
    BackInOut = Ease::Follow(Ease::BackIn, Ease::BackOut);
    BigBackOut = Ease::Invert(Ease::BigBackIn);
    BigBackInOut = Ease::Follow(Ease::BigBackIn, Ease::BigBackOut);
    ElasticInOut = Ease::Follow(Ease::ElasticIn, Ease::ElasticOut);
}

float Ease::_anonymous_method_0(float t)
{
    float num = t * t;
    float num2 = num * t;
    return 33.f * num2 * num + -59.f * num * num + 32.f * num2 + -5.f * num;
}

float Ease::_anonymous_method_1(float t)
{
    float num = t * t;
    float num2 = num * t;
    return 33.f * num2 * num + -106.f * num * num + 126.f * num2 + -67.f * num + 15.f * t;
}

float Ease::_anonymous_method_2(float t)
{
    t = 1.f - t;
    if (t < 0.36363637f)
    {
        return 1.f - 7.5625f * t * t;
    }
    if (t < 0.72727275f)
    {
        return 1.f - (7.5625f * (t - 0.54545456f) * (t - 0.54545456f) + 0.75f);
    }
    if (t < 0.90909094f)
    {
        return 1.f - (7.5625f * (t - 0.8181818f) * (t - 0.8181818f) + 0.9375f);
    }
    return 1.f - (7.5625f * (t - 0.95454544f) * (t - 0.95454544f) + 0.984375f);
}

float Ease::_anonymous_method_3(float t)
{
    if (t < 0.36363637f)
    {
        return 7.5625f * t * t;
    }
    if (t < 0.72727275f)
    {
        return 7.5625f * (t - 0.54545456f) * (t - 0.54545456f) + 0.75f;
    }
    if (t < 0.90909094f)
    {
        return 7.5625f * (t - 0.8181818f) * (t - 0.8181818f) + 0.9375f;
    }
    return 7.5625f * (t - 0.95454544f) * (t - 0.95454544f) + 0.984375f;
}

float Ease::_anonymous_method_4(float t)
{
    if (t < 0.5f)
    {
        t = 1.f - t * 2.f;
        if (t < 0.36363637f)
        {
            return (1.f - 7.5625f * t * t) / 2.f;
        }
        if (t < 0.72727275f)
        {
            return (1.f - (7.5625f * (t - 0.54545456f) * (t - 0.54545456f) + 0.75f)) / 2.f;
        }
        if (t < 0.90909094f)
        {
            return (1.f - (7.5625f * (t - 0.8181818f) * (t - 0.8181818f) + 0.9375f)) / 2.f;
        }
        return (1.f - (7.5625f * (t - 0.95454544f) * (t - 0.95454544f) + 0.984375f)) / 2.f;
    }
    else
    {
        t = t * 2.f - 1.f;
        if (t < 0.36363637f)
        {
            return 7.5625f * t * t / 2.f + 0.5f;
        }
        if (t < 0.72727275f)
        {
            return (7.5625f * (t - 0.54545456f) * (t - 0.54545456f) + 0.75f) / 2.f + 0.5f;
        }
        if (t < 0.90909094f)
        {
            return (7.5625f * (t - 0.8181818f) * (t - 0.8181818f) + 0.9375f) / 2.f + 0.5f;
        }
        return (7.5625f * (t - 0.95454544f) * (t - 0.95454544f) + 0.984375f) / 2.f + 0.5f;
    }
}

} // namespace Monocle
