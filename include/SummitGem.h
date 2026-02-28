#pragma once

#include "Monocle/Entity.h"
#include "EntityID.h"

namespace Celeste
{
class EntityData;
class Level;
class Player;
} // namespace Celeste
namespace Monocle
{
class Entity;
class ParticleType;
class Sprite;
class Wiggler;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000152 RID: 338
class SummitGem : public Monocle::Entity
{
    typedef SummitGem ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class BgFlash : public Monocle::Entity
    {
        typedef BgFlash ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        BgFlash();
        
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~BgFlash();
        
    private:
    
        float alpha;
        
    };
    
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Shatter;
    static System::ArrayPtr<Microsoft::Xna::Framework::Color> GemColors;
    int32_t GemID;
    EntityID GID;
    
    void _anonymous_method_0(System::SharedPtr<SummitGem> self, float f);
    
    SummitGem(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 position, EntityID gid);
    
    void Update() override;
    
protected:

    virtual ~SummitGem();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Wiggler> scaleWiggler;
    Microsoft::Xna::Framework::Vector2 moveWiggleDir;
    System::SharedPtr<Monocle::Wiggler> moveWiggler;
    float bounceSfxDelay;
    
    void OnPlayer(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> SmashRoutine(System::SharedPtr<Player> player, System::SharedPtr<Level> level);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


