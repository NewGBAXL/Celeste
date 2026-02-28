#pragma once

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Monocle {

// Token: 0x020000FF RID: 255
class Shaker : public Component
{
    typedef Shaker ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_On();
    void set_On(bool value);
    
    Microsoft::Xna::Framework::Vector2 Value;
    float Interval;
    float Timer;
    bool RemoveOnFinish;
    System::Action<Microsoft::Xna::Framework::Vector2> OnShake;
    
    Shaker(bool on = true, System::Action<Microsoft::Xna::Framework::Vector2> onShake = nullptr);
    Shaker(float time, bool removeOnFinish, System::Action<Microsoft::Xna::Framework::Vector2> onShake = nullptr);
    
    System::SharedPtr<Shaker> ShakeFor(float seconds, bool removeOnFinish);
    void Update() override;
    
protected:

    virtual ~Shaker();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool on;
    
};

} // namespace Monocle


