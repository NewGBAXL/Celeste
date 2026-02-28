#include "PreviewRecording.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/io/file.h>

#include "PlayerSpriteMode.h"
#include "PlayerPlayback.h"
#include "PlayerHair.h"
#include "PlaybackData.h"
#include "Monocle/MInput.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(695216530u, ::Celeste::PreviewRecording, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Matrix PreviewRecording::get_Matrix()
{
    return Microsoft::Xna::Framework::Matrix::CreateScale(1920.f / this->ScreenWidth) * Engine::ScreenMatrix;
}

PreviewRecording::PreviewRecording(System::String filename) : ScreenWidth(640.f), ScreenHeight(360.f), Width(0)
    , Height(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Filename = filename;
    System::ArrayPtr<uint8_t> buffer = System::IO::File::ReadAllBytes(filename);
    this->Timeline = PlaybackData::Import(buffer);
    float num = std::numeric_limits<float>::max();
    float num2 = std::numeric_limits<float>::lowest();
    float num3 = std::numeric_limits<float>::lowest();
    float num4 = std::numeric_limits<float>::max();
    
    {
        auto chaserState_enumerator = (this->Timeline)->GetEnumerator();
        while (chaserState_enumerator->MoveNext())
        {
            auto&& chaserState = chaserState_enumerator->get_Current();
            
            num = System::Math::Min(chaserState.Position.X, num);
            num2 = System::Math::Max(chaserState.Position.X, num2);
            num4 = System::Math::Min(chaserState.Position.Y, num4);
            num3 = System::Math::Max(chaserState.Position.Y, num3);
        }
    }
    this->Width = (float)((int32_t)(num2 - num));
    this->Height = (float)((int32_t)(num3 - num4));
    Monocle::Scene::Add(this->entity = System::MakeObject<PlayerPlayback>(Microsoft::Xna::Framework::Vector2((this->ScreenWidth - this->Width) / 2.f - num, (this->ScreenHeight - this->Height) / 2.f - num4), Celeste::PlayerSpriteMode::Madeline, this->Timeline));
}

void PreviewRecording::Update()
{
    if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::A))
    {
        this->entity->TrimStart = System::Math::Max(0.f, this->entity->TrimStart -= Engine::get_DeltaTime());
    }
    if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::D))
    {
        this->entity->TrimStart = System::Math::Min(this->entity->Duration, this->entity->TrimStart += Engine::get_DeltaTime());
    }
    if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::Left))
    {
        this->entity->TrimEnd = System::Math::Max(0.f, this->entity->TrimEnd -= Engine::get_DeltaTime());
    }
    if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::Right))
    {
        this->entity->TrimEnd = System::Math::Min(this->entity->Duration, this->entity->TrimEnd += Engine::get_DeltaTime());
    }
    if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::LeftControl) && MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::S))
    {
        while (this->Timeline->idx_get(0).TimeStamp < this->entity->TrimStart)
        {
            this->Timeline->RemoveAt(0);
        }
        while (this->Timeline->idx_get(this->Timeline->get_Count() - 1).TimeStamp > this->entity->TrimEnd)
        {
            this->Timeline->RemoveAt(this->Timeline->get_Count() - 1);
        }
        PlaybackData::Export(this->Timeline, this->Filename);
        Engine::set_Scene(System::MakeObject<PreviewRecording>(this->Filename));
    }
    Monocle::Scene::Update();
    this->entity->Hair->AfterUpdate();
}

void PreviewRecording::Render()
{
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, Engine::ScreenMatrix);
    ActiveFont::Draw(u"A/D:        Move Start Trim", Microsoft::Xna::Framework::Vector2(8.f, 8.f), Microsoft::Xna::Framework::Vector2(0.f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.5f, Microsoft::Xna::Framework::Color::get_White());
    ActiveFont::Draw(u"Left/Right: Move End Trim", Microsoft::Xna::Framework::Vector2(8.f, 32.f), Microsoft::Xna::Framework::Vector2(0.f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.5f, Microsoft::Xna::Framework::Color::get_White());
    ActiveFont::Draw(u"CTRL+S: Save New Trim", Microsoft::Xna::Framework::Vector2(8.f, 56.f), Microsoft::Xna::Framework::Vector2(0.f, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.5f, Microsoft::Xna::Framework::Color::get_White());
    Draw::get_SpriteBatch()->End();
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, nullptr, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, this->get_Matrix());
    Draw::HollowRect((this->ScreenWidth - this->Width) / 2.f - 16.f, (this->ScreenHeight - this->Height) / 2.f - 16.f, this->Width + 32.f, this->Height + 32.f, Microsoft::Xna::Framework::Color::get_Red() * 0.6f);
    Draw::HollowRect((this->ScreenWidth - 320.f) / 2.f, (this->ScreenHeight - 180.f) / 2.f, 320.f, 180.f, Microsoft::Xna::Framework::Color::get_White() * 0.6f);
    if (this->entity->Visible)
    {
        this->entity->Render();
    }
    Draw::Rect(32.f, this->ScreenHeight - 48.f, this->ScreenWidth - 64.f, 16.f, Microsoft::Xna::Framework::Color::get_DarkGray());
    Draw::Rect(32.f, this->ScreenHeight - 48.f, (this->ScreenWidth - 64.f) * (this->entity->get_Time() / this->entity->Duration), 16.f, Microsoft::Xna::Framework::Color::get_White());
    Draw::Rect(32.f + (this->ScreenWidth - 64.f) * (this->entity->get_Time() / this->entity->Duration) - 2.f, this->ScreenHeight - 48.f, 4.f, 16.f, Microsoft::Xna::Framework::Color::get_LimeGreen());
    Draw::Rect(32.f + (this->ScreenWidth - 64.f) * (this->entity->TrimStart / this->entity->Duration) - 2.f, this->ScreenHeight - 48.f, 4.f, 16.f, Microsoft::Xna::Framework::Color::get_Red());
    Draw::Rect(32.f + (this->ScreenWidth - 64.f) * (this->entity->TrimEnd / this->entity->Duration) - 2.f, this->ScreenHeight - 48.f, 4.f, 16.f, Microsoft::Xna::Framework::Color::get_Red());
    Draw::get_SpriteBatch()->End();
}

PreviewRecording::~PreviewRecording()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PreviewRecording::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::PreviewRecording::Timeline", this->Timeline);
    result.Add("Celeste::PreviewRecording::entity", this->entity);
}
#endif

} // namespace Celeste
