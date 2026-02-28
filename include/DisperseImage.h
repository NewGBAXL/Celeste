#pragma once

#include <system/object.h>

#include "Monocle/Entity.h"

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

// Token: 0x020001F6 RID: 502
class DisperseImage : public Monocle::Entity
{
    typedef DisperseImage ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Particle : public System::Object
    {
        typedef Particle ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        Microsoft::Xna::Framework::Vector2 Direction;
        float Speed;
        float Sin;
        float Alpha;
        float Percent;
        float Duration;
        System::SharedPtr<Monocle::MTexture> Image;
        
        Particle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    DisperseImage(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 direction, Microsoft::Xna::Framework::Vector2 origin, Microsoft::Xna::Framework::Vector2 scale, System::SharedPtr<Monocle::MTexture> texture);
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~DisperseImage();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<DisperseImage::Particle>>> particles;
    Microsoft::Xna::Framework::Vector2 scale;
    
};

} // namespace Celeste


