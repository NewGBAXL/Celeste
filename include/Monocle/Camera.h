#pragma once

#include <system/string.h>
#include <cstdint>

namespace Monocle {

// Token: 0x02000123 RID: 291
class Camera : public System::Object
{
    typedef Camera ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Matrix get_Matrix();
    Microsoft::Xna::Framework::Matrix get_Inverse();
    Microsoft::Xna::Framework::Vector2 get_Position();
    void set_Position(Microsoft::Xna::Framework::Vector2 value);
    Microsoft::Xna::Framework::Vector2 get_Origin();
    void set_Origin(Microsoft::Xna::Framework::Vector2 value);
    float get_X();
    void set_X(float value);
    float get_Y();
    void set_Y(float value);
    float get_Zoom();
    void set_Zoom(float value);
    float get_Angle();
    void set_Angle(float value);
    float get_Left();
    void set_Left(float value);
    float get_Right();
    void set_Right(float value);
    float get_Top();
    void set_Top(float value);
    float get_Bottom();
    void set_Bottom(float value);
    
    Microsoft::Xna::Framework::Graphics::Viewport Viewport;
    
    Camera();
    Camera(int32_t width, int32_t height);
    
    void CopyFrom(System::SharedPtr<Camera> other);
    void CenterOrigin();
    void RoundPosition();
    Microsoft::Xna::Framework::Vector2 ScreenToCamera(Microsoft::Xna::Framework::Vector2 position);
    Microsoft::Xna::Framework::Vector2 CameraToScreen(Microsoft::Xna::Framework::Vector2 position);
    void Approach(Microsoft::Xna::Framework::Vector2 position, float ease);
    void Approach(Microsoft::Xna::Framework::Vector2 position, float ease, float maxDistance);
    System::String ToString() const override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Matrix matrix;
    Microsoft::Xna::Framework::Matrix inverse;
    bool changed;
    Microsoft::Xna::Framework::Vector2 position;
    Microsoft::Xna::Framework::Vector2 zoom;
    Microsoft::Xna::Framework::Vector2 origin;
    float angle;
    
    System::String ToString_NonConst();
    void UpdateMatrices();
    
};

} // namespace Monocle


