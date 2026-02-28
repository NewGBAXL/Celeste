#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Scene;
class Sprite;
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

// Token: 0x02000236 RID: 566
class SaveLoadIcon : public Monocle::Entity
{
    typedef SaveLoadIcon ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static bool get_OnScreen();
    
    static System::SharedPtr<SaveLoadIcon> Instance;
    
    static void Show(System::SharedPtr<Monocle::Scene> scene);
    static void Hide();
    void _anonymous_method_0(System::SharedPtr<SaveLoadIcon> self, float f);
    
    SaveLoadIcon();
    
    void Render() override;
    
protected:

    virtual ~SaveLoadIcon();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool display;
    System::SharedPtr<Monocle::Sprite> icon;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    
};

} // namespace Celeste


