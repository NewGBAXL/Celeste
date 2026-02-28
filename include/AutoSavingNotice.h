#pragma once

#include <system/string.h>

#include "Monocle/Renderer.h"

namespace Monocle
{
class Scene;
class Sprite;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000231 RID: 561
class AutoSavingNotice : public Monocle::Renderer
{
    typedef AutoSavingNotice ThisType;
    typedef Monocle::Renderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static Microsoft::Xna::Framework::Color TextColor;
    bool Display;
    bool StillVisible;
    bool ForceClose;
    
    void _anonymous_method_0(System::SharedPtr<AutoSavingNotice> self, float f);
    
    AutoSavingNotice();
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const System::String title;
    static const System::String desc;
    static const float duration;
    float ease;
    float timer;
    System::SharedPtr<Monocle::Sprite> icon;
    float startTimer;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    
};

} // namespace Celeste


