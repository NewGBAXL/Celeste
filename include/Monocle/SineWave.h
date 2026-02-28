#pragma once

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Monocle {

// Token: 0x02000101 RID: 257
class SineWave : public Component
{
    typedef SineWave ThisType;
    typedef Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float get_Value();
    float get_ValueOverTwo();
    float get_TwoValue();
    float get_Counter();
    void set_Counter(float value);
    
    float Frequency;
    float Rate;
    System::Action<float> OnUpdate;
    bool UseRawDeltaTime;
    
    SineWave();
    SineWave(float frequency, float offset = 0.f);
    
    void Update() override;
    float ValueOffset(float offset);
    System::SharedPtr<SineWave> Randomize();
    void Reset();
    void StartUp();
    void StartDown();
    
protected:

    virtual ~SineWave();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float pr_Value;
    
    void set_Value(float value);
    
    float pr_ValueOverTwo;
    
    void set_ValueOverTwo(float value);
    
    float pr_TwoValue;
    
    void set_TwoValue(float value);
    
    float counter;
    
};

} // namespace Monocle


