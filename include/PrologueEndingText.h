#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"
#include "FancyText.h"

namespace Monocle
{
class Entity;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001FE RID: 510
class PrologueEndingText : public Monocle::Entity
{
    typedef PrologueEndingText ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    PrologueEndingText(bool instant);
    
    void Render() override;
    
protected:

    virtual ~PrologueEndingText();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<FancyText::Text> text;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine(bool instant);
    
};

} // namespace Celeste


