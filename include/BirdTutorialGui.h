#pragma once

#include <system/array.h>

#include "Monocle/Entity.h"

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
namespace Monocle
{
class Entity;
class VirtualButton;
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

// Token: 0x020002E7 RID: 743
class BirdTutorialGui : public Monocle::Entity
{
    typedef BirdTutorialGui ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class ButtonPrompt
    {
        Dash,
        Jump,
        Grab,
        Talk
    };
    
    
public:

    System::SharedPtr<Monocle::Entity> Entity;
    bool Open;
    float Scale;
    
    BirdTutorialGui(System::SharedPtr<Monocle::Entity> entity, Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<System::Object> info, const System::ArrayPtr<System::SharedPtr<System::Object>>& controls);
    
    void UpdateControlsSize();
    void Update() override;
    void Render() override;
    static System::SharedPtr<Monocle::VirtualButton> ButtonPromptToVirtualButton(BirdTutorialGui::ButtonPrompt prompt);
    
protected:

    virtual ~BirdTutorialGui();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Object> info;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Object>>> controls;
    float controlsWidth;
    float infoWidth;
    float infoHeight;
    float buttonPadding;
    Microsoft::Xna::Framework::Color bgColor;
    Microsoft::Xna::Framework::Color lineColor;
    Microsoft::Xna::Framework::Color textColor;
    
};

} // namespace Celeste


