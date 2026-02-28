#pragma once

#include "Monocle/Tween.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class DeathsCounter;
class OuiFileSelect;
class SaveData;
class StrawberriesCounter;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class Sprite;
class Wiggler;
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
} // namespace System

namespace Celeste {

// Token: 0x02000297 RID: 663
class OuiFileSelectSlot : public Monocle::Entity
{
    typedef OuiFileSelectSlot ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Button : public System::Object
    {
        typedef Button ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String Label;
        System::Action<> Action;
        float Scale;
        
        Button();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    Microsoft::Xna::Framework::Vector2 get_IdlePosition();
    Microsoft::Xna::Framework::Vector2 get_SelectedPosition();
    
    System::SharedPtr<Celeste::SaveData> SaveData;
    int32_t FileSlot;
    System::String Name;
    bool AssistModeEnabled;
    bool VariantModeEnabled;
    bool Exists;
    bool Corrupted;
    System::String Time;
    int32_t FurthestArea;
    System::SharedPtr<Monocle::Sprite> Portrait;
    bool HasBlackgems;
    System::SharedPtr<StrawberriesCounter> Strawberries;
    System::SharedPtr<DeathsCounter> Deaths;
    System::SharedPtr<System::Collections::Generic::List<bool>> Cassettes;
    System::SharedPtr<System::Collections::Generic::List<System::ArrayPtr<bool>>> HeartGems;
    bool StartingGame;
    bool Renaming;
    bool Assisting;
    
    OuiFileSelectSlot(int32_t index, System::SharedPtr<OuiFileSelect> fileSelect, bool corrupted);
    OuiFileSelectSlot(int32_t index, System::SharedPtr<OuiFileSelect> fileSelect, System::SharedPtr<Celeste::SaveData> data);
    
    void CreateButtons();
    static void _anonymous_method_0();
    Microsoft::Xna::Framework::Vector2 HiddenPosition(int32_t x, int32_t y);
    void Show();
    void Select(bool resetButtonIndex);
    void Unselect();
    void MoveTo(float x, float y);
    void Hide(int32_t x, int32_t y);
    void Update() override;
    void Render() override;
    Microsoft::Xna::Framework::Color SelectionColor(bool selected);
    
protected:

    virtual ~OuiFileSelectSlot();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool get_highlighted();
    bool get_selected();
    bool get_Golden();
    System::SharedPtr<Monocle::Sprite> get_Card();
    System::SharedPtr<Monocle::Sprite> get_Ticket();
    
    static const int32_t height;
    static const int32_t spacing;
    static const float portraitSize;
    System::SharedPtr<OuiFileSelect> fileSelect;
    bool deleting;
    float highlightEase;
    float highlightEaseDelay;
    float selectedEase;
    float deletingEase;
    System::SharedPtr<Monocle::Tween> tween;
    int32_t buttonIndex;
    int32_t deleteIndex;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    float failedToDeleteEase;
    float failedToDeleteTimer;
    float screenFlash;
    float inputDelay;
    float newgameFade;
    float timeScale;
    System::SharedPtr<OuiFileSelectSlot::Button> assistButton;
    System::SharedPtr<OuiFileSelectSlot::Button> variantButton;
    System::SharedPtr<Monocle::Sprite> normalCard;
    System::SharedPtr<Monocle::Sprite> goldCard;
    System::SharedPtr<Monocle::Sprite> normalTicket;
    System::SharedPtr<Monocle::Sprite> goldTicket;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiFileSelectSlot::Button>>> buttons;
    
    OuiFileSelectSlot(int32_t index, System::SharedPtr<OuiFileSelect> fileSelect);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(OuiFileSelectSlot, CODEPORTING_ARGS(int32_t index, System::SharedPtr<OuiFileSelect> fileSelect));
    void Setup();
    void OnContinueSelected();
    void OnDeleteSelected();
    void OnNewGameSelected();
    void EnterFirstArea();
    System::SharedPtr<System::Collections::IEnumerator> EnterFirstAreaRoutine();
    void OnRenameSelected();
    void OnAssistSelected();
    void OnVariantSelected();
    void StartTween(float duration, System::Action<System::SharedPtr<Monocle::Tween>> callback, bool hide = false);
    
};

} // namespace Celeste


