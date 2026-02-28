#pragma once

#include <system/nullable.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class Level;
class Player;
class Session;
class SoundSource;
class TalkComponent;
class VertexLight;
} // namespace Celeste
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
class Entity;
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

// Token: 0x02000268 RID: 616
class NPC : public Monocle::Entity
{
    typedef NPC ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Celeste::Session> get_Session();
    
    static const System::String MetTheo;
    static const System::String TheoKnowsName;
    static const float TheoMaxSpeed;
    System::SharedPtr<Monocle::Sprite> Sprite;
    System::SharedPtr<TalkComponent> Talker;
    System::SharedPtr<VertexLight> Light;
    System::SharedPtr<Celeste::Level> Level;
    System::SharedPtr<SoundSource> PhoneTapSfx;
    float Maxspeed;
    System::String MoveAnim;
    System::String IdleAnim;
    bool MoveY;
    bool UpdateLight;
    
    NPC(Microsoft::Xna::Framework::Vector2 position);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void _anonymous_method_0(System::SharedPtr<NPC> self, System::String anim);
    void SetupTheoSpriteSounds();
    void _anonymous_method_1(System::SharedPtr<NPC> self, System::String anim);
    void SetupGrannySpriteSounds();
    System::SharedPtr<System::Collections::IEnumerator> PlayerApproachRightSide(System::SharedPtr<Player> player, bool turnToFace = true, System::Nullable<float> spacing = nullptr);
    System::SharedPtr<System::Collections::IEnumerator> PlayerApproachLeftSide(System::SharedPtr<Player> player, bool turnToFace = true, System::Nullable<float> spacing = nullptr);
    System::SharedPtr<System::Collections::IEnumerator> PlayerApproach(System::SharedPtr<Player> player, bool turnToFace = true, System::Nullable<float> spacing = nullptr, System::Nullable<int32_t> side = nullptr);
    System::SharedPtr<System::Collections::IEnumerator> PlayerApproach48px();
    System::SharedPtr<System::Collections::IEnumerator> PlayerLeave(System::SharedPtr<Player> player, System::Nullable<float> to = nullptr);
    System::SharedPtr<System::Collections::IEnumerator> MoveTo(Microsoft::Xna::Framework::Vector2 target, bool fadeIn = false, System::Nullable<int32_t> turnAtEndTo = nullptr, bool removeAtEnd = false);
    void MoveToAndRemove(Microsoft::Xna::Framework::Vector2 target);
    
protected:

    virtual ~NPC();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Entity>>> temp;
    
};

} // namespace Celeste


