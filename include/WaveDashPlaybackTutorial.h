#pragma once

#include <system/object.h>
#include <system/action.h>
#include <cstdint>

namespace Celeste
{
class PlayerPlayback;
} // namespace Celeste
namespace System
{
class String;
} // namespace System

namespace Celeste {

// Token: 0x020001DD RID: 477
class WaveDashPlaybackTutorial : public System::Object
{
    typedef WaveDashPlaybackTutorial ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<PlayerPlayback> get_Playback();
    
    System::Action<> OnRender;
    
    WaveDashPlaybackTutorial(System::String name, Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Vector2 dashDirection0, Microsoft::Xna::Framework::Vector2 dashDirection1);
    
    void Update();
    void Render(Microsoft::Xna::Framework::Vector2 position, float scale);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<PlayerPlayback> pr_Playback;
    
    void set_Playback(System::SharedPtr<PlayerPlayback> value);
    
    bool hasUpdated;
    float dashTrailTimer;
    int32_t dashTrailCounter;
    bool dashing;
    bool firstDash;
    bool launched;
    float launchedDelay;
    float launchedTimer;
    int32_t tag;
    Microsoft::Xna::Framework::Vector2 dashDirection0;
    Microsoft::Xna::Framework::Vector2 dashDirection1;
    
    void CreateTrail();
    
};

} // namespace Celeste


