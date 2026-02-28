#pragma once

#include <system/array.h>
#include <cstdint>

#include "FancyText.h"
#include "CutsceneEntity.h"

namespace Celeste
{
class Bonfire;
enum class Facings;
class FancyText;
class Level;
class NPC;
class Plateau;
class Player;
class Selfie;
} // namespace Celeste
namespace Monocle
{
class Sprite;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000193 RID: 403
class CS06_Campfire : public CutsceneEntity
{
    typedef CS06_Campfire ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Question;
    
private:

    class Option : public System::Object
    {
        typedef Option ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Celeste::CS06_Campfire::Question> Question;
        System::String Goto;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Celeste::CS06_Campfire::Question>>> OnlyAppearIfAsked;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Celeste::CS06_Campfire::Question>>> DoNotAppearIfAsked;
        bool CanRepeat;
        float Highlight;
        static const float Width;
        static const float Height;
        static const float Padding;
        static const float TextScale;
        
        Option(System::SharedPtr<Celeste::CS06_Campfire::Question> question, System::String go);
        
        System::SharedPtr<CS06_Campfire::Option> Require(const System::ArrayPtr<System::SharedPtr<Celeste::CS06_Campfire::Question>>& onlyAppearIfAsked);
        System::SharedPtr<CS06_Campfire::Option> ExcludedBy(const System::ArrayPtr<System::SharedPtr<Celeste::CS06_Campfire::Question>>& doNotAppearIfAsked);
        System::SharedPtr<CS06_Campfire::Option> Repeatable();
        bool CanAsk(System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<Celeste::CS06_Campfire::Question>>> asked);
        void Update();
        void Render(Microsoft::Xna::Framework::Vector2 position, float ease);
        
    protected:
    
        virtual ~Option();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Question : public System::Object
    {
        typedef Question ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String Ask;
        System::String Answer;
        System::String Textbox;
        System::SharedPtr<FancyText::Text> AskText;
        System::SharedPtr<Monocle::Sprite> Portrait;
        Facings PortraitSide;
        float PortraitSize;
        
        Question(System::String id);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static const System::String Flag;
    static const System::String DuskBackgroundFlag;
    static const System::String StarsBackgrundFlag;
    
    CS06_Campfire(System::SharedPtr<NPC> theo, System::SharedPtr<Player> player);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void _anonymous_method_0(System::SharedPtr<CS06_Campfire> self, float v);
    void _anonymous_method_1(System::SharedPtr<CS06_Campfire> self);
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~CS06_Campfire();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<NPC> theo;
    System::SharedPtr<Player> player;
    System::SharedPtr<Bonfire> bonfire;
    System::SharedPtr<Plateau> plateau;
    Microsoft::Xna::Framework::Vector2 cameraStart;
    Microsoft::Xna::Framework::Vector2 playerCampfirePosition;
    Microsoft::Xna::Framework::Vector2 theoCampfirePosition;
    System::SharedPtr<Selfie> selfie;
    float optionEase;
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::ArrayPtr<System::SharedPtr<CS06_Campfire::Option>>>> nodes;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<CS06_Campfire::Question>>> asked;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<CS06_Campfire::Option>>> currentOptions;
    int32_t currentOptionIndex;
    
    System::SharedPtr<System::Collections::IEnumerator> PlayerLightApproach();
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> WaitABit();
    System::SharedPtr<System::Collections::IEnumerator> SelfieSequence();
    System::SharedPtr<System::Collections::IEnumerator> BeerSequence();
    void SetBloom(float add);
    
};

} // namespace Celeste


