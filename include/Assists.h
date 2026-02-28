#pragma once

#include <system/object.h>
#include <cstdint>

namespace Celeste {

// Token: 0x02000321 RID: 801
class Assists : public System::Object, public System::Details::BoxableObjectBase
{
    typedef Assists ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class DashModes
    {
        Normal,
        Two,
        Infinite
    };
    
    
public:

    static Assists get_Default();
    
    int32_t GameSpeed;
    bool Invincible;
    Assists::DashModes DashMode;
    bool DashAssist;
    bool InfiniteStamina;
    bool MirrorMode;
    bool ThreeSixtyDashing;
    bool InvisibleMotion;
    bool NoGrabbing;
    bool LowFriction;
    bool SuperDashing;
    bool Hiccups;
    bool PlayAsBadeline;
    
    void EnfornceAssistMode();
    
    Assists();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


