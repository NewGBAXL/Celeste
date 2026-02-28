#pragma once

#include <system/shared_ptr.h>

#include "TrackSpinner.h"

namespace Celeste
{
class DustGraphic;
class EntityData;
class Player;
} // namespace Celeste

namespace Celeste {

// Token: 0x020002C2 RID: 706
class DustTrackSpinner : public TrackSpinner
{
    typedef DustTrackSpinner ThisType;
    typedef TrackSpinner BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    DustTrackSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    void OnPlayer(System::SharedPtr<Player> player) override;
    void OnTrackEnd() override;
    
protected:

    virtual ~DustTrackSpinner();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<DustGraphic> dusty;
    Microsoft::Xna::Framework::Vector2 outwards;
    
    void Establish();
    
};

} // namespace Celeste


