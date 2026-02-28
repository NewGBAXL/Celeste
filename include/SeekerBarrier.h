#pragma once

#include <system/array.h>

#include "Solid.h"

namespace Celeste
{
class EntityData;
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
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200025E RID: 606
class SeekerBarrier : public Solid
{
    typedef SeekerBarrier ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float Flash;
    float Solidify;
    bool Flashing;
    
    SeekerBarrier(Microsoft::Xna::Framework::Vector2 position, float width, float height);
    SeekerBarrier(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void OnReflectSeeker();
    void Render() override;
    
protected:

    virtual ~SeekerBarrier();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float solidifyDelay;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> particles;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<SeekerBarrier>>> adjacent;
    System::ArrayPtr<float> speeds;
    
};

} // namespace Celeste


