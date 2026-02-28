#pragma once

#include <system/array.h>
#include <cstdint>

#include "Backdrop.h"

namespace Monocle
{
class MTexture;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002E5 RID: 741
class StarsBG : public Backdrop
{
    typedef StarsBG ThisType;
    typedef Backdrop BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Star : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Star ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        int32_t TextureSet;
        float Timer;
        float Rate;
        
        Star();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    StarsBG();
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const int32_t StarCount;
    System::ArrayPtr<StarsBG::Star> stars;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>>>> textures;
    float falling;
    Microsoft::Xna::Framework::Vector2 center;
    
};

} // namespace Celeste


