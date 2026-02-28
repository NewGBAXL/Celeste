#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class BridgeTile;
class EntityData;
class Level;
class SoundSource;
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

// Token: 0x02000351 RID: 849
class Bridge : public Monocle::Entity
{
    typedef Bridge ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Bridge(Microsoft::Xna::Framework::Vector2 position, int32_t width, float gapStartX, float gapEndX);
    Bridge(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void StopCollapseLoop();
    
protected:

    virtual ~Bridge();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<BridgeTile>>> tiles;
    System::SharedPtr<Level> level;
    bool canCollapse;
    bool canEndCollapseA;
    bool canEndCollapseB;
    float collapseTimer;
    int32_t width;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>> tileSizes;
    bool ending;
    float gapStartX;
    float gapEndX;
    System::SharedPtr<SoundSource> collapseSfx;
    
};

} // namespace Celeste


