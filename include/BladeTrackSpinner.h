#pragma once

#include <system/shared_ptr.h>

#include "TrackSpinner.h"

namespace Celeste
{
class EntityData;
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
class ParticleType;
class Sprite;
} // namespace Monocle

namespace Celeste {

// Token: 0x020001A1 RID: 417
class BladeTrackSpinner : public TrackSpinner
{
    typedef BladeTrackSpinner ThisType;
    typedef TrackSpinner BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::SharedPtr<Monocle::ParticleType> P_Trail;
    System::SharedPtr<Monocle::Sprite> Sprite;
    
    BladeTrackSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    void OnTrackStart() override;
    void OnTrackEnd() override;
    
protected:

    virtual ~BladeTrackSpinner();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool hasStarted;
    bool trail;
    
};

} // namespace Celeste


