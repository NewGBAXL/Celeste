#pragma once

#include <system/shared_ptr.h>

#include "TextMenu.h"

namespace Celeste
{
class TextMenu;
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
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001FB RID: 507
class InputMappingInfo : public TextMenu::Item
{
    typedef InputMappingInfo ThisType;
    typedef TextMenu::Item BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    InputMappingInfo(bool controllerMode);
    
    float LeftWidth() override;
    float Height() override;
    void Update() override;
    void Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Object>>> info;
    bool controllerMode;
    float borderEase;
    bool fixedPosition;
    
};

} // namespace Celeste


