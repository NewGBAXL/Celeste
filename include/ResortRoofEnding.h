#pragma once

#include <system/array.h>

#include "Solid.h"

namespace Celeste
{
class AngryOshiro;
class EntityData;
class Player;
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
class Coroutine;
class Image;
class MTexture;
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
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002D2 RID: 722
class ResortRoofEnding : public Solid
{
    typedef ResortRoofEnding ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool BeginFalling;
    
    ResortRoofEnding(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    void Wobble(System::SharedPtr<AngryOshiro> ghost, bool fall = false);
    
protected:

    virtual ~ResortRoofEnding();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<System::SharedPtr<Monocle::MTexture>> roofCenters;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> images;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Coroutine>>> wobbleRoutines;
    
    System::SharedPtr<System::Collections::IEnumerator> WobbleImage(System::SharedPtr<Monocle::Image> img, float delay, System::SharedPtr<Player> player, bool fall);
    
};

} // namespace Celeste


