#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class TotalStrawberriesDisplay;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class Scene;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000200 RID: 512
class UnlockedRemixDisplay : public Monocle::Entity
{
    typedef UnlockedRemixDisplay ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    UnlockedRemixDisplay();
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void _anonymous_method_0(System::SharedPtr<UnlockedRemixDisplay> self, float f);
    void Render() override;
    
protected:

    virtual ~UnlockedRemixDisplay();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float DisplayDuration;
    static const float LerpInSpeed;
    static const float LerpOutSpeed;
    static const float IconSize;
    static const float Spacing;
    System::String text;
    float drawLerp;
    System::SharedPtr<Monocle::MTexture> bg;
    System::SharedPtr<Monocle::MTexture> icon;
    float rotation;
    bool unlockedRemix;
    System::SharedPtr<TotalStrawberriesDisplay> strawberries;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    bool hasCassetteAlready;
    
    System::SharedPtr<System::Collections::IEnumerator> DisplayRoutine();
    
};

} // namespace Celeste


