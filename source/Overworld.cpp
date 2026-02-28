#include "Overworld.h"

#include <system/scope_guard.h>
#include <system/reflection/assembly.h>
#include <functional>

#include "Tags.h"
#include "Snow3D.h"
#include "Settings.h"
#include "ScreenWipe.h"
#include "SaveData.h"
#include "OverworldLoader.h"
#include "Overlay.h"
#include "OuiTitleScreen.h"
#include "OuiMainMenu.h"
#include "ObjModel.h"
#include "MTN.h"
#include "MountainRenderer.h"
#include "MountainModel.h"
#include "MoonParticle3D.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/RendererList.h"
#include "Monocle/Renderer.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Maddy3D.h"
#include "Language.h"
#include "Input.h"
#include "HudRenderer.h"
#include "HiresSnow.h"
#include "FadeWipe.h"
#include "Dialog.h"
#include "ButtonUI.h"
#include "Audio.h"
#include "AreaKey.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2492474040u, ::Celeste::Overworld::InputEntity, ThisTypeBaseTypesInfo);

Overworld::InputEntity::InputEntity(System::SharedPtr<Celeste::Overworld> overworld) : confirmWiggleDelay(0)
    , cancelWiggleDelay(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Overworld = overworld;
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    Monocle::Entity::set_Depth(-100000);
    Monocle::Entity::Add(this->confirmWiggle = Wiggler::Create(0.4f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
    Monocle::Entity::Add(this->cancelWiggle = Wiggler::Create(0.4f, 4.f, static_cast<System::Action<float>>(nullptr), false, false));
}

void Overworld::InputEntity::Update()
{
    if (Input::MenuConfirm->get_Pressed() && this->confirmWiggleDelay <= 0.f)
    {
        this->confirmWiggle->Start();
        this->confirmWiggleDelay = 0.5f;
    }
    if (Input::MenuCancel->get_Pressed() && this->cancelWiggleDelay <= 0.f)
    {
        this->cancelWiggle->Start();
        this->cancelWiggleDelay = 0.5f;
    }
    this->confirmWiggleDelay -= Engine::get_DeltaTime();
    this->cancelWiggleDelay -= Engine::get_DeltaTime();
    Monocle::Entity::Update();
}

void Overworld::InputEntity::Render()
{
    float inputEase = this->Overworld->inputEase;
    if (inputEase > 0.f)
    {
        float num = 0.5f;
        int32_t num2 = 32;
        System::String label = Dialog::Clean(u"ui_cancel", nullptr);
        System::String label2 = Dialog::Clean(u"ui_confirm", nullptr);
        float num3 = ButtonUI::Width(label, Input::MenuCancel);
        float num4 = ButtonUI::Width(label2, Input::MenuConfirm);
        Microsoft::Xna::Framework::Vector2 position(1880.f, 1024.f);
        position.X += (40.f + (num4 + num3) * num + (float)num2) * (1.f - Ease::CubeOut(inputEase));
        ButtonUI::Render(position, label, Input::MenuCancel, num, 1.f, this->cancelWiggle->get_Value() * 0.05f, 1.f);
        if (this->Overworld->ShowConfirmUI)
        {
            position.X -= num * num3 + (float)num2;
            ButtonUI::Render(position, label2, Input::MenuConfirm, num, 1.f, this->confirmWiggle->get_Value() * 0.05f, 1.f);
        }
    }
}

Overworld::InputEntity::~InputEntity()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Overworld::InputEntity::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Overworld::InputEntity::Overworld", this->Overworld);
    result.Add("Celeste::Overworld::InputEntity::confirmWiggle", this->confirmWiggle);
    result.Add("Celeste::Overworld::InputEntity::cancelWiggle", this->cancelWiggle);
}
#endif


RTTI_INFO_IMPL_HASH(3594224373u, ::Celeste::Overworld, ThisTypeBaseTypesInfo);

System::SharedPtr<Celeste::Overlay> Overworld::get_Overlay()
{
    return pr_Overlay;
}

void Overworld::set_Overlay(System::SharedPtr<Celeste::Overlay> value)
{
    pr_Overlay = value;
}

void Overworld::_anonymous_method_0(System::SharedPtr<Overworld> self)
{
    if (this->Mountain->get_Area() >= 0 && (!this->Maddy->Show || this->lastArea != this->Mountain->get_Area()))
    {
        this->Maddy->Running(this->Mountain->get_Area() < 7);
        this->Maddy->Wiggler->Start();
    }
    this->lastArea = this->Mountain->get_Area();
}

Overworld::Overworld(System::SharedPtr<OverworldLoader> loader)
    : UIs(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Oui>>>()), EnteringPico8(false)
    , ShowInputUI(true), ShowConfirmUI(true), inputEase(0), transitioning(false), lastArea(-1)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Scene::Add(this->Mountain = System::MakeObject<MountainRenderer>());
    Monocle::Scene::Add(System::MakeObject<HudRenderer>());
    Monocle::Scene::Add(this->routineEntity = System::MakeObject<Entity>());
    Monocle::Scene::Add(System::MakeObject<Overworld::InputEntity>(System::MakeSharedPtr(this)));
    this->Snow = loader->Snow;
    if (this->Snow == nullptr)
    {
        this->Snow = System::MakeObject<HiresSnow>(0.45f);
    }
    Monocle::Scene::Add(this->Snow);
    Monocle::Scene::get_RendererList()->UpdateLists();
    Monocle::Scene::Add(this->Snow3D = System::MakeObject<Celeste::Snow3D>(this->Mountain->Model));
    Monocle::Scene::Add(System::MakeObject<MoonParticle3D>(this->Mountain->Model, Microsoft::Xna::Framework::Vector3(0.f, 31.f, 0.f)));
    Monocle::Scene::Add(this->Maddy = System::MakeObject<Maddy3D>(this->Mountain));
    this->ReloadMenus(loader->StartMode);
    this->Mountain->OnEaseEnd = std::bind(&Overworld::_anonymous_method_0, this, System::MakeSharedPtr(this));
    this->lastArea = this->Mountain->get_Area();
    if (this->Mountain->get_Area() < 0)
    {
        this->Maddy->Hide(true);
    }
    else
    {
        this->Maddy->Position = AreaData::Areas->idx_get(this->Mountain->get_Area())->MountainCursor;
    }
    Settings::Instance->ApplyVolumes();
}

void Overworld::Begin()
{
    Monocle::Scene::Begin();
    this->SetNormalMusic();
    ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_Black();
    System::MakeObject<FadeWipe>(System::MakeSharedPtr(this), true, static_cast<System::Action<>>(nullptr));
    Monocle::Scene::get_RendererList()->UpdateLists();
    if (!this->EnteringPico8)
    {
        Monocle::Scene::get_RendererList()->MoveToFront(this->Snow);
        Monocle::Scene::get_RendererList()->UpdateLists();
    }
    this->EnteringPico8 = false;
    this->ReloadMountainStuff();
}

void Overworld::End()
{
    if (!this->EnteringPico8)
    {
        this->Mountain->Dispose();
    }
    Monocle::Scene::End();
}

void Overworld::ReloadMenus(Overworld::StartMode startMode /* = Celeste::Overworld::StartMode::Titlescreen*/)
{
    
    {
        auto entity_enumerator = (this->UIs)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            Monocle::Scene::Remove(entity);
        }
    }
    this->UIs->Clear();
    
    {
        for (System::TypeInfo type : System::Reflection::Assembly::GetEntryAssembly()->GetTypes())
        {
            if (System::ObjectExt::GetType<Oui>().IsAssignableFrom(type) && !type.get_IsAbstract())
            {
                System::SharedPtr<Oui> oui = System::ExplicitCast<Celeste::Oui>(System::Activator::CreateInstance(type));
                oui->Visible = false;
                Monocle::Scene::Add(oui);
                this->UIs->Add(oui);
                if (oui->IsStart(System::MakeSharedPtr(this), startMode))
                {
                    oui->Visible = true;
                    this->Last = (this->Current = oui);
                }
            }
        }
        
    }
}

void Overworld::SetNormalMusic()
{
    Audio::SetMusic(u"event:/music/menu/level_select", true, true);
    Audio::SetAmbience(u"event:/env/amb/worldmap", true);
}

void Overworld::ReloadMountainStuff()
{
    MTN::MountainBird->ReassignVertices();
    MTN::MountainMoon->ReassignVertices();
    MTN::MountainTerrain->ReassignVertices();
    MTN::MountainBuildings->ReassignVertices();
    MTN::MountainCoreWall->ReassignVertices();
    this->Mountain->Model->DisposeBillboardBuffers();
    this->Mountain->Model->ResetBillboardBuffers();
}

void Overworld::HandleGraphicsReset()
{
    this->ReloadMountainStuff();
    Monocle::Scene::HandleGraphicsReset();
}

void Overworld::Update()
{
    if (this->Mountain->get_Area() >= 0 && !this->Mountain->get_Animating())
    {
        Microsoft::Xna::Framework::Vector3 mountainCursor = AreaData::Areas->idx_get(this->Mountain->get_Area())->MountainCursor;
        if (mountainCursor != Microsoft::Xna::Framework::Vector3::get_Zero())
        {
            this->Maddy->Position = mountainCursor + Microsoft::Xna::Framework::Vector3(0.f, (float)System::Math::Sin((double)(this->TimeActive * 2.f)) * 0.02f, 0.f);
        }
    }
    if (this->get_Overlay() != nullptr)
    {
        if (this->get_Overlay()->XboxOverlay)
        {
            this->Mountain->Update(System::MakeSharedPtr(this));
            this->Snow3D->Update();
        }
        this->get_Overlay()->Update();
        Monocle::Scene::get_Entities()->UpdateLists();
        if (this->Snow != nullptr)
        {
            this->Snow->Update(System::MakeSharedPtr(this));
        }
    }
    else
    {
        if (!this->transitioning || !this->ShowInputUI)
        {
            this->inputEase = Calc::Approach(this->inputEase, (float)((this->ShowInputUI && !Input::GuiInputController(Celeste::Input::PrefixMode::Latest)) ? 1 : 0), Engine::get_DeltaTime() * 4.f);
        }
        Monocle::Scene::Update();
    }
    if (SaveData::Instance != nullptr && SaveData::Instance->LastArea.ID == 10 && 10 <= SaveData::Instance->UnlockedAreas && !this->IsCurrent<System::SharedPtr<OuiMainMenu> >())
    {
        Audio::SetMusicParam(u"moon", 1.f);
    }
    else
    {
        Audio::SetMusicParam(u"moon", 0.f);
    }
    float num = 1.f;
    bool flag = false;
    
    {
        auto renderer_enumerator = (Monocle::Scene::get_RendererList()->Renderers)->GetEnumerator();
        while (renderer_enumerator->MoveNext())
        {
            auto&& renderer = renderer_enumerator->get_Current();
            
            if (System::ObjectExt::Is<ScreenWipe>(renderer))
            {
                flag = true;
                num = (System::AsCast<Celeste::ScreenWipe>(renderer))->Duration;
            }
        }
    }
    bool flag2 = (System::ObjectExt::Is<OuiTitleScreen>(this->Current) && this->Next == nullptr) || System::ObjectExt::Is<OuiTitleScreen>(this->Next);
    if (this->Snow != nullptr)
    {
        this->Snow->ParticleAlpha = Calc::Approach(this->Snow->ParticleAlpha, (float)((flag2 || flag || (this->get_Overlay() != nullptr && !this->get_Overlay()->XboxOverlay)) ? 1 : 0), Engine::get_DeltaTime() / num);
    }
}

System::SharedPtr<System::Collections::IEnumerator> Overworld::GotoRoutine(System::SharedPtr<Oui> next)
{
    while (this->Current == nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->transitioning = true;
    this->Next = next;
    this->Last = this->Current;
    this->Current.reset();
    this->Last->Focused = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Last.Leave (next);
    
    if (next->get_Scene() != nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return next.Enter (this.Last);
        
        next->Focused = true;
        this->Current = next;
        this->transitioning = false;
    }
    this->Next.reset();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Overworld::~Overworld()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Overworld::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::Overworld::UIs", this->UIs);
    result.Add("Celeste::Overworld::Current", this->Current);
    result.Add("Celeste::Overworld::Last", this->Last);
    result.Add("Celeste::Overworld::Next", this->Next);
    result.Add("Celeste::Overworld::Mountain", this->Mountain);
    result.Add("Celeste::Overworld::Snow", this->Snow);
    result.Add("Celeste::Overworld::Maddy", this->Maddy);
    result.Add("Celeste::Overworld::pr_Overlay", this->pr_Overlay);
    result.Add("Celeste::Overworld::Snow3D", this->Snow3D);
    result.Add("Celeste::Overworld::routineEntity", this->routineEntity);
}
#endif

} // namespace Celeste
