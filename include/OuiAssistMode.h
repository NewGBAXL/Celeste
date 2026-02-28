#pragma once

#include <system/object.h>

#include "Oui.h"
#include "FancyText.h"

namespace Celeste
{
class Oui;
class OuiFileSelectSlot;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Monocle
{
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200024A RID: 586
class OuiAssistMode : public Oui
{
    typedef OuiAssistMode ThisType;
    typedef Oui BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Page : public System::Object
    {
        typedef Page ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Celeste::FancyText::Text> Text;
        float Ease;
        float Direction;
        
        Page();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    System::SharedPtr<OuiFileSelectSlot> FileSlot;
    
    OuiAssistMode();
    
    System::SharedPtr<System::Collections::IEnumerator> Enter(System::SharedPtr<Oui> from) override;
    System::SharedPtr<System::Collections::IEnumerator> Leave(System::SharedPtr<Oui> next) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~OuiAssistMode();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float fade;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiAssistMode::Page>>> pages;
    int32_t pageIndex;
    int32_t questionIndex;
    float questionEase;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    float dot;
    System::SharedPtr<FancyText::Text> questionText;
    Microsoft::Xna::Framework::Color iconColor;
    float leftArrowEase;
    float rightArrowEase;
    System::SharedPtr<FMOD::Studio::EventInstance> mainSfx;
    static const float textScale;
    
    System::SharedPtr<System::Collections::IEnumerator> InputRoutine();
    Microsoft::Xna::Framework::Color SelectionColor(bool selected);
    
};

} // namespace Celeste


