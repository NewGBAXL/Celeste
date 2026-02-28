#pragma once

#include <system/array.h>

namespace Celeste
{
class AudioTrackState;
} // namespace Celeste

namespace Celeste {

// Token: 0x0200025D RID: 605
class AudioState : public System::Object
{
    typedef AudioState ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::ArrayPtr<System::String> LayerParameters;
    System::SharedPtr<AudioTrackState> Music;
    System::SharedPtr<AudioTrackState> Ambience;
    
    AudioState();
    AudioState(System::SharedPtr<AudioTrackState> music, System::SharedPtr<AudioTrackState> ambience);
    AudioState(System::String music, System::String ambience);
    
    void Apply(bool forceSixteenthNoteHack = false);
    void Stop(bool allowFadeOut = true);
    System::SharedPtr<AudioState> Clone();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


