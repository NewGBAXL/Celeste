#pragma once

#include "Oui.h"

namespace Celeste
{
class Oui;
class TextMenu;
} // namespace Celeste
namespace Monocle
{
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

// Token: 0x020002FF RID: 767
class OuiOptions : public Oui
{
    typedef OuiOptions ThisType;
    typedef Oui BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    System::SharedPtr<System::Collections::IEnumerator> Enter(System::SharedPtr<Oui> from) override;
    System::SharedPtr<System::Collections::IEnumerator> Leave(System::SharedPtr<Oui> next) override;
    void Update() override;
    void Render() override;
    
    OuiOptions();
    
protected:

    virtual ~OuiOptions();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<TextMenu> menu;
    static const float onScreenX;
    static const float offScreenX;
    System::String startLanguage;
    System::String currentLanguage;
    float alpha;
    
    void ReloadMenu();
    
};

} // namespace Celeste


