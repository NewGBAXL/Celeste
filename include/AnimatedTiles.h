#pragma once

#include <system/object.h>
#include <cstdint>

#include "Monocle/Component.h"

namespace Celeste
{
class AnimatedTilesBank;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Rectangle;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Camera;
class Component;
template <typename> class VirtualMap;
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
class String;
} // namespace System

namespace Celeste {

// Token: 0x0200020C RID: 524
class AnimatedTiles : public Monocle::Component
{
    typedef AnimatedTiles ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Tile : public System::Object
    {
        typedef Tile ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t AnimationID;
        float Frame;
        Microsoft::Xna::Framework::Vector2 Scale;
        
        Tile();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    System::SharedPtr<Monocle::Camera> ClipCamera;
    Microsoft::Xna::Framework::Vector2 Position;
    Microsoft::Xna::Framework::Color Color;
    float Alpha;
    System::SharedPtr<AnimatedTilesBank> Bank;
    
    AnimatedTiles(int32_t columns, int32_t rows, System::SharedPtr<AnimatedTilesBank> bank);
    
    void Set(int32_t x, int32_t y, System::String name, float scaleX = 1.f, float scaleY = 1.f);
    Microsoft::Xna::Framework::Rectangle GetClippedRenderTiles(int32_t extend);
    void Update() override;
    void Render() override;
    void RenderAt(Microsoft::Xna::Framework::Vector2 position);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::VirtualMap<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AnimatedTiles::Tile>>>>> tiles;
    
};

} // namespace Celeste


