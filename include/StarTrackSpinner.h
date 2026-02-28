#pragma once

#include <system/array.h>
#include <cstdint>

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

// Token: 0x02000149 RID: 329
class StarTrackSpinner : public TrackSpinner
{
    typedef StarTrackSpinner ThisType;
    typedef TrackSpinner BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static System::ArrayPtr<System::SharedPtr<Monocle::ParticleType>> P_Trail;
    System::SharedPtr<Monocle::Sprite> Sprite;
    
    StarTrackSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Update() override;
    void OnTrackStart() override;
    void OnTrackEnd() override;
    
protected:

    virtual ~StarTrackSpinner();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool hasStarted;
    int32_t colorID;
    bool trail;
    
};

} // namespace Celeste


