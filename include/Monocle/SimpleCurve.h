#pragma once

#include <system/object.h>
#include <cstdint>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft

namespace Monocle {

// Token: 0x02000134 RID: 308
class SimpleCurve : public System::Object, public System::Details::BoxableObjectBase
{
    typedef SimpleCurve ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 Begin;
    Microsoft::Xna::Framework::Vector2 End;
    Microsoft::Xna::Framework::Vector2 Control;
    
    SimpleCurve(Microsoft::Xna::Framework::Vector2 begin, Microsoft::Xna::Framework::Vector2 end, Microsoft::Xna::Framework::Vector2 control);
    
    void DoubleControl();
    Microsoft::Xna::Framework::Vector2 GetPoint(float percent);
    float GetLengthParametric(int32_t resolution);
    void Render(Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Color color, int32_t resolution);
    void Render(Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Color color, int32_t resolution, float thickness);
    void Render(Microsoft::Xna::Framework::Color color, int32_t resolution);
    void Render(Microsoft::Xna::Framework::Color color, int32_t resolution, float thickness);
    
    SimpleCurve();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Monocle


