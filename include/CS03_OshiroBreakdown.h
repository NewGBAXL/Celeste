#pragma once

#include <system/string.h>
#include <cstdint>

#include "CutsceneEntity.h"

namespace Celeste
{
class DustStaticSpinner;
class Level;
class NPC;
class Player;
} // namespace Celeste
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

// Token: 0x02000263 RID: 611
class CS03_OshiroBreakdown : public CutsceneEntity
{
    typedef CS03_OshiroBreakdown ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS03_OshiroBreakdown(System::SharedPtr<Player> player, System::SharedPtr<NPC> oshiro);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS03_OshiroBreakdown();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const int32_t PlayerWalkTo;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<DustStaticSpinner>>> creatures;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> creatureHomes;
    System::SharedPtr<NPC> oshiro;
    System::SharedPtr<Player> player;
    Microsoft::Xna::Framework::Vector2 origin;
    static const int32_t DustAmountA;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> PanCamera(float to);
    System::SharedPtr<System::Collections::IEnumerator> WalkLeft();
    System::SharedPtr<System::Collections::IEnumerator> WalkRight();
    System::SharedPtr<System::Collections::IEnumerator> CreateDustA();
    System::SharedPtr<System::Collections::IEnumerator> CreateDustB();
    System::SharedPtr<System::Collections::IEnumerator> MoveDust(System::SharedPtr<DustStaticSpinner> creature, Microsoft::Xna::Framework::Vector2 to);
    
};

} // namespace Celeste


