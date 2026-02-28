#pragma once

#include "Monocle/Scene.h"

namespace Monocle
{
class Scene;
class Sprite;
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

// Token: 0x020002F6 RID: 758
class PreviewPortrait : public Monocle::Scene
{
    typedef PreviewPortrait ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 get_Mouse();
    
    PreviewPortrait(float scroll = 64.f);
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~PreviewPortrait();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> animation;
    System::SharedPtr<System::Collections::Generic::List<System::String>> options;
    System::SharedPtr<System::Collections::Generic::List<System::String>> animations;
    Microsoft::Xna::Framework::Vector2 topleft;
    System::String currentPortrait;
    
    bool MouseOverOption(int32_t i);
    
};

} // namespace Celeste


