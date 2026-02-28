#pragma once

#include "NPC.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class Level;
class Player;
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

// Token: 0x02000271 RID: 625
class NPC03_Theo_Vents : public NPC
{
    typedef NPC03_Theo_Vents ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Grate : public Monocle::Entity
    {
        typedef Grate ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Grate(Microsoft::Xna::Framework::Vector2 position);
        
        void Shake();
        void Fall();
        void Update() override;
        
    protected:
    
        virtual ~Grate();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<Monocle::Image> sprite;
        float shake;
        Microsoft::Xna::Framework::Vector2 speed;
        bool falling;
        float alpha;
        
    };
    
    
public:

    NPC03_Theo_Vents(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~NPC03_Theo_Vents();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const System::String AppeardFlag;
    static const System::String TalkedFlag;
    static const int32_t SpriteAppearY;
    float particleDelay;
    bool appeared;
    System::SharedPtr<NPC03_Theo_Vents::Grate> grate;
    
    System::SharedPtr<System::Collections::IEnumerator> Appear();
    void OnTalk(System::SharedPtr<Player> player);
    System::SharedPtr<System::Collections::IEnumerator> Talk(System::SharedPtr<Player> player);
    void OnTalkEnd(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> Disappear();
    
};

} // namespace Celeste


