#pragma once

#include <system/string.h>

#include "JumpThru.h"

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
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000356 RID: 854
class JumpthruPlatform : public JumpThru
{
    typedef JumpthruPlatform ThisType;
    typedef JumpThru BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    JumpthruPlatform(Microsoft::Xna::Framework::Vector2 position, int32_t width, System::String overrideTexture, int32_t overrideSoundIndex = -1);
    JumpthruPlatform(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~JumpthruPlatform();
    
private:

    int32_t columns;
    System::String overrideTexture;
    int32_t overrideSoundIndex;
    
};

} // namespace Celeste


