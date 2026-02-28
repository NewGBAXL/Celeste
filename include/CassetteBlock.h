#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Solid.h"
#include "Monocle/Entity.h"
#include "EntityID.h"

namespace Celeste
{
class EntityData;
class LightOcclude;
} // namespace Celeste
namespace Monocle
{
class Image;
class MTexture;
class Scene;
class Wiggler;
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

// Token: 0x02000142 RID: 322
class CassetteBlock : public Solid
{
    typedef CassetteBlock ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Modes
    {
        Solid,
        Leaving,
        Disabled,
        Returning
    };
    
    
private:

    class BoxSide : public Monocle::Entity
    {
        typedef BoxSide ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        BoxSide(System::SharedPtr<CassetteBlock> block, Microsoft::Xna::Framework::Color color);
        
        void Render() override;
        
    protected:
    
        virtual ~BoxSide();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<CassetteBlock> block;
        Microsoft::Xna::Framework::Color color;
        
    };
    
    
public:

    int32_t Index;
    float Tempo;
    bool Activated;
    CassetteBlock::Modes Mode;
    EntityID ID;
    
    CassetteBlock(Microsoft::Xna::Framework::Vector2 position, EntityID id, float width, float height, int32_t index, float tempo);
    CassetteBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    bool BlockedCheck();
    void SetActivatedSilently(bool activated);
    void Finish();
    void WillToggle();
    
protected:

    virtual ~CassetteBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t blockHeight;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<CassetteBlock>>> group;
    bool groupLeader;
    Microsoft::Xna::Framework::Vector2 groupOrigin;
    Microsoft::Xna::Framework::Color color;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> pressed;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> solid;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> all;
    System::SharedPtr<LightOcclude> occluder;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    Microsoft::Xna::Framework::Vector2 wigglerScaler;
    System::SharedPtr<CassetteBlock::BoxSide> side;
    
    void FindInGroup(System::SharedPtr<CassetteBlock> block);
    bool CheckForSame(float x, float y);
    void SetImage(float x, float y, int32_t tx, int32_t ty);
    System::SharedPtr<Monocle::Image> CreateImage(float x, float y, int32_t tx, int32_t ty, System::SharedPtr<Monocle::MTexture> tex);
    void UpdateVisualState();
    void ShiftSize(int32_t amount);
    bool TryActorWiggleUp(System::SharedPtr<Monocle::Entity> actor);
    
};

} // namespace Celeste


