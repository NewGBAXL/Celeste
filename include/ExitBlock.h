#pragma once

#include <system/shared_ptr.h>

#include "Solid.h"

namespace Celeste
{
class EffectCutout;
class EntityData;
class TransitionListener;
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
class Scene;
class TileGrid;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000323 RID: 803
class ExitBlock : public Solid
{
    typedef ExitBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    ExitBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, char16_t tileType);
    ExitBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~ExitBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::TileGrid> tiles;
    System::SharedPtr<TransitionListener> tl;
    System::SharedPtr<EffectCutout> cutout;
    float startAlpha;
    char16_t tileType;
    
    void OnTransitionOutBegin();
    void OnTransitionOut(float percent);
    void OnTransitionInBegin();
    void OnTransitionIn(float percent);
    
};

} // namespace Celeste


