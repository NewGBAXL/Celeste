#pragma once

#include <system/array.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class DashListener;
class EntityData;
class Level;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class Entity;
class Image;
class ParticleType;
class Scene;
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000229 RID: 553
class ForsakenCitySatellite : public Monocle::Entity
{
    typedef ForsakenCitySatellite ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class CodeBird : public Monocle::Entity
    {
        typedef CodeBird ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        CodeBird(Microsoft::Xna::Framework::Vector2 origin, System::String code);
        
        void Update() override;
        void Dash();
        void Transform(float duration);
        
    protected:
    
        virtual ~CodeBird();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<Monocle::Sprite> sprite;
        System::SharedPtr<Monocle::Coroutine> routine;
        float timer;
        Microsoft::Xna::Framework::Vector2 speed;
        System::SharedPtr<Monocle::Image> heartImage;
        System::String code;
        Microsoft::Xna::Framework::Vector2 origin;
        Microsoft::Xna::Framework::Vector2 dash;
        
        System::SharedPtr<System::Collections::IEnumerator> AimlessFlightRoutine();
        System::SharedPtr<System::Collections::IEnumerator> DashRoutine();
        System::SharedPtr<System::Collections::IEnumerator> TransformRoutine(float duration);
        
    };
    
    
public:

    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, Microsoft::Xna::Framework::Color>> Colors;
    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::String>> Sounds;
    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Monocle::ParticleType>>> Particles;
    
    void _anonymous_method_0(System::SharedPtr<ForsakenCitySatellite> self, Microsoft::Xna::Framework::Vector2 dir);
    
    ForsakenCitySatellite(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void _anonymous_method_1(System::SharedPtr<ForsakenCitySatellite> self);
    
protected:

    virtual ~ForsakenCitySatellite();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const System::String UnlockedFlag;
    static System::ArrayPtr<System::String> Code;
    static System::SharedPtr<System::Collections::Generic::List<System::String>> uniqueCodes;
    bool enabled;
    System::SharedPtr<System::Collections::Generic::List<System::String>> currentInputs;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ForsakenCitySatellite::CodeBird>>> birds;
    Microsoft::Xna::Framework::Vector2 gemSpawnPosition;
    Microsoft::Xna::Framework::Vector2 birdFlyPosition;
    System::SharedPtr<Monocle::Image> sprite;
    System::SharedPtr<Monocle::Image> pulse;
    System::SharedPtr<Monocle::Image> computer;
    System::SharedPtr<Monocle::Image> computerScreen;
    System::SharedPtr<Monocle::Sprite> computerScreenNoise;
    System::SharedPtr<Monocle::Image> computerScreenShine;
    System::SharedPtr<BloomPoint> pulseBloom;
    System::SharedPtr<BloomPoint> screenBloom;
    System::SharedPtr<Level> level;
    System::SharedPtr<DashListener> dashListener;
    System::SharedPtr<SoundSource> birdFlyingSfx;
    System::SharedPtr<SoundSource> birdThrustSfx;
    System::SharedPtr<SoundSource> birdFinishSfx;
    System::SharedPtr<SoundSource> staticLoopSfx;
    
    System::SharedPtr<System::Collections::IEnumerator> PulseRoutine();
    System::SharedPtr<System::Collections::IEnumerator> UnlockGem();
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


