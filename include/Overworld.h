#pragma once

#include <system/collections/ienumerator_ng.h>

#include "Oui.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Coroutine.h"
#include "IOverlayHandler.h"

namespace Celeste
{
class HiresSnow;
class Maddy3D;
class MountainRenderer;
class Oui;
class Overlay;
class OverworldLoader;
class Snow3D;
} // namespace Celeste
namespace Monocle
{
class Scene;
class Wiggler;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002F9 RID: 761
class Overworld : public Monocle::Scene, public IOverlayHandler
{
    typedef Overworld ThisType;
    typedef Monocle::Scene BaseType;
    typedef IOverlayHandler BaseType1;
    
    typedef ::System::BaseTypesInfo<BaseType, BaseType1> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class StartMode
    {
        Titlescreen,
        ReturnFromOptions,
        AreaComplete,
        AreaQuit,
        ReturnFromPico8,
        MainMenu
    };
    
    
private:

    class InputEntity : public Monocle::Entity
    {
        typedef InputEntity ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Celeste::Overworld> Overworld;
        
        InputEntity(System::SharedPtr<Celeste::Overworld> overworld);
        
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~InputEntity();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<Monocle::Wiggler> confirmWiggle;
        System::SharedPtr<Monocle::Wiggler> cancelWiggle;
        float confirmWiggleDelay;
        float cancelWiggleDelay;
        
    };
    
    
public:

    System::SharedPtr<Celeste::Overlay> get_Overlay() override;
    void set_Overlay(System::SharedPtr<Celeste::Overlay> value) override;
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Oui>>> UIs;
    System::SharedPtr<Oui> Current;
    System::SharedPtr<Oui> Last;
    System::SharedPtr<Oui> Next;
    bool EnteringPico8;
    bool ShowInputUI;
    bool ShowConfirmUI;
    System::SharedPtr<MountainRenderer> Mountain;
    System::SharedPtr<HiresSnow> Snow;
    System::SharedPtr<Maddy3D> Maddy;
    
    void _anonymous_method_0(System::SharedPtr<Overworld> self);
    
    Overworld(System::SharedPtr<OverworldLoader> loader);
    
    void Begin() override;
    void End() override;
    void ReloadMenus(Overworld::StartMode startMode = Celeste::Overworld::StartMode::Titlescreen);
    void SetNormalMusic();
    void ReloadMountainStuff();
    void HandleGraphicsReset() override;
    void Update() override;
    template <typename T>
    T Goto()
    {
        typedef Oui BaseT_Oui;
        assert_is_base_of(BaseT_Oui, T);
        
        T ui = this->template GetUI<T>();
        if (!System::ObjectExt::UnknownIsNull(ui))
        {
            this->routineEntity->Add(System::MakeObject<Monocle::Coroutine>(this->GotoRoutine(ui), true));
        }
        return ui;
    }
    
    template <typename T>
    bool IsCurrent()
    {
        typedef Oui BaseT_Oui;
        assert_is_base_of(BaseT_Oui, T);
        
        if (this->Current != nullptr)
        {
            return System::ObjectExt::Is<T>(this->Current);
        }
        return System::ObjectExt::Is<T>(this->Last);
    }
    
    template <typename T>
    T GetUI()
    {
        typedef Oui BaseT_Oui;
        assert_is_base_of(BaseT_Oui, T);
        
        System::SharedPtr<Oui> oui;
        
        {
            auto oui2_enumerator = (this->UIs)->GetEnumerator();
            while (oui2_enumerator->MoveNext())
            {
                auto&& oui2 = oui2_enumerator->get_Current();
                
                if (System::ObjectExt::Is<T>(oui2))
                {
                    oui = oui2;
                }
            }
        }
        return System::AsCast<T>(oui);
    }
    
    
protected:

    virtual ~Overworld();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Celeste::Overlay> pr_Overlay;
    float inputEase;
    System::SharedPtr<Celeste::Snow3D> Snow3D;
    System::SharedPtr<Monocle::Entity> routineEntity;
    bool transitioning;
    int32_t lastArea;
    
    System::SharedPtr<System::Collections::IEnumerator> GotoRoutine(System::SharedPtr<Oui> next);
    
};

} // namespace Celeste


