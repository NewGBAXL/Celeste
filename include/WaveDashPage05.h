#pragma once

#include "WaveDashPage.h"
#include "FancyText.h"

namespace Celeste
{
class WaveDashPlaybackTutorial;
class WaveDashPresentation;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
class String;
} // namespace System

namespace Celeste {

// Token: 0x020001D6 RID: 470
class WaveDashPage05 : public WaveDashPage
{
    typedef WaveDashPage05 ThisType;
    typedef WaveDashPage BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Display : public System::Object
    {
        typedef Display ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Microsoft::Xna::Framework::Vector2 Position;
        System::SharedPtr<FancyText::Text> Info;
        System::SharedPtr<WaveDashPlaybackTutorial> Tutorial;
        
        static void _anonymous_method_0();
        
        Display(Microsoft::Xna::Framework::Vector2 position, System::String text, System::String tutorial, Microsoft::Xna::Framework::Vector2 tutorialOffset);
        
        void Update();
        void Render();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<Monocle::Coroutine> routine;
        float xEase;
        float time;
        
        System::SharedPtr<System::Collections::IEnumerator> Routine();
        
    };
    
    
public:

    WaveDashPage05();
    
    void Added(System::SharedPtr<WaveDashPresentation> presentation) override;
    System::SharedPtr<System::Collections::IEnumerator> Routine() override;
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<WaveDashPage05::Display>>> displays;
    
};

} // namespace Celeste


