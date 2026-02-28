#pragma once

#include "Oui.h"

namespace Celeste
{
class Oui;
class OuiFileSelectSlot;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002FD RID: 765
class OuiFileSelect : public Oui
{
    typedef OuiFileSelect ThisType;
    typedef Oui BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::ArrayPtr<System::SharedPtr<OuiFileSelectSlot>> Slots;
    int32_t SlotIndex;
    bool SlotSelected;
    static bool Loaded;
    bool HasSlots;
    
    OuiFileSelect();
    
    static void _anonymous_method_0();
    System::SharedPtr<System::Collections::IEnumerator> Enter(System::SharedPtr<Oui> from) override;
    System::SharedPtr<System::Collections::IEnumerator> Leave(System::SharedPtr<Oui> next) override;
    void UnselectHighlighted();
    void SelectSlot(bool reset);
    void Update() override;
    
protected:

    virtual ~OuiFileSelect();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool loadedSuccess;
    
    void LoadThread();
    
};

} // namespace Celeste


