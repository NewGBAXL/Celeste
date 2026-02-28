#include "WaveDashPage02.h"

#include <system/scope_guard.h>
#include <system/collections/list.h>

#include "WaveDashPresentation.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Audio.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3499946048u, ::Celeste::WaveDashPage02::TitleText, ThisTypeBaseTypesInfo);

const float WaveDashPage02::TitleText::Scale = 1.5f;

WaveDashPage02::TitleText::TitleText(Microsoft::Xna::Framework::Vector2 pos, System::String text) : Width(0), ease(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = pos;
    this->Text = text;
    this->Width = ActiveFont::Measure(text).X * 1.5f;
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPage02::TitleText::Stamp()
{
    while (this->ease < 1.f)
    {
        this->ease = Calc::Approach(this->ease, 1.f, Engine::get_DeltaTime() * 4.f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void WaveDashPage02::TitleText::Render()
{
    if (this->ease <= 0.f)
    {
        return;
    }
    Microsoft::Xna::Framework::Vector2 scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + (1.f - Ease::CubeOut(this->ease))) * 1.5f;
    ActiveFont::DrawOutline(this->Text, this->Position + Microsoft::Xna::Framework::Vector2(this->Width / 2.f, ActiveFont::get_LineHeight() * 0.5f * 1.5f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), scale, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPage02::TitleText::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPage02::TitleText::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(2705360293u, ::Celeste::WaveDashPage02, ThisTypeBaseTypesInfo);

WaveDashPage02::WaveDashPage02()
    : title(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<WaveDashPage02::TitleText>>>())
    , listIndex(0), impossibleEase(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Transition = Celeste::WaveDashPage::Transitions::Rotate3D;
    this->ClearColor = Calc::HexToColor(u"fff2cc");
}

void WaveDashPage02::Added(System::SharedPtr<WaveDashPresentation> presentation)
{
    Celeste::WaveDashPage::Added(presentation);
}

System::SharedPtr<System::Collections::IEnumerator> WaveDashPage02::Routine()
{
    System::ArrayPtr<System::String> text = Dialog::Clean(u"WAVEDASH_PAGE2_TITLE", nullptr).Split(System::MakeArray<char16_t>({u'|'}));
    Microsoft::Xna::Framework::Vector2 pos(128.f, 128.f);
    int32_t num;
    for (int32_t i = 0; i < text->get_Length(); i = num + 1)
    {
        System::SharedPtr<WaveDashPage02::TitleText> item = System::MakeObject<WaveDashPage02::TitleText>(pos, text[i]);
        this->title->Add(item);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return item.Stamp ();
        
        pos.X += item->Width + ActiveFont::Measure(u' ').X * 1.5f;
        item.reset();
        num = i;
    }
    text.reset();
    pos = System::Default<Microsoft::Xna::Framework::Vector2>();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.PressButton ();
    
    this->list = FancyText::Parse(Dialog::Get(u"WAVEDASH_PAGE2_LIST", nullptr), Celeste::WaveDashPage::get_Width(), 32, 1.f, System::Nullable<Microsoft::Xna::Framework::Color>(Microsoft::Xna::Framework::Color::get_Black() * 0.7f), nullptr);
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
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return base.PressButton ();
    
    Audio::Play(u"event:/new_content/game/10_farewell/ppt_impossible");
    while (this->impossibleEase < 1.f)
    {
        this->impossibleEase = Calc::Approach(this->impossibleEase, 1.f, Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void WaveDashPage02::Update()
{
}

void WaveDashPage02::Render()
{
    
    {
        auto titleText_enumerator = (this->title)->GetEnumerator();
        while (titleText_enumerator->MoveNext())
        {
            auto&& titleText = titleText_enumerator->get_Current();
            
            titleText->Render();
        }
    }
    if (this->list != nullptr)
    {
        this->list->Draw(Microsoft::Xna::Framework::Vector2(160.f, 260.f), Microsoft::Xna::Framework::Vector2(0.f, 0.f), Microsoft::Xna::Framework::Vector2::get_One(), 1.f, 0, this->listIndex);
    }
    if (this->impossibleEase > 0.f)
    {
        System::SharedPtr<MTexture> mtexture = this->Presentation->get_Gfx()->idx_get(u"Guy Clip Art");
        float num = 0.75f;
        mtexture->Draw(Microsoft::Xna::Framework::Vector2((float)Celeste::WaveDashPage::get_Width() - (float)mtexture->get_Width() * num, (float)Celeste::WaveDashPage::get_Height() - 640.f * this->impossibleEase), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White(), num);
        Microsoft::Xna::Framework::Matrix transformMatrix = Microsoft::Xna::Framework::Matrix::CreateRotationZ(-0.5f + Ease::CubeIn(1.f - this->impossibleEase) * 8.f) * Microsoft::Xna::Framework::Matrix::CreateTranslation((float)(Celeste::WaveDashPage::get_Width() - 500), (float)(Celeste::WaveDashPage::get_Height() - 600), 0.f);
        Draw::get_SpriteBatch()->End();
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr, nullptr, transformMatrix);
        ActiveFont::Draw(Dialog::Clean(u"WAVEDASH_PAGE2_IMPOSSIBLE", nullptr), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * (2.f + (1.f - this->impossibleEase) * 0.5f), Microsoft::Xna::Framework::Color::get_Black() * this->impossibleEase);
        Draw::get_SpriteBatch()->End();
        Draw::get_SpriteBatch()->Begin();
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WaveDashPage02::GetSharedMembers(System::Object::shared_members_type& result) const
{
    WaveDashPage::GetSharedMembers(result);
    
    result.Add("Celeste::WaveDashPage02::title", this->title);
    result.Add("Celeste::WaveDashPage02::list", this->list);
}
#endif

} // namespace Celeste
