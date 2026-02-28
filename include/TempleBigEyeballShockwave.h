#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class Player;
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
class MTexture;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200017C RID: 380
class TempleBigEyeballShockwave : public Monocle::Entity
{
    typedef TempleBigEyeballShockwave ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    TempleBigEyeballShockwave();
    
    System::SharedPtr<TempleBigEyeballShockwave> Init(Microsoft::Xna::Framework::Vector2 position);
    void Update() override;
    
protected:

    virtual ~TempleBigEyeballShockwave();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::MTexture> distortionTexture;
    float distortionAlpha;
    bool hasHitPlayer;
    
    void RenderDisplacement();
    void OnPlayer(System::SharedPtr<Player> player);
    
};

} // namespace Celeste


