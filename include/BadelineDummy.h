#pragma once

#include <system/string.h>
#include <system/nullable.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class BadelineAutoAnimator;
class Level;
class PlayerHair;
class PlayerSprite;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Entity;
class SineWave;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002D3 RID: 723
class BadelineDummy : public Monocle::Entity
{
    typedef BadelineDummy ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<PlayerSprite> Sprite;
    System::SharedPtr<PlayerHair> Hair;
    System::SharedPtr<BadelineAutoAnimator> AutoAnimator;
    System::SharedPtr<Monocle::SineWave> Wave;
    System::SharedPtr<VertexLight> Light;
    float FloatSpeed;
    float FloatAccel;
    float Floatness;
    Microsoft::Xna::Framework::Vector2 floatNormal;
    
    void _anonymous_method_0(System::SharedPtr<BadelineDummy> self, System::String anim);
    void _anonymous_method_1(System::SharedPtr<BadelineDummy> self, float f);
    
    BadelineDummy(Microsoft::Xna::Framework::Vector2 position);
    
    void Appear(System::SharedPtr<Level> level, bool silent = false);
    void Vanish();
    System::SharedPtr<System::Collections::IEnumerator> FloatTo(Microsoft::Xna::Framework::Vector2 target, System::Nullable<int32_t> turnAtEndTo = nullptr, bool faceDirection = true, bool fadeLight = false, bool quickEnd = false);
    System::SharedPtr<System::Collections::IEnumerator> WalkTo(float x, float speed = 64.f);
    System::SharedPtr<System::Collections::IEnumerator> SmashBlock(Microsoft::Xna::Framework::Vector2 target);
    void Update() override;
    void Render() override;
    
protected:

    virtual ~BadelineDummy();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    void Shockwave();
    
};

} // namespace Celeste


