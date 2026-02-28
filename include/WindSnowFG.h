#pragma once

#include <system/array.h>

#include "Backdrop.h"

namespace Monocle
{
class Scene;
class SineWave;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002E6 RID: 742
class WindSnowFG : public Backdrop
{
    typedef WindSnowFG ThisType;
    typedef Backdrop BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 CameraOffset;
    float Alpha;
    
    WindSnowFG();
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> positions;
    System::ArrayPtr<System::SharedPtr<Monocle::SineWave>> sines;
    Microsoft::Xna::Framework::Vector2 scale;
    float rotation;
    float loopWidth;
    float loopHeight;
    float visibleFade;
    
};

} // namespace Celeste


