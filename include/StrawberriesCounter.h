#pragma once

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class MTexture;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002F0 RID: 752
class StrawberriesCounter : public Monocle::Component
{
    typedef StrawberriesCounter ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t get_Amount();
    void set_Amount(int32_t value);
    int32_t get_OutOf();
    void set_OutOf(int32_t value);
    bool get_ShowOutOf();
    void set_ShowOutOf(bool value);
    float get_FullHeight();
    Microsoft::Xna::Framework::Vector2 get_RenderPosition();
    
    static Microsoft::Xna::Framework::Color FlashColor;
    bool Golden;
    Microsoft::Xna::Framework::Vector2 Position;
    bool CenteredX;
    bool CanWiggle;
    float Scale;
    float Stroke;
    float Rotation;
    Microsoft::Xna::Framework::Color Color;
    Microsoft::Xna::Framework::Color OutOfColor;
    bool OverworldSfx;
    
    StrawberriesCounter(bool centeredX, int32_t amount, int32_t outOf = 0, bool showOutOf = false);
    
    void Wiggle();
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const int32_t IconWidth;
    int32_t amount;
    int32_t outOf;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    float flashTimer;
    System::String sAmount;
    System::String sOutOf;
    System::SharedPtr<Monocle::MTexture> x;
    bool showOutOf;
    
    void UpdateStrings();
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


