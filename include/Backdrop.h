#pragma once

#include <system/string.h>
#include <system/nullable.h>

namespace Celeste
{
class BackdropRenderer;
class Level;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000358 RID: 856
class Backdrop : public System::Object
{
    typedef Backdrop ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Fader : public System::Object
    {
        typedef Fader ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    private:
    
        class Segment : public System::Object, public System::Details::BoxableObjectBase
        {
            typedef Segment ThisType;
            typedef System::Object BaseType;
            
            typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
            RTTI_INFO_DECL();
            
        public:
        
            float PositionFrom;
            float PositionTo;
            float From;
            float To;
            
            Segment();
            
        };
        
        
    public:
    
        System::SharedPtr<Backdrop::Fader> Add(float posFrom, float posTo, float fadeFrom, float fadeTo);
        float Value(float position);
        
        Fader();
        
    protected:
    
        virtual ~Fader();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<System::Collections::Generic::List<Backdrop::Fader::Segment>> Segments;
        
    };
    
    
public:

    bool UseSpritebatch;
    System::String Name;
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> Tags;
    Microsoft::Xna::Framework::Vector2 Position;
    Microsoft::Xna::Framework::Vector2 Scroll;
    Microsoft::Xna::Framework::Vector2 Speed;
    Microsoft::Xna::Framework::Color Color;
    bool LoopX;
    bool LoopY;
    bool FlipX;
    bool FlipY;
    System::SharedPtr<Backdrop::Fader> FadeX;
    System::SharedPtr<Backdrop::Fader> FadeY;
    float FadeAlphaMultiplier;
    float WindMultiplier;
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> ExcludeFrom;
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> OnlyIn;
    System::String OnlyIfFlag;
    System::String OnlyIfNotFlag;
    System::String AlsoIfFlag;
    System::Nullable<bool> Dreaming;
    bool Visible;
    bool InstantIn;
    bool InstantOut;
    bool ForceVisible;
    System::SharedPtr<BackdropRenderer> Renderer;
    
    Backdrop();
    
    bool IsVisible(System::SharedPtr<Level> level);
    virtual void Update(System::SharedPtr<Monocle::Scene> scene);
    virtual void BeforeRender(System::SharedPtr<Monocle::Scene> scene);
    virtual void Render(System::SharedPtr<Monocle::Scene> scene);
    virtual void Ended(System::SharedPtr<Monocle::Scene> scene);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


