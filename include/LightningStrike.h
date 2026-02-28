#pragma once

#include <system/object.h>
#include <cstdint>

#include "Monocle/Entity.h"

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
class IEnumerator;
} // namespace Collections
class Random;
} // namespace System

namespace Celeste {

// Token: 0x020001F9 RID: 505
class LightningStrike : public Monocle::Entity
{
    typedef LightningStrike ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Node : public System::Object
    {
        typedef Node ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        float Size;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LightningStrike::Node>>> Children;
        
        Node(float x, float y, float size);
        Node(Microsoft::Xna::Framework::Vector2 position, float size);
        
        void Wiggle(System::SharedPtr<System::Random> rand);
        void Render(Microsoft::Xna::Framework::Vector2 offset, float scale);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    LightningStrike(Microsoft::Xna::Framework::Vector2 position, int32_t seed, float height, float delay = 0.f);
    
    void Render() override;
    
protected:

    virtual ~LightningStrike();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool on;
    float scale;
    System::SharedPtr<System::Random> rand;
    float strikeHeight;
    System::SharedPtr<LightningStrike::Node> strike;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine(float delay);
    void GenerateStikeNodes(int32_t direction, float size, System::SharedPtr<LightningStrike::Node> parent = nullptr);
    
};

} // namespace Celeste


