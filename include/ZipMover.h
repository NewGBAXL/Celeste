#pragma once

#include <system/nullable.h>

#include "Solid.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class MTexture;
class ParticleType;
class Scene;
class Sprite;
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
} // namespace System

namespace Celeste {

// Token: 0x02000357 RID: 855
class ZipMover : public Solid
{
    typedef ZipMover ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Themes
    {
        Normal,
        Moon
    };
    
    
private:

    class ZipMoverPathRenderer : public Monocle::Entity
    {
        typedef ZipMoverPathRenderer ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Celeste::ZipMover> ZipMover;
        
        ZipMoverPathRenderer(System::SharedPtr<Celeste::ZipMover> zipMover);
        
        void CreateSparks();
        void Render() override;
        
    protected:
    
        virtual ~ZipMoverPathRenderer();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<Monocle::MTexture> cog;
        Microsoft::Xna::Framework::Vector2 from;
        Microsoft::Xna::Framework::Vector2 to;
        Microsoft::Xna::Framework::Vector2 sparkAdd;
        float sparkDirFromA;
        float sparkDirFromB;
        float sparkDirToA;
        float sparkDirToB;
        
        void DrawCogs(Microsoft::Xna::Framework::Vector2 offset, System::Nullable<Microsoft::Xna::Framework::Color> colorOverride = nullptr);
        
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Scrape;
    static System::SharedPtr<Monocle::ParticleType> P_Sparks;
    
    ZipMover(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height, Microsoft::Xna::Framework::Vector2 target, ZipMover::Themes theme);
    ZipMover(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~ZipMover();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    ZipMover::Themes theme;
    System::ArrayPtr<std::vector<System::SharedPtr<Monocle::MTexture>>> edges;
    System::SharedPtr<Monocle::Sprite> streetlight;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<ZipMover::ZipMoverPathRenderer> pathRenderer;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> innerCogs;
    System::SharedPtr<Monocle::MTexture> temp;
    bool drawBlackBorder;
    Microsoft::Xna::Framework::Vector2 start;
    Microsoft::Xna::Framework::Vector2 target;
    float percent;
    static Microsoft::Xna::Framework::Color ropeColor;
    static Microsoft::Xna::Framework::Color ropeLightColor;
    System::SharedPtr<SoundSource> sfx;
    
    void ScrapeParticlesCheck(Microsoft::Xna::Framework::Vector2 to);
    System::SharedPtr<System::Collections::IEnumerator> Sequence();
    float mod(float x, float m);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


