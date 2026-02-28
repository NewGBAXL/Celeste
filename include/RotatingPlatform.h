#pragma once

#include "JumpThru.h"

namespace Celeste {

// Token: 0x02000326 RID: 806
class RotatingPlatform : public JumpThru
{
    typedef RotatingPlatform ThisType;
    typedef JumpThru BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RotatingPlatform(Microsoft::Xna::Framework::Vector2 position, int32_t width, Microsoft::Xna::Framework::Vector2 center, bool clockwise);
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~RotatingPlatform();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float RotateSpeed;
    Microsoft::Xna::Framework::Vector2 center;
    bool clockwise;
    float length;
    float currentAngle;
    
};

} // namespace Celeste


