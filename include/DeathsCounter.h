#pragma once

#include <system/string.h>
#include <cstdint>

#include "Monocle/Component.h"

namespace Celeste
{
enum class AreaMode;
} // namespace Celeste
namespace Monocle
{
class Component;
class MTexture;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002ED RID: 749
class DeathsCounter : public Monocle::Component
{
    typedef DeathsCounter ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t get_Amount();
    void set_Amount(int32_t value);
    int32_t get_MinDigits();
    void set_MinDigits(int32_t value);
    Microsoft::Xna::Framework::Vector2 get_RenderPosition();
    
    Microsoft::Xna::Framework::Vector2 Position;
    bool CenteredX;
    bool CanWiggle;
    float Alpha;
    float Scale;
    float Stroke;
    Microsoft::Xna::Framework::Color Color;
    
    DeathsCounter(AreaMode mode, bool centeredX, int32_t amount, int32_t minDigits = 0);
    
    void SetMode(AreaMode mode);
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
    int32_t minDigits;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<Monocle::Wiggler> iconWiggler;
    float flashTimer;
    System::String sAmount;
    System::SharedPtr<Monocle::MTexture> icon;
    System::SharedPtr<Monocle::MTexture> x;
    
    void UpdateString();
    
};

} // namespace Celeste


