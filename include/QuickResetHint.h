#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
} // namespace Monocle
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

// Token: 0x020001EF RID: 495
class QuickResetHint : public Monocle::Entity
{
    typedef QuickResetHint ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    QuickResetHint();
    
    void Render() override;
    
protected:

    virtual ~QuickResetHint();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::String textStart;
    System::String textHold;
    System::String textPress;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Object>>> controllerList;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Object>>> keyboardList;
    
};

} // namespace Celeste


