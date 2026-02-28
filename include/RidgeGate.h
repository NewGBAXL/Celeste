#pragma once

#include <system/nullable.h>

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
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001C7 RID: 455
class RidgeGate : public Solid
{
    typedef RidgeGate ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RidgeGate(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    RidgeGate(Microsoft::Xna::Framework::Vector2 position, float width, float height, System::Nullable<Microsoft::Xna::Framework::Vector2> node, bool ridgeImage = true);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~RidgeGate();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::Nullable<Microsoft::Xna::Framework::Vector2> node;
    
    System::SharedPtr<System::Collections::IEnumerator> EnterSequence(Microsoft::Xna::Framework::Vector2 moveTo);
    
};

} // namespace Celeste


