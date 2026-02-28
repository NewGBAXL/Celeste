#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"
#include "Monocle/Component.h"

namespace Celeste
{
enum class CrystalColor;
class EntityData;
class Holdable;
class Player;
class Solid;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Component;
class Entity;
class ParticleType;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200019B RID: 411
class CrystalStaticSpinner : public Monocle::Entity
{
    typedef CrystalStaticSpinner ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class CoreModeListener : public Monocle::Component
    {
        typedef CoreModeListener ThisType;
        typedef Monocle::Component BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<CrystalStaticSpinner> Parent;
        
        CoreModeListener(System::SharedPtr<CrystalStaticSpinner> parent);
        
        void Update() override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Border : public Monocle::Entity
    {
        typedef Border ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Border(System::SharedPtr<Monocle::Entity> parent, System::SharedPtr<Monocle::Entity> filler);
        
        void Render() override;
        
    protected:
    
        virtual ~Border();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::ArrayPtr<System::SharedPtr<Monocle::Entity>> drawing;
        
        void DrawBorder(System::SharedPtr<Monocle::Entity> entity);
        
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Move;
    static const float ParticleInterval;
    bool AttachToSolid;
    
    CrystalStaticSpinner(Microsoft::Xna::Framework::Vector2 position, bool attachToSolid, CrystalColor color);
    CrystalStaticSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, CrystalColor color);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void ForceInstantiate();
    void Update() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void Destroy(bool boss = false);
    
protected:

    virtual ~CrystalStaticSpinner();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::SharedPtr<System::Collections::Generic::Dictionary<CrystalColor, System::String>> fgTextureLookup;
    static System::SharedPtr<System::Collections::Generic::Dictionary<CrystalColor, System::String>> bgTextureLookup;
    System::SharedPtr<Monocle::Entity> filler;
    System::SharedPtr<CrystalStaticSpinner::Border> border;
    float offset;
    bool expanded;
    int32_t randomSeed;
    CrystalColor color;
    
    void UpdateHue();
    bool InView();
    void CreateSprites();
    void AddSprite(Microsoft::Xna::Framework::Vector2 offset);
    bool SolidCheck(Microsoft::Xna::Framework::Vector2 position);
    void ClearSprites();
    void OnShake(Microsoft::Xna::Framework::Vector2 pos);
    bool IsRiding(System::SharedPtr<Solid> solid);
    void OnPlayer(System::SharedPtr<Player> player);
    void OnHoldable(System::SharedPtr<Holdable> h);
    Microsoft::Xna::Framework::Color GetHue(Microsoft::Xna::Framework::Vector2 position);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


