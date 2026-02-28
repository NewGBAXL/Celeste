#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Player;
} // namespace Celeste
namespace Monocle
{
class Entity;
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

// Token: 0x020001C6 RID: 454
class ReflectionTentacles : public Monocle::Entity
{
    typedef ReflectionTentacles ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Tentacle : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Tentacle ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        float Width;
        float Length;
        float Approach;
        float WaveOffset;
        int32_t TexIndex;
        int32_t FillerTexIndex;
        Microsoft::Xna::Framework::Vector2 LerpPositionFrom;
        float LerpPercent;
        float LerpDuration;
        
        Tentacle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    int32_t Index;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> Nodes;
    
    ReflectionTentacles();
    ReflectionTentacles(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Create(float fearDistance, int32_t slideUntilIndex, int32_t layer, System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> startNodes);
    void Retreat();
    void Update() override;
    void SnapTentacles();
    void Render() override;
    
protected:

    virtual ~ReflectionTentacles();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 outwards;
    Microsoft::Xna::Framework::Vector2 lastOutwards;
    float ease;
    Microsoft::Xna::Framework::Vector2 p;
    System::SharedPtr<Player> player;
    float fearDistance;
    float offset;
    bool createdFromLevel;
    int32_t slideUntilIndex;
    int32_t layer;
    static const int32_t NodesPerTentacle;
    System::ArrayPtr<ReflectionTentacles::Tentacle> tentacles;
    int32_t tentacleCount;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> vertices;
    int32_t vertexCount;
    Microsoft::Xna::Framework::Color color;
    float soundDelay;
    System::SharedPtr<System::Collections::Generic::List<System::ArrayPtr<System::SharedPtr<Monocle::MTexture>>>> arms;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> fillers;
    
    Microsoft::Xna::Framework::Vector2 TargetTentaclePosition(ReflectionTentacles::Tentacle tentacle, Microsoft::Xna::Framework::Vector2 position, float along);
    void MoveTentacles(Microsoft::Xna::Framework::Vector2 pos);
    void UpdateVertices();
    void Quad(int32_t& n, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, Microsoft::Xna::Framework::Vector2 c, Microsoft::Xna::Framework::Vector2 d, System::SharedPtr<Monocle::MTexture> subtexture = nullptr);
    
};

} // namespace Celeste


