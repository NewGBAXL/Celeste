#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class StrawberriesCounter;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002E1 RID: 737
class TotalStrawberriesDisplay : public Monocle::Entity
{
    typedef TotalStrawberriesDisplay ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static Microsoft::Xna::Framework::Color FlashColor;
    float DrawLerp;
    
    TotalStrawberriesDisplay();
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~TotalStrawberriesDisplay();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float NumberUpdateDelay;
    static const float ComboUpdateDelay;
    static const float AfterUpdateDelay;
    static const float LerpInSpeed;
    static const float LerpOutSpeed;
    System::SharedPtr<Monocle::MTexture> bg;
    float strawberriesUpdateTimer;
    float strawberriesWaitTimer;
    System::SharedPtr<StrawberriesCounter> strawberries;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


