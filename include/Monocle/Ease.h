#pragma once

#include <system/multicast_delegate.h>

namespace Monocle {

// Token: 0x0200012A RID: 298
class Ease
{
    typedef Ease ThisType;
    
public:

    using Easer = System::MulticastDelegate<float(float)>;
    
public:

    static Ease::Easer Linear;
    static Ease::Easer SineIn;
    static Ease::Easer SineOut;
    static Ease::Easer SineInOut;
    static Ease::Easer QuadIn;
    static Ease::Easer QuadOut;
    static Ease::Easer QuadInOut;
    static Ease::Easer CubeIn;
    static Ease::Easer CubeOut;
    static Ease::Easer CubeInOut;
    static Ease::Easer QuintIn;
    static Ease::Easer QuintOut;
    static Ease::Easer QuintInOut;
    static Ease::Easer ExpoIn;
    static Ease::Easer ExpoOut;
    static Ease::Easer ExpoInOut;
    static Ease::Easer BackIn;
    static Ease::Easer BackOut;
    static Ease::Easer BackInOut;
    static Ease::Easer BigBackIn;
    static Ease::Easer BigBackOut;
    static Ease::Easer BigBackInOut;
    static Ease::Easer ElasticIn;
    static Ease::Easer ElasticOut;
    static Ease::Easer ElasticInOut;
    static Ease::Easer BounceIn;
    static Ease::Easer BounceOut;
    static Ease::Easer BounceInOut;
    
    static Ease::Easer Invert(Ease::Easer easer);
    static Ease::Easer Follow(Ease::Easer first, Ease::Easer second);
    static float UpDown(float eased);
    static float _anonymous_method_0(float t);
    static float _anonymous_method_1(float t);
    static float _anonymous_method_2(float t);
    static float _anonymous_method_3(float t);
    static float _anonymous_method_4(float t);
    
private:

    static const float B1;
    static const float B2;
    static const float B3;
    static const float B4;
    static const float B5;
    static const float B6;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
public:
    Ease() = delete;
};

} // namespace Monocle


