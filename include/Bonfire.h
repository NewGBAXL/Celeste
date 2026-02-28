#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class SoundSource;
class VertexLight;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class Scene;
class Sprite;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002D4 RID: 724
class Bonfire : public Monocle::Entity
{
    typedef Bonfire ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Mode
    {
        Unlit,
        Lit,
        Smoking
    };
    
    
public:

    bool Activated;
    
    void _anonymous_method_0(System::SharedPtr<Bonfire> self, float f);
    
    Bonfire(Microsoft::Xna::Framework::Vector2 position, Bonfire::Mode mode);
    Bonfire(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void SetMode(Bonfire::Mode mode);
    void Update() override;
    
protected:

    virtual ~Bonfire();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Bonfire::Mode mode;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<Monocle::Wiggler> wiggle;
    float brightness;
    float multiplier;
    System::SharedPtr<SoundSource> loopSfx;
    
};

} // namespace Celeste


