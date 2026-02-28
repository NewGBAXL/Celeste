#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000279 RID: 633
class Flagline : public Monocle::Component
{
    typedef Flagline ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Cloth : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Cloth ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t Color;
        int32_t Height;
        int32_t Length;
        int32_t Step;
        
        Cloth();
        
    };
    
    
public:

    Microsoft::Xna::Framework::Vector2 get_From();
    
    float ClothDroopAmount;
    Microsoft::Xna::Framework::Vector2 To;
    
    Flagline(Microsoft::Xna::Framework::Vector2 to, Microsoft::Xna::Framework::Color lineColor, Microsoft::Xna::Framework::Color pinColor, System::ArrayPtr<Microsoft::Xna::Framework::Color> colors, int32_t minFlagHeight, int32_t maxFlagHeight, int32_t minFlagLength, int32_t maxFlagLength, int32_t minSpace, int32_t maxSpace);
    
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
    System::ArrayPtr<Microsoft::Xna::Framework::Color> highlights;
    Microsoft::Xna::Framework::Color lineColor;
    Microsoft::Xna::Framework::Color pinColor;
    System::ArrayPtr<Flagline::Cloth> clothes;
    float waveTimer;
    
};

} // namespace Celeste


