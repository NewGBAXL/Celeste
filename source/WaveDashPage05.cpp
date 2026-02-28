#include "WaveDashPage05.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>

#include "WaveDashPresentation.h"
#include "WaveDashPlaybackTutorial.h"
#include "PlayerPlayback.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Language.h"
#include "Dialog.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2009491130u, ::Celeste::WaveDashPage05::Display, ThisTypeBaseTypesInfo);

void WaveDashPage05::Display::_anonymous_method_0()
{
    Draw::Line(-64.f, 20.f, 64.f, 20.f, Microsoft::Xna::Framework::Color::get_Black());
}

WaveDashPage05::Display::Display(Microsoft::Xna::Framework::Vector2 position, System::String text, System::String tutorial, Microsoft::Xna::Framework::Vector2 tutorialOffset)
    : xEase(0), time(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    this->Info = FancyText::Parse(text, 896, 8, 1.f, System::Nullable<Microsoft::Xna::Framework::Color>(Microsoft::Xna::Framework::Color::get_Black() * 0.6f), nullptr);
    this->Tutorial = System::MakeObject<WaveDashPlaybackTutorial>(tutorial, tutorialOffset, Microsoft::Xna::Framework::Vector2(1.f, 1.f), Microsoft::Xna::Framework::Vector2(1.f, 1.f));
    this->Tutorial->OnRender = &WaveDashPage05::Display::_anonymous_method_0;
    this->routine = System::MakeObject<Coroutine>(this->Routine(), true);
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPage05::Display::Routine()
{
    System::SharedPtr<PlayerPlayback> playback = this->Tutorial->get_Playback();
    int32_t step = 0;
    for (; ; )
    {
        int32_t frameIndex = playback->get_FrameIndex();
        if (step % 2 == 0)
        {
            this->Tutorial->Update();
        }
        if (frameIndex != playback->get_FrameIndex() && playback->get_FrameIndex() == playback->get_FrameCount() - 1)
        {
            while (this->time < 3.f)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.1f;
            
            while (this->xEase < 1.f)
            {
                this->xEase = Calc::Approach(this->xEase, 1.f, Engine::get_DeltaTime() * 4.f);
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
            this->xEase = 1.f;
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.5f;
            
            this->xEase = 0.f;
            this->time = 0.f;
        }
        int32_t num = step;
        step = num + 1;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void WaveDashPage05::Display::Update()
{
    this->time += Engine::get_DeltaTime();
    this->routine->Update();
}

void WaveDashPage05::Display::Render()
{
    this->Tutorial->Render(this->Position, 4.f);
    this->Info->DrawJustifyPerLine(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * 200.f, Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.8f, 1.f, 0, std::numeric_limits<int32_t>::max());
    if (this->xEase > 0.f)
    {
        Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector((1.f - this->xEase) * 0.1f + 0.7853982f, 1.f);
        Microsoft::Xna::Framework::Vector2 value = Calc::Perpendicular(vector);
        float num = 0.5f + (1.f - this->xEase) * 0.5f;
        float thickness = 64.f * num;
        float scaleFactor = 300.f * num;
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        Draw::Line(position - vector * scaleFactor, position + vector * scaleFactor, Microsoft::Xna::Framework::Color::get_Red(), thickness);
        Draw::Line(position - value * scaleFactor, position + value * scaleFactor, Microsoft::Xna::Framework::Color::get_Red(), thickness);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPage05::Display::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPage05::Display::Position", this->Position);
    result.Add("Celeste::WaveDashPage05::Display::Info", this->Info);
    result.Add("Celeste::WaveDashPage05::Display::Tutorial", this->Tutorial);
    result.Add("Celeste::WaveDashPage05::Display::routine", this->routine);
}
#endif


RTTI_INFO_IMPL_HASH(2705360296u, ::Celeste::WaveDashPage05, ThisTypeBaseTypesInfo);

WaveDashPage05::WaveDashPage05()
    : displays(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<WaveDashPage05::Display>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Transition = Celeste::WaveDashPage::Transitions::Spiral;
    this->ClearColor = Calc::HexToColor(u"fff2cc");
}

void WaveDashPage05::Added(System::SharedPtr<WaveDashPresentation> presentation)
{
    Celeste::WaveDashPage::Added(presentation);
    this->displays->Add(System::MakeObject<WaveDashPage05::Display>(Microsoft::Xna::Framework::Vector2((float)Celeste::WaveDashPage::get_Width() * 0.28f, (float)(Celeste::WaveDashPage::get_Height() - 600)), Dialog::Get(u"WAVEDASH_PAGE5_INFO1", nullptr), u"too_close", Microsoft::Xna::Framework::Vector2(-50.f, 20.f)));
    this->displays->Add(System::MakeObject<WaveDashPage05::Display>(Microsoft::Xna::Framework::Vector2((float)Celeste::WaveDashPage::get_Width() * 0.72f, (float)(Celeste::WaveDashPage::get_Height() - 600)), Dialog::Get(u"WAVEDASH_PAGE5_INFO2", nullptr), u"too_far", Microsoft::Xna::Framework::Vector2(-50.f, -35.f)));
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPage05::Routine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void WaveDashPage05::Update()
{
    auto display_enumerator = (this->displays)->GetEnumerator();
    while (display_enumerator->MoveNext())
    {
        auto&& display = display_enumerator->get_Current();
        
        display->Update();
    }
}

void WaveDashPage05::Render()
{
    ActiveFont::DrawOutline(Dialog::Clean(u"WAVEDASH_PAGE5_TITLE", nullptr), Microsoft::Xna::Framework::Vector2(128.f, 100.f), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One() * 1.5f, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
    
    {
        auto display_enumerator = (this->displays)->GetEnumerator();
        while (display_enumerator->MoveNext())
        {
            auto&& display = display_enumerator->get_Current();
            
            display->Render();
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPage05::GetSharedMembers(System::Object::shared_members_type& result) const
{
    WaveDashPage::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPage05::displays", this->displays);
}
#endif

} // namespace Celeste
