#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Player;
} // namespace Celeste
namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000198 RID: 408
class RotateSpinner : public Monocle::Entity
{
    typedef RotateSpinner ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float get_Angle();
    bool get_Clockwise();
    
    bool Moving;
    
    void _anonymous_method_0(System::SharedPtr<RotateSpinner> self, Microsoft::Xna::Framework::Vector2 v);
    void _anonymous_method_1(System::SharedPtr<RotateSpinner> self);
    
    RotateSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    virtual void OnPlayer(System::SharedPtr<Player> player);
    
protected:

    virtual ~RotateSpinner();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Clockwise;
    
    void set_Clockwise(bool value);
    
    static const float RotationTime;
    Microsoft::Xna::Framework::Vector2 center;
    float rotationPercent;
    float length;
    bool fallOutOfScreen;
    
    float Easer(float v);
    float EaserInverse(float v);
    
};

} // namespace Celeste


