#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002C5 RID: 709
class Cobweb : public Monocle::Entity
{
    typedef Cobweb ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Cobweb(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~Cobweb();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Color color;
    Microsoft::Xna::Framework::Color edge;
    Microsoft::Xna::Framework::Vector2 anchorA;
    Microsoft::Xna::Framework::Vector2 anchorB;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> offshoots;
    System::SharedPtr<System::Collections::Generic::List<float>> offshootEndings;
    float waveTimer;
    
    void DrawCobweb(Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, int32_t steps, bool drawOffshoots);
    
};

} // namespace Celeste


