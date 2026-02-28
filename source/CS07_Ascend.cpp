#include "CS07_Ascend.h"

#include <system/math.h>
#include <system/collections/ienumerator_ng.h>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "HeightDisplay.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "BadelineDummy.h"
#include "BadelineAutoAnimator.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(535574633u, ::Celeste::CS07_Ascend, ThisTypeBaseTypesInfo);

CS07_Ascend::CS07_Ascend(int32_t index, System::String cutscene, bool dark) : CutsceneEntity(true, false), index(0)
    , spinning(false), dark(false)
{
    this->index = index;
    this->cutscene = cutscene;
    this->dark = dark;
}

void CS07_Ascend::OnBegin(System::SharedPtr<Celeste::Level> level)
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Cutscene(), true));
}

System::SharedPtr<System::Collections::IEnumerator> CS07_Ascend::Cutscene()
{
    while ((this->player = Celeste::CutsceneEntity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >()) == nullptr)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->origin = this->player->Position;
    Audio::Play(u"event:/char/badeline/maddy_split");
    this->player->CreateSplitParticles();
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    this->Level->Displacement->AddBurst(this->player->Position, 0.4f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    this->player->Dashes = 1;
    this->player->Facing = Celeste::Facings::Right;
    Celeste::CutsceneEntity::get_Scene()->Add(this->badeline = System::MakeObject<BadelineDummy>(this->player->Position));
    this->badeline->AutoAnimator->Enabled = false;
    this->spinning = true;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->SpinCharacters(), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return Textbox.Say (this.cutscene, new Func<IEnumerator>[0]);
    
    Audio::Play(u"event:/char/badeline/maddy_join");
    this->spinning = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->badeline->RemoveSelf();
    this->player->Dashes = 2;
    this->player->CreateSplitParticles();
    Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Medium);
    this->Level->Displacement->AddBurst(this->player->Position, 0.4f, 8.f, 32.f, 0.5f, nullptr, nullptr);
    Celeste::CutsceneEntity::EndCutscene(this->Level, true);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CS07_Ascend::SpinCharacters()
{
    float dist = 0.f;
    Microsoft::Xna::Framework::Vector2 center = this->player->Position;
    float timer = 1.5707964f;
    this->player->Sprite->Play(u"spin", false, false);
    this->badeline->Sprite->Play(u"spin", false, false);
    this->badeline->Sprite->Scale.X = 1.f;
    while (this->spinning || dist > 0.f)
    {
        dist = Calc::Approach(dist, this->spinning ? 1.f : 0.f, Engine::get_DeltaTime() * 4.f);
        int32_t num = (int32_t)(timer / 6.2831855f * 14.f + 10.f);
        float num2 = (float)System::Math::Sin((double)timer);
        float num3 = (float)System::Math::Cos((double)timer);
        float num4 = Ease::CubeOut(dist) * 32.f;
        this->player->Sprite->SetAnimationFrame(num);
        this->badeline->Sprite->SetAnimationFrame(num + 7);
        this->player->Position = center - Microsoft::Xna::Framework::Vector2(num2 * num4, num3 * dist * 8.f);
        this->badeline->Position = center + Microsoft::Xna::Framework::Vector2(num2 * num4, num3 * dist * 8.f);
        timer -= Engine::get_DeltaTime() * 2.f;
        if (timer <= 0.f)
        {
            timer += 6.2831855f;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CS07_Ascend::OnEnd(System::SharedPtr<Celeste::Level> level)
{
    if (this->badeline != nullptr)
    {
        this->badeline->RemoveSelf();
    }
    if (this->player != nullptr)
    {
        this->player->Dashes = 2;
        this->player->Position = this->origin;
    }
    if (!this->dark)
    {
        level->Add(System::MakeObject<HeightDisplay>(this->index));
    }
}

CS07_Ascend::~CS07_Ascend()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CS07_Ascend::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CutsceneEntity::GetSharedMembers(result);
    
    result.Add("Celeste::CS07_Ascend::badeline", this->badeline);
    result.Add("Celeste::CS07_Ascend::player", this->player);
    result.Add("Celeste::CS07_Ascend::origin", this->origin);
}
#endif

} // namespace Celeste
