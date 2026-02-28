#pragma once

#include <system/array.h>
#include <cstdint>

namespace Monocle
{
class MTexture;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200020B RID: 523
class AnimatedTilesBank : public System::Object
{
    typedef AnimatedTilesBank ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Animation : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Animation ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t ID;
        System::String Name;
        float Delay;
        Microsoft::Xna::Framework::Vector2 Offset;
        Microsoft::Xna::Framework::Vector2 Origin;
        System::ArrayPtr<System::SharedPtr<Monocle::MTexture>> Frames;
        
        Animation();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, AnimatedTilesBank::Animation>> AnimationsByName;
    System::SharedPtr<System::Collections::Generic::List<AnimatedTilesBank::Animation>> Animations;
    
    void Add(System::String name, float delay, Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Vector2 origin, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> textures);
    
    AnimatedTilesBank();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


