#pragma once

#include <system/string.h>
#include <system/nullable.h>
#include <system/action.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Level;
class Player;
} // namespace Celeste
namespace Monocle
{
class Entity;
class ParticleType;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000179 RID: 377
class Lightning : public Monocle::Entity
{
    typedef Lightning ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Shatter;
    static const System::String Flag;
    float Fade;
    int32_t VisualWidth;
    int32_t VisualHeight;
    
    Lightning(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height, System::Nullable<Microsoft::Xna::Framework::Vector2> node, float moveTime);
    Lightning(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 levelOffset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void ToggleCheck();
    static System::SharedPtr<System::Collections::IEnumerator> PulseRoutine(System::SharedPtr<Level> level);
    static System::SharedPtr<System::Collections::IEnumerator> RemoveRoutine(System::SharedPtr<Level> level, System::Action<> onComplete = nullptr);
    
protected:

    virtual ~Lightning();
    
private:

    bool disappearing;
    float toggleOffset;
    
    bool InView();
    void OnPlayer(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> MoveRoutine(Microsoft::Xna::Framework::Vector2 start, Microsoft::Xna::Framework::Vector2 end, float moveTime);
    System::SharedPtr<System::Collections::IEnumerator> Move(Microsoft::Xna::Framework::Vector2 start, Microsoft::Xna::Framework::Vector2 end, float moveTime);
    void Shatter();
    static void SetPulseValue(System::SharedPtr<Level> level, float t);
    static void SetBreakValue(System::SharedPtr<Level> level, float t);
    
};

} // namespace Celeste


