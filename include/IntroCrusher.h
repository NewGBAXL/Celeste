#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Solid.h"

namespace Celeste
{
class EntityData;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Scene;
class TileGrid;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000344 RID: 836
class IntroCrusher : public Solid
{
    typedef IntroCrusher ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    IntroCrusher(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height, Microsoft::Xna::Framework::Vector2 node);
    IntroCrusher(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void _anonymous_method_0(System::SharedPtr<IntroCrusher> self, Microsoft::Xna::Framework::Vector2 v);
    void _anonymous_method_1(System::SharedPtr<IntroCrusher> self, Microsoft::Xna::Framework::Vector2 v);
    
protected:

    virtual ~IntroCrusher();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 shake;
    Microsoft::Xna::Framework::Vector2 start;
    Microsoft::Xna::Framework::Vector2 end;
    System::SharedPtr<Monocle::TileGrid> tilegrid;
    System::SharedPtr<SoundSource> shakingSfx;
    
    System::SharedPtr<System::Collections::IEnumerator> Sequence();
    
};

} // namespace Celeste


