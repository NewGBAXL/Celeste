#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class MemorialText;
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
class Image;
class Scene;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000347 RID: 839
class Memorial : public Monocle::Entity
{
    typedef Memorial ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Memorial(Microsoft::Xna::Framework::Vector2 position);
    Memorial(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~Memorial();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Image> sprite;
    System::SharedPtr<MemorialText> text;
    System::SharedPtr<Monocle::Sprite> dreamyText;
    bool wasShowing;
    System::SharedPtr<SoundSource> loopingSfx;
    
};

} // namespace Celeste


