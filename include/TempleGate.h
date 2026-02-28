#pragma once

#include "Solid.h"

namespace Celeste
{
class EntityData;
} // namespace Celeste
namespace Monocle
{
class Scene;
class Shaker;
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002DA RID: 730
class TempleGate : public Solid
{
    typedef TempleGate ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Types
    {
        NearestSwitch,
        CloseBehindPlayer,
        CloseBehindPlayerAlways,
        HoldingTheo,
        TouchSwitches,
        CloseBehindPlayerAndTheo
    };
    
    
public:

    System::String LevelID;
    TempleGate::Types Type;
    bool ClaimedByASwitch;
    
    TempleGate(Microsoft::Xna::Framework::Vector2 position, int32_t height, TempleGate::Types type, System::String spriteName, System::String levelID);
    TempleGate(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, System::String levelID);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    bool CloseBehindPlayerCheck();
    void _anonymous_method_0(System::SharedPtr<TempleGate> self);
    void SwitchOpen();
    void Open();
    void StartOpen();
    void Close();
    bool TheoIsNearby();
    void Update() override;
    void Render() override;
    
protected:

    virtual ~TempleGate();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const int32_t OpenHeight;
    static const float HoldingWaitTime;
    static const float HoldingOpenDistSq;
    static const float HoldingCloseDistSq;
    static const int32_t MinDrawHeight;
    bool theoGate;
    int32_t closedHeight;
    System::SharedPtr<Monocle::Sprite> sprite;
    System::SharedPtr<Monocle::Shaker> shaker;
    float drawHeight;
    float drawHeightMoveSpeed;
    bool open;
    float holdingWaitTimer;
    Microsoft::Xna::Framework::Vector2 holdingCheckFrom;
    bool lockState;
    
    System::SharedPtr<System::Collections::IEnumerator> CloseBehindPlayer();
    System::SharedPtr<System::Collections::IEnumerator> CloseBehindPlayerAndTheo();
    System::SharedPtr<System::Collections::IEnumerator> CheckTouchSwitches();
    void SetHeight(int32_t height);
    
};

} // namespace Celeste


