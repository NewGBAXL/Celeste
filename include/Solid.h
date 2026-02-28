#pragma once

#include "Platform.h"

namespace Celeste
{
class Actor;
class Player;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200037D RID: 893
class Solid : public Platform
{
    typedef Solid ThisType;
    typedef Platform BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 Speed;
    bool AllowStaticMovers;
    bool EnableAssistModeChecks;
    bool DisableLightsInside;
    bool StopPlayerRunIntoAnimation;
    bool SquishEvenInAssistMode;
    
    Solid(Microsoft::Xna::Framework::Vector2 position, float width, float height, bool safe);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    bool HasRider();
    System::SharedPtr<Player> GetPlayerRider();
    bool HasPlayerRider();
    bool HasPlayerOnTop();
    System::SharedPtr<Player> GetPlayerOnTop();
    bool HasPlayerClimbing();
    System::SharedPtr<Player> GetPlayerClimbing();
    void GetRiders();
    void MoveHExact(int32_t move) override;
    void MoveVExact(int32_t move) override;
    
protected:

    virtual ~Solid();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<Actor>>> riders;
    
};

} // namespace Celeste


