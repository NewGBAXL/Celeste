#pragma once

#include <system/string.h>
#include <cstdint>

#include "Monocle/Tween.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Tween;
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

// Token: 0x0200025A RID: 602
class AreaCompleteTitle : public Monocle::Entity
{
    typedef AreaCompleteTitle ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Letter : public System::Object
    {
        typedef Letter ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String Value;
        Microsoft::Xna::Framework::Vector2 Position;
        Microsoft::Xna::Framework::Color Color;
        Microsoft::Xna::Framework::Color Shadow;
        
        Letter(int32_t index, System::String value, Microsoft::Xna::Framework::Vector2 position);
        
        void Update();
        void Render(Microsoft::Xna::Framework::Vector2 offset, float scale, float alphaMultiplier);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        float delay;
        float ease;
        Microsoft::Xna::Framework::Vector2 scale;
        Monocle::SimpleCurve curve;
        
    };
    
    
public:

    float Alpha;
    
    void _anonymous_method_1(System::SharedPtr<AreaCompleteTitle> self, System::SharedPtr<Monocle::Tween> t);
    void _anonymous_method_0(System::SharedPtr<AreaCompleteTitle> self);
    
    AreaCompleteTitle(Microsoft::Xna::Framework::Vector2 origin, System::String text, float scale, bool rainbow = false);
    
    void Update() override;
    void DrawLineUI();
    void Render() override;
    
protected:

    virtual ~AreaCompleteTitle();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 origin;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AreaCompleteTitle::Letter>>> letters;
    float rectangleEase;
    float scale;
    
};

} // namespace Celeste


