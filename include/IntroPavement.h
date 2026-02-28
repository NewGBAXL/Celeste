#pragma once

#include <cstdint>

#include "Solid.h"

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
} // namespace Monocle

namespace Celeste {

// Token: 0x02000345 RID: 837
class IntroPavement : public Solid
{
    typedef IntroPavement ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    IntroPavement(Microsoft::Xna::Framework::Vector2 position, int32_t width);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~IntroPavement();
    
private:

    int32_t columns;
    
};

} // namespace Celeste


