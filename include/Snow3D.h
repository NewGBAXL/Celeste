#pragma once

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
class BoundingFrustum;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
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

// Token: 0x02000248 RID: 584
class Snow3D : public Monocle::Entity
{
    typedef Snow3D ThisType;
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
    
        System::SharedPtr<Snow3D> Manager;
        Microsoft::Xna::Framework::Vector2 Float;
        float Percent;
        float Duration;
        float Speed;
        
        Particle(System::SharedPtr<Snow3D> manager, float size);
        
        void ResetPosition();
        void Reset(float percent = 0.f);
        void Update() override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        float size;
        
        bool InView();
        bool InLastView();
        
    };
    
    
public:

    Snow3D(System::SharedPtr<MountainModel> model);
    
    void Update() override;
    
protected:

    virtual ~Snow3D();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::ArrayPtr<Microsoft::Xna::Framework::Color> alphas;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Snow3D::Particle>>> particles;
    System::SharedPtr<Microsoft::Xna::Framework::BoundingFrustum> Frustum;
    System::SharedPtr<Microsoft::Xna::Framework::BoundingFrustum> LastFrustum;
    System::SharedPtr<MountainModel> Model;
    float Range;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


