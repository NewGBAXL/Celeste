#pragma once

#include <system/array.h>

#include "Solid.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Image;
class MTexture;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200014D RID: 333
class GoldenBlock : public Solid
{
    typedef GoldenBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    GoldenBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height);
    GoldenBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~GoldenBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<std::vector<System::SharedPtr<Monocle::MTexture>>> nineSlice;
    System::SharedPtr<Monocle::Image> berry;
    float startY;
    float yLerp;
    float sinkTimer;
    float renderLerp;
    
    void DrawBlock(Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Color color);
    
};

} // namespace Celeste


