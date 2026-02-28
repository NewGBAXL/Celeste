#pragma once

#include <system/shared_ptr.h>

#include "NPC.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class Player;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Image;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000270 RID: 624
class NPC03_Theo_Escaping : public NPC
{
    typedef NPC03_Theo_Escaping ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Grate : public Monocle::Entity
    {
        typedef Grate ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Monocle::Image> Sprite;
        
        Grate(Microsoft::Xna::Framework::Vector2 position);
        
        void Fall();
        void Update() override;
        
    protected:
    
        virtual ~Grate();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        Microsoft::Xna::Framework::Vector2 speed;
        bool falling;
        float alpha;
        
    };
    
    
public:

    System::SharedPtr<NPC03_Theo_Escaping::Grate> grate;
    
    NPC03_Theo_Escaping(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void CrawlUntilOut();
    
protected:

    virtual ~NPC03_Theo_Escaping();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool talked;
    System::SharedPtr<VertexLight> light;
    
    void Talk(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> CrawlUntilOutRoutine();
    
};

} // namespace Celeste


