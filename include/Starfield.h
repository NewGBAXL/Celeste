#pragma once

#include <system/array.h>
#include <cstdint>

#include "Backdrop.h"

namespace Monocle
{
class MTexture;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001F5 RID: 501
class Starfield : public Backdrop
{
    typedef Starfield ThisType;
    typedef Backdrop BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Star : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Star ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Monocle::MTexture> Texture;
        Microsoft::Xna::Framework::Vector2 Position;
        Microsoft::Xna::Framework::Color Color;
        int32_t NodeIndex;
        float NodePercent;
        float Distance;
        float Sine;
        
        Star();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static const int32_t StepSize;
    static const int32_t Steps;
    static const float MinDist;
    static const float MaxDist;
    float FlowSpeed;
    System::SharedPtr<System::Collections::Generic::List<float>> YNodes;
    System::ArrayPtr<Starfield::Star> Stars;
    
    Starfield(Microsoft::Xna::Framework::Color color, float speed = 1.f);
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    void UpdateStar(Starfield::Star& star);
    Microsoft::Xna::Framework::Vector2 GetTargetOfStar(Starfield::Star& star);
    float Mod(float x, float m);
    
};

} // namespace Celeste


