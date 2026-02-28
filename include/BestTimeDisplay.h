#pragma once

#include <system/timespan.h>
#include <system/string.h>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class MTexture;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002EC RID: 748
class BestTimeDisplay : public Monocle::Component
{
    typedef BestTimeDisplay ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Modes
    {
        Best,
        BestFullClear,
        Current
    };
    
    
public:

    System::TimeSpan get_Time();
    void set_Time(System::TimeSpan value);
    Microsoft::Xna::Framework::Vector2 get_RenderPosition();
    bool get_WillRender();
    
    Microsoft::Xna::Framework::Vector2 Position;
    
    BestTimeDisplay(BestTimeDisplay::Modes mode, System::TimeSpan time);
    
    void Wiggle();
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static Microsoft::Xna::Framework::Color IconColor;
    static Microsoft::Xna::Framework::Color FullClearColor;
    System::TimeSpan time;
    System::String sTime;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<Monocle::MTexture> icon;
    float flashTimer;
    Microsoft::Xna::Framework::Color iconColor;
    
    void UpdateString();
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


