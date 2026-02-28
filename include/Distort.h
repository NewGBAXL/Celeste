#pragma once


namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class Texture2D;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace System
{
template <typename> class SmartPtr;
template <typename T0> using SharedPtr = System::SmartPtr<T0>;
} // namespace System

namespace Celeste {

// Token: 0x0200035F RID: 863
class Distort
{
    typedef Distort ThisType;
    
public:

    static Microsoft::Xna::Framework::Vector2 get_AnxietyOrigin();
    static void set_AnxietyOrigin(Microsoft::Xna::Framework::Vector2 value);
    static float get_Anxiety();
    static void set_Anxiety(float value);
    static float get_GameRate();
    static void set_GameRate(float value);
    static float get_WaterSine();
    static void set_WaterSine(float value);
    static float get_WaterCameraY();
    static void set_WaterCameraY(float value);
    static float get_WaterAlpha();
    static void set_WaterAlpha(float value);
    
    static float WaterSineDirection;
    
    static void Render(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> source, System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> map, bool hasDistortion);
    
private:

    static Microsoft::Xna::Framework::Vector2 anxietyOrigin;
    static float anxiety;
    static float gamerate;
    static float waterSine;
    static float waterCameraY;
    static float waterAlpha;
    
public:
    Distort() = delete;
};

} // namespace Celeste


