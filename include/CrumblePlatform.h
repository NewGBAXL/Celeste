#pragma once

#include <system/array.h>
#include <cstdint>

#include "Solid.h"

namespace Celeste
{
class EntityData;
class LightOcclude;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class Image;
class ParticleType;
class Scene;
class ShakerList;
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

// Token: 0x0200033D RID: 829
class CrumblePlatform : public Solid
{
    typedef CrumblePlatform ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Crumble;
    
    CrumblePlatform(Microsoft::Xna::Framework::Vector2 position, float width);
    CrumblePlatform(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void _anonymous_method_0(System::SharedPtr<CrumblePlatform> self, System::ArrayPtr<Microsoft::Xna::Framework::Vector2> v);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~CrumblePlatform();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> images;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> outline;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Coroutine>>> falls;
    System::SharedPtr<System::Collections::Generic::List<int32_t>> fallOrder;
    System::SharedPtr<Monocle::ShakerList> shaker;
    System::SharedPtr<LightOcclude> occluder;
    System::SharedPtr<Monocle::Coroutine> outlineFader;
    
    System::SharedPtr<System::Collections::IEnumerator> Sequence();
    System::SharedPtr<System::Collections::IEnumerator> OutlineFade(float to);
    System::SharedPtr<System::Collections::IEnumerator> TileOut(System::SharedPtr<Monocle::Image> img, float delay);
    System::SharedPtr<System::Collections::IEnumerator> TileIn(int32_t index, System::SharedPtr<Monocle::Image> img, float delay);
    
};

} // namespace Celeste


