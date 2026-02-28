#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Monocle/Entity.h"
#include "FancyText.h"

namespace Celeste
{
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class Entity;
class MTexture;
class Scene;
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
class String;
} // namespace System

namespace Celeste {

// Token: 0x0200020A RID: 522
class MiniTextbox : public Monocle::Entity
{
    typedef MiniTextbox ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static bool get_Displayed();
    
    static const float TextScale;
    static const float BoxWidth;
    static const float BoxHeight;
    static const float HudElementHeight;
    
    void _anonymous_method_0(System::SharedPtr<MiniTextbox> self);
    
    MiniTextbox(System::String dialogId);
    
    void Update() override;
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~MiniTextbox();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t index;
    System::SharedPtr<FancyText::Text> text;
    System::SharedPtr<Monocle::MTexture> box;
    float ease;
    bool closing;
    System::SharedPtr<Monocle::Coroutine> routine;
    System::SharedPtr<Monocle::Sprite> portrait;
    System::SharedPtr<FancyText::Portrait> portraitData;
    float portraitSize;
    float portraitScale;
    System::SharedPtr<SoundSource> talkerSfx;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    System::SharedPtr<System::Collections::IEnumerator> Close();
    
};

} // namespace Celeste


