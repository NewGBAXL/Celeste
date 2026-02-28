#pragma once

#include "Monocle/Component.h"

namespace Monocle
{
class Component;
class Entity;
class Tween;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000372 RID: 882
class VertexLight : public Monocle::Component
{
    typedef VertexLight ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Vector2 get_Center();
    float get_X();
    void set_X(float value);
    float get_Y();
    void set_Y(float value);
    Microsoft::Xna::Framework::Vector2 get_Position();
    void set_Position(Microsoft::Xna::Framework::Vector2 value);
    float get_StartRadius();
    void set_StartRadius(float value);
    float get_EndRadius();
    void set_EndRadius(float value);
    
    int32_t Index;
    bool Dirty;
    bool InSolid;
    Microsoft::Xna::Framework::Vector2 LastNonSolidPosition;
    Microsoft::Xna::Framework::Vector2 LastEntityPosition;
    Microsoft::Xna::Framework::Vector2 LastPosition;
    float InSolidAlphaMultiplier;
    bool Started;
    bool Spotlight;
    float SpotlightDirection;
    float SpotlightPush;
    Microsoft::Xna::Framework::Color Color;
    float Alpha;
    
    VertexLight();
    VertexLight(Microsoft::Xna::Framework::Color color, float alpha, int32_t startFade, int32_t endFade);
    VertexLight(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Color color, float alpha, int32_t startFade, int32_t endFade);
    
    void Added(System::SharedPtr<Monocle::Entity> entity) override;
    void Update() override;
    void HandleGraphicsReset() override;
    System::SharedPtr<Monocle::Tween> CreatePulseTween();
    System::SharedPtr<Monocle::Tween> CreateFadeInTween(float time);
    System::SharedPtr<Monocle::Tween> CreateBurstTween(float time);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 position;
    float startRadius;
    float endRadius;
    
};

} // namespace Celeste


