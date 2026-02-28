#pragma once

#include <system/array.h>
#include <cstdint>

#include "Backdrop.h"

namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x0200020E RID: 526
class Godrays : public Backdrop
{
    typedef Godrays ThisType;
    typedef Backdrop BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Ray : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Ray ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float X;
        float Y;
        float Percent;
        float Duration;
        float Width;
        float Length;
        
        void Reset();
        
        Ray();
        
    };
    
    
public:

    Godrays();
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const int32_t RayCount;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> vertices;
    int32_t vertexCount;
    Microsoft::Xna::Framework::Color rayColor;
    System::ArrayPtr<Godrays::Ray> rays;
    float fade;
    
    float Mod(float x, float m);
    
};

} // namespace Celeste


