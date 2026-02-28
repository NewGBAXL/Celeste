#pragma once

#include <system/array.h>
#include <cstdint>

#include "Backdrop.h"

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
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000215 RID: 533
class Tentacles : public Backdrop
{
    typedef Tentacles ThisType;
    typedef Backdrop BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Side
    {
        Right,
        Left,
        Top,
        Bottom
    };
    
    
private:

    class Tentacle : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Tentacle ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Length;
        float Offset;
        float Step;
        float Position;
        float Approach;
        float Width;
        
        Tentacle();
        
    };
    
    
public:

    Tentacles(Tentacles::Side side, Microsoft::Xna::Framework::Color color, float outwardsOffset);
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const int32_t NodesPerTentacle;
    Tentacles::Side side;
    float width;
    Microsoft::Xna::Framework::Vector2 origin;
    Microsoft::Xna::Framework::Vector2 outwards;
    float outwardsOffset;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> vertices;
    int32_t vertexCount;
    System::ArrayPtr<Tentacles::Tentacle> tentacles;
    int32_t tentacleCount;
    float hideTimer;
    
};

} // namespace Celeste


