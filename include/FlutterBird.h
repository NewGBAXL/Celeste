#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class Entity;
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000291 RID: 657
class FlutterBird : public Monocle::Entity
{
    typedef FlutterBird ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    FlutterBird(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    void FlyAway(int32_t direction, float delay);
    
protected:

    virtual ~FlutterBird();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
    System::SharedPtr<Monocle::Sprite> sprite;
    Microsoft::Xna::Framework::Vector2 start;
    System::SharedPtr<Monocle::Coroutine> routine;
    bool flyingAway;
    System::SharedPtr<SoundSource> tweetingSfx;
    System::SharedPtr<SoundSource> flyawaySfx;
    
    System::SharedPtr<System::Collections::IEnumerator> IdleRoutine();
    System::SharedPtr<System::Collections::IEnumerator> FlyAwayRoutine(int32_t direction, float delay);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


