#pragma once

#include <system/string.h>

#include "Monocle/Tween.h"
#include "Monocle/Entity.h"
#include "CutsceneEntity.h"

namespace Celeste
{
class AngryOshiro;
class Level;
class Player;
class ResortRoofEnding;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Sprite;
class Tween;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000282 RID: 642
class CS03_Ending : public CutsceneEntity
{
    typedef CS03_Ending ThisType;
    typedef CutsceneEntity BaseType;
    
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
    
        float Alpha;
        
        BgFlash();
        
        void Render() override;
        
    protected:
    
        virtual ~BgFlash();
        
    };
    
    
public:

    static const System::String Flag;
    
    CS03_Ending(System::SharedPtr<ResortRoofEnding> roof, System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void Update() override;
    void _anonymous_method_0(System::SharedPtr<CS03_Ending> self, System::SharedPtr<Monocle::Tween> t);
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS03_Ending();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<ResortRoofEnding> roof;
    System::SharedPtr<AngryOshiro> angryOshiro;
    System::SharedPtr<Player> player;
    System::SharedPtr<Monocle::Entity> oshiro;
    System::SharedPtr<Monocle::Sprite> oshiroSprite;
    System::SharedPtr<FMOD::Studio::EventInstance> smashSfx;
    bool smashRumble;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> OshiroTurns();
    System::SharedPtr<System::Collections::IEnumerator> MoveGhostTo(Microsoft::Xna::Framework::Vector2 target);
    System::SharedPtr<System::Collections::IEnumerator> GhostSmash();
    System::SharedPtr<System::Collections::IEnumerator> GhostSmash(float topDelay, bool final);
    System::SharedPtr<System::Collections::IEnumerator> RunPlayerRight();
    
};

} // namespace Celeste


