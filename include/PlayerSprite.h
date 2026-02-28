#pragma once

#include "Monocle/Sprite.h"

namespace Celeste
{
class PlayerAnimMetadata;
enum class PlayerSpriteMode;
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

// Token: 0x02000364 RID: 868
class PlayerSprite : public Monocle::Sprite
{
    typedef PlayerSprite ThisType;
    typedef Monocle::Sprite BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    PlayerSpriteMode get_Mode();
    Microsoft::Xna::Framework::Vector2 get_HairOffset();
    float get_CarryYOffset();
    int32_t get_HairFrame();
    bool get_HasHair();
    bool get_Running();
    bool get_DreamDashing();
    
    static const System::String Idle;
    static const System::String Shaking;
    static const System::String FrontEdge;
    static const System::String LookUp;
    static const System::String Walk;
    static const System::String RunSlow;
    static const System::String RunFast;
    static const System::String RunWind;
    static const System::String RunStumble;
    static const System::String JumpSlow;
    static const System::String FallSlow;
    static const System::String Fall;
    static const System::String JumpFast;
    static const System::String FallFast;
    static const System::String FallBig;
    static const System::String LandInPose;
    static const System::String Tired;
    static const System::String TiredStill;
    static const System::String WallSlide;
    static const System::String ClimbUp;
    static const System::String ClimbDown;
    static const System::String ClimbLookBackStart;
    static const System::String ClimbLookBack;
    static const System::String Dangling;
    static const System::String Duck;
    static const System::String Dash;
    static const System::String Sleep;
    static const System::String Sleeping;
    static const System::String Flip;
    static const System::String Skid;
    static const System::String DreamDashIn;
    static const System::String DreamDashLoop;
    static const System::String DreamDashOut;
    static const System::String SwimIdle;
    static const System::String SwimUp;
    static const System::String SwimDown;
    static const System::String StartStarFly;
    static const System::String StarFly;
    static const System::String StarMorph;
    static const System::String IdleCarry;
    static const System::String RunCarry;
    static const System::String JumpCarry;
    static const System::String FallCarry;
    static const System::String PickUp;
    static const System::String Throw;
    static const System::String Launch;
    static const System::String TentacleGrab;
    static const System::String TentacleGrabbed;
    static const System::String TentaclePull;
    static const System::String TentacleDangling;
    static const System::String SitDown;
    int32_t HairCount;
    
    PlayerSprite(PlayerSpriteMode mode);
    
    void Render() override;
    static void CreateFramesMetadata(System::String sprite);
    static void ClearFramesMetadata();
    
protected:

    virtual ~PlayerSprite();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    PlayerSpriteMode pr_Mode;
    
    void set_Mode(PlayerSpriteMode value);
    
    System::String spriteName;
    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<PlayerAnimMetadata>>> FrameMetadata;
    
};

} // namespace Celeste


