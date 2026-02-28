#pragma once

#include <system/shared_ptr.h>

#include "Actor.h"

namespace Celeste
{
class EntityData;
class Solid;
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
class Image;
class MTexture;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001C3 RID: 451
class KevinsPC : public Actor
{
    typedef KevinsPC ThisType;
    typedef Actor BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    KevinsPC(Microsoft::Xna::Framework::Vector2 position);
    KevinsPC(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    bool IsRiding(System::SharedPtr<Solid> solid) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~KevinsPC();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Image> image;
    System::SharedPtr<Monocle::MTexture> spectogram;
    System::SharedPtr<Monocle::MTexture> subtex;
    System::SharedPtr<SoundSource> sfx;
    float timer;
    
};

} // namespace Celeste


