#include "HeightDisplay.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/convert.h>
#include <system/collections/ienumerator_ng.h>

#include "Tags.h"
#include "Session.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "Language.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "AudioTrackState.h"
#include "AudioState.h"
#include "Audio.h"
#include "AreaMode.h"
#include "AreaKey.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3888816306u, ::Celeste::HeightDisplay, ThisTypeBaseTypesInfo);

bool HeightDisplay::get_drawText()
{
    return this->index >= 0 && this->ease > 0.f && !System::String::IsNullOrEmpty(this->text);
}

HeightDisplay::HeightDisplay(int32_t index) : index(0), text(u""), leftText(u""), rightText(u""), leftSize(0)
    , rightSize(0), numberSize(0), height(0), approach(0), ease(0), pulse(0), setAudioProgression(false)
    , easingCamera(true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::Persistent)));
    this->index = index;
    System::String name = System::String(u"CH7_HEIGHT_") + ((index < 0) ? u"START" : System::Convert::ToString(index));
    if (index >= 0 && Dialog::Has(name, nullptr))
    {
        this->text = Dialog::Get(name, nullptr);
        this->text = this->text.ToUpper();
        this->height = (index + 1) * 500;
        this->approach = (float)(index * 500);
        int32_t num = this->text.IndexOf(u"{X}");
        this->leftText = this->text.Substring(0, num);
        this->leftSize = ActiveFont::Measure(this->leftText).X;
        this->rightText = this->text.Substring(num + 3);
        this->numberSize = ActiveFont::Measure(System::Convert::ToString(this->height)).X;
        this->rightSize = ActiveFont::Measure(this->rightText).X;
        this->size = ActiveFont::Measure(this->leftText + this->height + this->rightText);
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
}

void HeightDisplay::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->spawnedLevel = (System::AsCast<Celeste::Level>(scene))->Session->Level;
}

System::SharedPtr<System::Collections::IEnumerator> HeightDisplay::Routine()
{
    System::SharedPtr<Player> player;
    for (; ; )
    {
        player = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (player != nullptr && (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session->Level != this->spawnedLevel)
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->StepAudioProgression();
    this->easingCamera = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CameraUp(), true));
    if (!System::String::IsNullOrEmpty(this->text) && this->index >= 0)
    {
        Audio::Play(u"event:/game/07_summit/altitude_count");
    }
    while ((this->ease += Engine::get_DeltaTime() / 0.15f) < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    while (this->approach < (float)this->height && !player->OnGround(1))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->approach = (float)this->height;
    this->pulse = 1.f;
    while ((this->pulse -= Engine::get_DeltaTime() * 4.f) > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->pulse = 0.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    while ((this->ease -= Engine::get_DeltaTime() / 0.15f) > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> HeightDisplay::CameraUp()
{
    this->easingCamera = true;
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 1.5f)
    {
        level->Camera->Y = (float)(level->get_Bounds().get_Bottom() - 180) + 64.f * (1.f - Ease::CubeOut(p));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void HeightDisplay::StepAudioProgression()
{
    System::SharedPtr<Session> session = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session;
    if (!this->setAudioProgression && this->index >= 0 && session->Area.Mode == Celeste::AreaMode::Normal)
    {
        this->setAudioProgression = true;
        int32_t num = this->index + 1;
        if (num <= 5)
        {
            session->Audio->Music->set_Progress(num);
        }
        else
        {
            session->Audio->Music->set_Event(u"event:/music/lvl7/final_ascent");
        }
        session->Audio->Apply(false);
    }
}

void HeightDisplay::Update()
{
    if (this->index >= 0 && this->ease > 0.f)
    {
        if ((float)this->height - this->approach > 100.f)
        {
            this->approach += 1000.f * Engine::get_DeltaTime();
        }
        else if ((float)this->height - this->approach > 25.f)
        {
            this->approach += 200.f * Engine::get_DeltaTime();
        }
        else if ((float)this->height - this->approach > 5.f)
        {
            this->approach += 50.f * Engine::get_DeltaTime();
        }
        else if ((float)this->height - this->approach > 0.f)
        {
            this->approach += 10.f * Engine::get_DeltaTime();
        }
        else
        {
            this->approach = (float)this->height;
        }
    }
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (!this->easingCamera)
    {
        level->Camera->Y = (float)(level->get_Bounds().get_Bottom() - 180 + 64);
    }
    Monocle::Entity::Update();
}

void HeightDisplay::Render()
{
    if (Monocle::Entity::get_Scene()->Paused)
    {
        return;
    }
    if (this->get_drawText())
    {
        Microsoft::Xna::Framework::Vector2 vector = Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) / 2.f;
        float scaleFactor = 1.2f + this->pulse * 0.2f;
        Microsoft::Xna::Framework::Vector2 vector2 = this->size * scaleFactor;
        float num = Ease::SineInOut(this->ease);
        Microsoft::Xna::Framework::Vector2 vector3(1.f, num);
        Draw::Rect(vector.X - (vector2.X + 64.f) * 0.5f * vector3.X, vector.Y - (vector2.Y + 32.f) * 0.5f * vector3.Y, (vector2.X + 64.f) * vector3.X, (vector2.Y + 32.f) * vector3.Y, Microsoft::Xna::Framework::Color::get_Black());
        Microsoft::Xna::Framework::Vector2 vector4 = vector + Microsoft::Xna::Framework::Vector2(-vector2.X * 0.5f, 0.f);
        Microsoft::Xna::Framework::Vector2 scale = vector3 * scaleFactor;
        Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White() * num;
        ActiveFont::Draw(this->leftText, vector4, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), scale, color);
        ActiveFont::Draw(this->rightText, vector4 + Microsoft::Xna::Framework::Vector2::get_UnitX() * (this->leftSize + this->numberSize) * scaleFactor, Microsoft::Xna::Framework::Vector2(0.f, 0.5f), scale, color);
        ActiveFont::Draw(System::Convert::ToString(((int32_t)this->approach)), vector4 + Microsoft::Xna::Framework::Vector2::get_UnitX() * (this->leftSize + this->numberSize * 0.5f) * scaleFactor, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), scale, color);
    }
}

void HeightDisplay::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    this->StepAudioProgression();
    Monocle::Entity::Removed(scene);
}

HeightDisplay::~HeightDisplay()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void HeightDisplay::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::HeightDisplay::size", this->size);
}
#endif

} // namespace Celeste
