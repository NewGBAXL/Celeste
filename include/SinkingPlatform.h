#pragma once

#include "JumpThru.h"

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
class MTexture;
class Scene;
class Shaker;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000333 RID: 819
class SinkingPlatform : public JumpThru
{
    typedef SinkingPlatform ThisType;
    typedef JumpThru BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    SinkingPlatform(Microsoft::Xna::Framework::Vector2 position, int32_t width);
    SinkingPlatform(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    void Update() override;
    
protected:

    virtual ~SinkingPlatform();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float speed;
    float startY;
    float riseTimer;
    System::ArrayPtr<System::SharedPtr<Monocle::MTexture>> textures;
    System::SharedPtr<Monocle::Shaker> shaker;
    System::SharedPtr<SoundSource> downSfx;
    System::SharedPtr<SoundSource> upSfx;
    
};

} // namespace Celeste


