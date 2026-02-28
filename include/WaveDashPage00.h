#pragma once

#include <system/string.h>

#include "WaveDashPage.h"

namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001DB RID: 475
class WaveDashPage00 : public WaveDashPage
{
    typedef WaveDashPage00 ThisType;
    typedef WaveDashPage BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    WaveDashPage00();
    
    System::SharedPtr<System::Collections::IEnumerator> Routine() override;
    void Update() override;
    void Render() override;
    void DrawTaskbar();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Color taskbarColor;
    System::String time;
    Microsoft::Xna::Framework::Vector2 pptIcon;
    Microsoft::Xna::Framework::Vector2 cursor;
    bool selected;
    
    System::SharedPtr<System::Collections::IEnumerator> MoveCursor(Microsoft::Xna::Framework::Vector2 to, float time);
    void DrawIcon(Microsoft::Xna::Framework::Vector2 position, System::String icon, System::String text);
    void DrawDottedRect(float x, float y, float w, float h);
    
};

} // namespace Celeste


