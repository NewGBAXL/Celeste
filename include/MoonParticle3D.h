#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"
#include "Billboard.h"

namespace Celeste
{
class MountainModel;
} // namespace Celeste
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
namespace Monocle
{
class Entity;
class MTexture;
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

// Token: 0x02000247 RID: 583
class MoonParticle3D : public Monocle::Entity
{
    typedef MoonParticle3D ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Particle : public Billboard
    {
        typedef Particle ThisType;
        typedef Billboard BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector3 Center;
        Microsoft::Xna::Framework::Matrix Matrix;
        float Rotation;
        float Distance;
        float YOff;
        float Spd;
        
        Particle(System::SharedPtr<Monocle::MTexture> texture, Microsoft::Xna::Framework::Color color, Microsoft::Xna::Framework::Vector3 center, float size, Microsoft::Xna::Framework::Matrix matrix);
        
        void Update() override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    MoonParticle3D(System::SharedPtr<MountainModel> model, Microsoft::Xna::Framework::Vector3 center);
    
    void Update() override;
    
protected:

    virtual ~MoonParticle3D();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<MountainModel> model;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MoonParticle3D::Particle>>> particles;
    
};

} // namespace Celeste


