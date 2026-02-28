#pragma once

#include <system/object.h>
#include <cstdint>

#include "Solid.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace Monocle
{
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

// Token: 0x0200014C RID: 332
class GlassBlock : public Solid
{
    typedef GlassBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Line : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Line ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 A;
        Microsoft::Xna::Framework::Vector2 B;
        
        Line(Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b);
        Line();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    GlassBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, bool sinks);
    GlassBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    
protected:

    virtual ~GlassBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool sinks;
    float startY;
    System::SharedPtr<System::Collections::Generic::List<GlassBlock::Line>> lines;
    Microsoft::Xna::Framework::Color lineColor;
    
    float Mod(float x, float m);
    void AddSide(Microsoft::Xna::Framework::Vector2 start, Microsoft::Xna::Framework::Vector2 normal, int32_t tiles);
    bool Open(Microsoft::Xna::Framework::Vector2 tile);
    
};

} // namespace Celeste


