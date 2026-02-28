#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class BreathingRumbler;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Image;
class MTexture;
class Scene;
class SineWave;
class Sprite;
class VirtualRenderTarget;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000202 RID: 514
class BreathingMinigame : public Monocle::Entity
{
    typedef BreathingMinigame ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Particle : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Particle ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        float Speed;
        float Scale;
        float Sin;
        
        void Reset();
        
        Particle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static const float MaxRumble;
    bool Completed;
    bool Pausing;
    
    BreathingMinigame(bool winnable = true, System::SharedPtr<BreathingRumbler> rumbler = nullptr);
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    void Update() override;
    void BeforeRender();
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~BreathingMinigame();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 get_screenCenter();
    
    static const float StablizeDuration;
    static const float StablizeLossRate;
    static const float StablizeIncreaseDelay;
    static const float StablizeLossPenalty;
    static const float Acceleration;
    static const float Gravity;
    static const float Maxspeed;
    static const float Bounds;
    static const float BGFadeStart;
    static const float featherSpriteOffset;
    static const float FadeBoxInMargin;
    static const float TargetSineAmplitude;
    static const float TargetSineFreq;
    static const float TargetBoundsAtStart;
    static const float TargetBoundsAtEnd;
    static const float PercentBeforeStartLosing;
    static const float LoseDuration;
    bool winnable;
    float boxAlpha;
    float featherAlpha;
    float bgAlpha;
    float feather;
    float speed;
    float stablizedTimer;
    float currentTargetBounds;
    float currentTargetCenter;
    float speedMultiplier;
    float insideTargetTimer;
    bool boxEnabled;
    float trailSpeed;
    bool losing;
    float losingTimer;
    System::SharedPtr<Monocle::Sprite> featherSprite;
    System::SharedPtr<Monocle::Image> featherSlice;
    System::SharedPtr<Monocle::Image> featherHalfLeft;
    System::SharedPtr<Monocle::Image> featherHalfRight;
    System::SharedPtr<Monocle::SineWave> sine;
    System::SharedPtr<Monocle::SineWave> featherWave;
    System::SharedPtr<BreathingRumbler> rumbler;
    System::String text;
    float textAlpha;
    System::SharedPtr<Monocle::VirtualRenderTarget> featherBuffer;
    System::SharedPtr<Monocle::VirtualRenderTarget> smokeBuffer;
    System::SharedPtr<Monocle::VirtualRenderTarget> tempBuffer;
    float timer;
    System::ArrayPtr<BreathingMinigame::Particle> particles;
    System::SharedPtr<Monocle::MTexture> particleTexture;
    float particleSpeed;
    float particleAlpha;
    
    System::SharedPtr<System::Collections::IEnumerator> ShowText(int32_t num);
    System::SharedPtr<System::Collections::IEnumerator> FadeGameIn();
    System::SharedPtr<System::Collections::IEnumerator> FadeBoxIn();
    System::SharedPtr<System::Collections::IEnumerator> FadeTextTo(float v);
    System::SharedPtr<System::Collections::IEnumerator> PopFeather();
    void Dispose();
    
};

} // namespace Celeste


