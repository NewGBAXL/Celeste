#include "FMOD/REVERB_PROPERTIES.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(4167569316u, ::FMOD::REVERB_PROPERTIES, ThisTypeBaseTypesInfo);

REVERB_PROPERTIES::REVERB_PROPERTIES(float decayTime, float earlyDelay, float lateDelay, float hfReference, float hfDecayRatio, float diffusion, float density, float lowShelfFrequency, float lowShelfGain, float highCut, float earlyLateMix, float wetLevel)
    : DecayTime(0), EarlyDelay(0), LateDelay(0), HFReference(0), HFDecayRatio(0), Diffusion(0), Density(0)
    , LowShelfFrequency(0), LowShelfGain(0), HighCut(0), EarlyLateMix(0), WetLevel(0)
{
    (*this).DecayTime = decayTime;
    (*this).EarlyDelay = earlyDelay;
    (*this).LateDelay = lateDelay;
    (*this).HFReference = hfReference;
    (*this).HFDecayRatio = hfDecayRatio;
    (*this).Diffusion = diffusion;
    (*this).Density = density;
    (*this).LowShelfFrequency = lowShelfFrequency;
    (*this).LowShelfGain = lowShelfGain;
    (*this).HighCut = highCut;
    (*this).EarlyLateMix = earlyLateMix;
    (*this).WetLevel = wetLevel;
}

REVERB_PROPERTIES::REVERB_PROPERTIES() : DecayTime(0), EarlyDelay(0), LateDelay(0), HFReference(0), HFDecayRatio(0)
    , Diffusion(0), Density(0), LowShelfFrequency(0), LowShelfGain(0), HighCut(0), EarlyLateMix(0), WetLevel(0)
{
}

} // namespace FMOD
