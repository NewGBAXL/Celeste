#pragma once

#include <system/object.h>
#include <cstdint>

#include "Monocle/Entity.h"
#include "ClutterCabinet.h"

namespace Celeste
{
class Level;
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

// Token: 0x020002B6 RID: 694
class ClutterAbsorbEffect : public Monocle::Entity
{
    typedef ClutterAbsorbEffect ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    ClutterAbsorbEffect();
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void FlyClutter(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::MTexture> texture, bool shake, float delay);
    void CloseCabinets();
    static int32_t _anonymous_method_0(System::SharedPtr<ClutterCabinet> a, System::SharedPtr<ClutterCabinet> b);
    
protected:

    virtual ~ClutterAbsorbEffect();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Level> level;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterCabinet>>> cabinets;
    
    System::SharedPtr<System::Collections::IEnumerator> FlyClutterRoutine(System::SharedPtr<Monocle::Image> img, bool shake, float delay);
    System::SharedPtr<System::Collections::IEnumerator> CloseCabinetsRoutine();
    
};

} // namespace Celeste


