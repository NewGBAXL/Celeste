#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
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

// Token: 0x020001B1 RID: 433
class BigWaterfall : public Monocle::Entity
{
    typedef BigWaterfall ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    enum class Layers
    {
        FG,
        BG
    };
    
    
public:

    void _anonymous_method_0(System::SharedPtr<BigWaterfall> self, float f);
    void _anonymous_method_1(System::SharedPtr<BigWaterfall> self, float f);
    
    BigWaterfall(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    Microsoft::Xna::Framework::Vector2 RenderPositionAtCamera(Microsoft::Xna::Framework::Vector2 camera);
    void RenderDisplacement();
    void Update() override;
    void Render() override;
    
protected:

    virtual ~BigWaterfall();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 get_RenderPosition();
    
    BigWaterfall::Layers layer;
    float width;
    float height;
    float parallax;
    System::SharedPtr<System::Collections::Generic::List<float>> lines;
    Microsoft::Xna::Framework::Color surfaceColor;
    Microsoft::Xna::Framework::Color fillColor;
    float sine;
    System::SharedPtr<SoundSource> loopingSfx;
    float fade;
    
};

} // namespace Celeste


