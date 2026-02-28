#pragma once

#include <system/shared_ptr.h>

#include "Overlay.h"

namespace Celeste
{
class TextMenu;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000216 RID: 534
class FileErrorOverlay : public Overlay
{
    typedef FileErrorOverlay ThisType;
    typedef Overlay BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Error
    {
        Load,
        Save
    };
    
    
public:

    bool get_Open();
    bool get_TryAgain();
    bool get_Ignore();
    
    FileErrorOverlay(FileErrorOverlay::Error mode);
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~FileErrorOverlay();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Open;
    
    void set_Open(bool value);
    
    bool pr_TryAgain;
    
    void set_TryAgain(bool value);
    
    bool pr_Ignore;
    
    void set_Ignore(bool value);
    
    FileErrorOverlay::Error mode;
    System::SharedPtr<TextMenu> menu;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    
};

} // namespace Celeste


