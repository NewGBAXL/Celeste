#pragma once

#include <system/array.h>
#include <cstdint>

#include "Backdrop.h"

namespace Monocle
{
class MTexture;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001F2 RID: 498
class Planets : public Backdrop
{
    typedef Planets ThisType;
    typedef Backdrop BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Planet : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Planet ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Monocle::MTexture> Texture;
        Microsoft::Xna::Framework::Vector2 Position;
        
        Planet();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static const int32_t MapWidth;
    static const int32_t MapHeight;
    
    Planets(int32_t count, System::String size);
    
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<Planets::Planet> planets;
    
    float Mod(float x, float m);
    
};

} // namespace Celeste


