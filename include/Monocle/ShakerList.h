#pragma once

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000100 RID: 256
class ShakerList : public Component
{
    typedef ShakerList ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_On();
    void set_On(bool value);
    
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> Values;
    float Interval;
    float Timer;
    bool RemoveOnFinish;
    System::Action<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>> OnShake;
    
    ShakerList(int32_t length, bool on = true, System::Action<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>> onShake = nullptr);
    ShakerList(int32_t length, float time, bool removeOnFinish, System::Action<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>> onShake = nullptr);
    
    System::SharedPtr<ShakerList> ShakeFor(float seconds, bool removeOnFinish);
    void Update() override;
    
protected:

    virtual ~ShakerList();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool on;
    
};

} // namespace Monocle


