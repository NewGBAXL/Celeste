#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"
#include "Monocle/Ease.h"

namespace Celeste
{
class Level;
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
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200027A RID: 634
class CutsceneEntity : public Monocle::Entity
{
    typedef CutsceneEntity ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_Running();
    bool get_FadeInOnSkip();
    
    bool WasSkipped;
    bool RemoveOnSkipped;
    bool EndingChapterAfter;
    System::SharedPtr<Celeste::Level> Level;
    
    CutsceneEntity(bool fadeInOnSkip = true, bool endingChapterAfter = false);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Start();
    void Update() override;
    void EndCutscene(System::SharedPtr<Celeste::Level> level, bool removeSelf = true);
    virtual void OnBegin(System::SharedPtr<Celeste::Level> level) = 0;
    virtual void OnEnd(System::SharedPtr<Celeste::Level> level) = 0;
    static System::SharedPtr<System::Collections::IEnumerator> CameraTo(Microsoft::Xna::Framework::Vector2 target, float duration, Monocle::Ease::Easer ease = nullptr, float delay = 0.f);
    
protected:

    virtual ~CutsceneEntity();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Running;
    
    void set_Running(bool value);
    
    bool pr_FadeInOnSkip;
    
    void set_FadeInOnSkip(bool value);
    
    void SkipCutscene(System::SharedPtr<Celeste::Level> level);
    
};

} // namespace Celeste


