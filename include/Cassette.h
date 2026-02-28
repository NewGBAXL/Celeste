#pragma once

#include <system/array.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class Player;
class VertexLight;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Monocle
{
class Entity;
class ParticleType;
class Scene;
class SineWave;
class Sprite;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000150 RID: 336
class Cassette : public Monocle::Entity
{
    typedef Cassette ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class UnlockedBSide : public Monocle::Entity
    {
        typedef UnlockedBSide ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void Added(System::SharedPtr<Monocle::Scene> scene) override;
        System::SharedPtr<System::Collections::IEnumerator> EaseIn();
        System::SharedPtr<System::Collections::IEnumerator> EaseOut();
        void Update() override;
        void Render() override;
        
        UnlockedBSide();
        
    protected:
    
        virtual ~UnlockedBSide();
        
    private:
    
        float alpha;
        System::String text;
        bool waitForKeyPress;
        float timer;
        
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Shine;
    static System::SharedPtr<Monocle::ParticleType> P_Collect;
    bool IsGhost;
    
    Cassette(Microsoft::Xna::Framework::Vector2 position, System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes);
    Cassette(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void _anonymous_method_0(System::SharedPtr<Cassette> self, float f);
    void _anonymous_method_1(System::SharedPtr<Cassette> self, float f);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~Cassette();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::SineWave> hover;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<Monocle::Wiggler> scaleWiggler;
    bool collected;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes;
    System::SharedPtr<FMOD::Studio::EventInstance> remixSfx;
    bool collecting;
    
    void OnPlayer(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> CollectRoutine(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


