#include "WaveDashPage04.h"

#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/action.h>
#include <functional>

#include "WaveDashPresentation.h"
#include "WaveDashPlaybackTutorial.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "Dialog.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2705360295u, ::Celeste::WaveDashPage04, ThisTypeBaseTypesInfo);

WaveDashPage04::WaveDashPage04() : listIndex(0), time(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Transition = Celeste::WaveDashPage::Transitions::FadeIn;
    this->ClearColor = Calc::HexToColor(u"f4cccc");
}

void WaveDashPage04::Added(System::SharedPtr<WaveDashPresentation> presentation)
{
    Celeste::WaveDashPage::Added(presentation);
    System::Details::LambdaCaptureHolder<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>>> _lch_textures = this->Presentation->get_Gfx()->GetAtlasSubtextures(u"playback/platforms");
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> &textures = _lch_textures.GetCapture();
    this->tutorial = System::MakeObject<WaveDashPlaybackTutorial>(u"wavedashppt", Microsoft::Xna::Framework::Vector2(-126.f, 0.f), Microsoft::Xna::Framework::Vector2(1.f, 1.f), Microsoft::Xna::Framework::Vector2(1.f, -1.f));
    auto self = System::SharedPtr<WaveDashPage04>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    this->tutorial->OnRender = System::Action<>(static_cast<std::function<void()>>([_lch_textures, &textures, self]() -> void
    {
        textures->idx_get((int32_t)(System::Math::Modulus(self->time,(float)textures->get_Count())))->DrawCentered(Microsoft::Xna::Framework::Vector2::get_Zero());
    })).template AddHeldVariable<System::Action<>>("textures", textures).template AddHeldVariable<System::Action<>>("self", self);
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPage04::Routine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->list = FancyText::Parse(Dialog::Get(u"WAVEDASH_PAGE4_LIST", nullptr), Celeste::WaveDashPage::get_Width(), 32, 1.f, System::Nullable<Microsoft::Xna::Framework::Color>(Microsoft::Xna::Framework::Color::get_Black() * 0.7f), nullptr);
    float delay = 0.f;
    while (this->listIndex < this->list->Nodes->get_Count())
    {
        if (System::ObjectExt::Is<FancyText::NewLine>(this->list->Nodes->idx_get(this->listIndex)))
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return base.PressButton ();
            
        }
        else
        {
            delay += 0.008f;
            if (delay >= 0.016f)
            {
                delay -= 0.016f;
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return 0.016f;
                
            }
        }
        this->listIndex++;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void WaveDashPage04::Update()
{
    this->time += Engine::get_DeltaTime() * 4.f;
    this->tutorial->Update();
}

void WaveDashPage04::Render()
{
    ActiveFont::DrawOutline(Dialog::Clean(u"WAVEDASH_PAGE4_TITLE", nullptr), Microsoft::Xna::Framework::Vector2(128.f, 100.f), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One() * 1.5f, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
    this->tutorial->Render(Microsoft::Xna::Framework::Vector2((float)Celeste::WaveDashPage::get_Width() / 2.f, (float)Celeste::WaveDashPage::get_Height() / 2.f - 100.f), 4.f);
    if (this->list != nullptr)
    {
        this->list->Draw(Microsoft::Xna::Framework::Vector2(160.f, (float)(Celeste::WaveDashPage::get_Height() - 400)), Microsoft::Xna::Framework::Vector2(0.f, 0.f), Microsoft::Xna::Framework::Vector2::get_One(), 1.f, 0, this->listIndex);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPage04::GetSharedMembers(System::Object::shared_members_type& result) const
{
    WaveDashPage::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPage04::tutorial", this->tutorial);
    result.Add("Celeste::WaveDashPage04::list", this->list);
}
#endif

} // namespace Celeste
