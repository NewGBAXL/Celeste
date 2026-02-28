#pragma once

#include <system/object.h>

namespace FMOD {

// Token: 0x02000039 RID: 57
class REVERB_PROPERTIES : public System::Object, public System::Details::BoxableObjectBase
{
    typedef REVERB_PROPERTIES ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float DecayTime;
    float EarlyDelay;
    float LateDelay;
    float HFReference;
    float HFDecayRatio;
    float Diffusion;
    float Density;
    float LowShelfFrequency;
    float LowShelfGain;
    float HighCut;
    float EarlyLateMix;
    float WetLevel;
    
    REVERB_PROPERTIES(float decayTime, float earlyDelay, float lateDelay, float hfReference, float hfDecayRatio, float diffusion, float density, float lowShelfFrequency, float lowShelfGain, float highCut, float earlyLateMix, float wetLevel);
    REVERB_PROPERTIES();
    
};

} // namespace FMOD


