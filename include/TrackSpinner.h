#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Player;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200019C RID: 412
class TrackSpinner : public Monocle::Entity
{
    typedef TrackSpinner ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Speeds
    {
        Slow,
        Normal,
        Fast
    };
    
    
public:

    Microsoft::Xna::Framework::Vector2 get_Start();
    Microsoft::Xna::Framework::Vector2 get_End();
    float get_Percent();
    
    static System::ArrayPtr<float> PauseTimes;
    static System::ArrayPtr<float> MoveTimes;
    bool Up;
    float PauseTimer;
    TrackSpinner::Speeds Speed;
    bool Moving;
    float Angle;
    
    TrackSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void UpdatePosition();
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    virtual void OnPlayer(System::SharedPtr<Player> player);
    virtual void OnTrackStart();
    virtual void OnTrackEnd();
    
protected:

    virtual ~TrackSpinner();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 pr_Start;
    
    void set_Start(Microsoft::Xna::Framework::Vector2 value);
    
    Microsoft::Xna::Framework::Vector2 pr_End;
    
    void set_End(Microsoft::Xna::Framework::Vector2 value);
    
    float pr_Percent;
    
    void set_Percent(float value);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


