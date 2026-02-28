#include "NPC05_Badeline.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "VertexLight.h"
#include "TransitionListener.h"
#include "TrailManager.h"
#include "Tags.h"
#include "SoundSource.h"
#include "SoundEmitter.h"
#include "Session.h"
#include "PlayerSprite.h"
#include "PlayerHair.h"
#include "Player.h"
#include "Monocle/Tween.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "EntityData.h"
#include "CS05_Badeline.h"
#include "BadelineOldsite.h"
#include "BadelineDummy.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3317539062u, ::Celeste::NPC05_Badeline, ThisTypeBaseTypesInfo);

const System::String NPC05_Badeline::FirstLevel = u"c-00";
const System::String NPC05_Badeline::SecondLevel = u"c-01";
const System::String NPC05_Badeline::ThirdLevel = u"c-01b";

void NPC05_Badeline::_anonymous_method_0(System::SharedPtr<NPC05_Badeline> self, float f)
{
    if (this->shadow != nullptr)
    {
        this->shadow->Hair->Alpha = 1.f - System::Math::Min(1.f, f * 2.f);
        this->shadow->Sprite->Color = Microsoft::Xna::Framework::Color::get_White() * this->shadow->Hair->Alpha;
        this->shadow->Light->Alpha = this->shadow->Hair->Alpha;
    }
}

NPC05_Badeline::NPC05_Badeline(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : NPC(data->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->nodes = data->NodesOffset(offset);
    Monocle::Entity::Add(this->moveSfx = System::MakeObject<SoundSource>());
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<TransitionListener>(); tmp_0->OnOut = std::bind(&NPC05_Badeline::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1); return tmp_0; }());
}

void NPC05_Badeline::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if (System::ObjectExt::Equals(Celeste::NPC::get_Session()->Level, u"c-00"))
    {
        if (!Celeste::NPC::get_Session()->GetLevelFlag(u"c-01"))
        {
            scene->Add(this->shadow = System::MakeObject<BadelineDummy>(this->Position));
            this->shadow->set_Depth(-1000000);
            Monocle::Entity::Add(System::MakeObject<Coroutine>(this->FirstScene(), true));
        }
        else
        {
            Monocle::Entity::RemoveSelf();
        }
    }
    else if (System::ObjectExt::Equals(Celeste::NPC::get_Session()->Level, u"c-01"))
    {
        if (!Celeste::NPC::get_Session()->GetLevelFlag(u"c-01b"))
        {
            int32_t num = 0;
            while (num < 4 && Celeste::NPC::get_Session()->GetFlag(CS05_Badeline::GetFlag(num)))
            {
                num++;
            }
            if (num >= 4)
            {
                Monocle::Entity::RemoveSelf();
            }
            else
            {
                Microsoft::Xna::Framework::Vector2 position = this->Position;
                if (num > 0)
                {
                    position = this->nodes[num - 1];
                }
                scene->Add(this->shadow = System::MakeObject<BadelineDummy>(position));
                this->shadow->set_Depth(-1000000);
                Monocle::Entity::Add(System::MakeObject<Coroutine>(this->SecondScene(num), true));
            }
        }
        else
        {
            Monocle::Entity::RemoveSelf();
        }
    }
    this->levelBounds = (System::AsCast<Celeste::Level>(scene))->get_Bounds();
}

System::SharedPtr<System::Collections::IEnumerator> NPC05_Badeline::FirstScene()
{
    this->shadow->Sprite->Scale.X = -1.f;
    this->shadow->FloatSpeed = 150.f;
    bool playerHasFallen = false;
    bool startedMusic = false;
    System::SharedPtr<Player> player;
    for (; ; )
    {
        player = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (player != nullptr && player->get_Y() > (float)(this->Level->get_Bounds().get_Top() + 180) && !player->OnGround(1) && !playerHasFallen)
        {
            player->StateMachine->set_State(20);
            playerHasFallen = true;
        }
        if (player != nullptr && playerHasFallen && !startedMusic && player->OnGround(1))
        {
            this->Level->Session->Audio->Music->Event = u"event:/music/lvl5/middle_temple";
            this->Level->Session->Audio->Apply(false);
            startedMusic = true;
        }
        if (player != nullptr && player->get_X() > Celeste::NPC::get_X() - 64.f && player->get_Y() > Celeste::NPC::get_Y() - 32.f)
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->MoveToNode(0, false);
    while (this->shadow->get_X() < (float)(this->Level->get_Bounds().get_Right() + 8))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        if (player->get_X() > this->shadow->get_X() - 24.f)
        {
            this->shadow->set_X(player->get_X() + 24.f);
        }
    }
    Celeste::NPC::get_Scene()->Remove(this->shadow);
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> NPC05_Badeline::SecondScene(int32_t startIndex)
{
    this->shadow->Sprite->Scale.X = -1.f;
    this->shadow->FloatSpeed = 300.f;
    this->shadow->FloatAccel = 400.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    int32_t index = startIndex;
    while (index < this->nodes->get_Length())
    {
        System::SharedPtr<Player> player = Celeste::NPC::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        while (player == nullptr || (player->Position - this->shadow->Position).Length() > 70.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        if (index < 4 && !Celeste::NPC::get_Session()->GetFlag(CS05_Badeline::GetFlag(index)))
        {
            System::SharedPtr<CS05_Badeline> cutscene = System::MakeObject<CS05_Badeline>(player, System::MakeSharedPtr(this), this->shadow, index);
            Celeste::NPC::get_Scene()->Add(cutscene);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
            while (cutscene->get_Scene() != nullptr)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
            int32_t num = index;
            index = num + 1;
            cutscene.reset();
        }
        player.reset();
    }
    System::setter_or_wrap(this, &NPC::get_Tag, &NPC::set_Tag, Tags::TransitionUpdate);
    System::setter_or_wrap(this->shadow.GetPointer(), &BadelineDummy::get_Tag, &BadelineDummy::set_Tag, Tags::TransitionUpdate);
    Celeste::NPC::get_Scene()->Remove(this->shadow);
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void NPC05_Badeline::MoveToNode(int32_t index, bool chatMove /* = true*/)
{
    if (chatMove)
    {
        this->moveSfx->Play(u"event:/char/badeline/temple_move_chats", nullptr, 0.f);
    }
    else
    {
        SoundEmitter::Play(u"event:/char/badeline/temple_move_first", System::MakeSharedPtr(this), nullptr);
    }
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_start = this->shadow->Position;
    Microsoft::Xna::Framework::Vector2 &start = _lch_start.GetCapture();
    System::Details::LambdaCaptureHolder<Microsoft::Xna::Framework::Vector2> _lch_end = this->nodes[index];
    Microsoft::Xna::Framework::Vector2 &end = _lch_end.GetCapture();
    System::SharedPtr<Tween> tween = Tween::Create(Monocle::Tween::TweenMode::Oneshot, Ease::CubeInOut, 0.5f, true);
    auto self = System::SharedPtr<NPC05_Badeline>(this);
    // TO DO: The lambda expression captures this by the strong reference, and is assigned to the class field or property
    tween->OnUpdate = System::Action<System::SharedPtr<Tween>>(static_cast<std::function<void(System::SharedPtr<Tween> t)>>([_lch_start, &start, _lch_end, &end, self](System::SharedPtr<Tween> t) -> void
    {
        self->shadow->Position = Microsoft::Xna::Framework::Vector2::Lerp(start, end, t->get_Eased());
        if (self->get_Scene()->OnInterval(0.03f))
        {
            self->SceneAs<System::SharedPtr<Celeste::Level> >()->ParticlesFG->Emit(BadelineOldsite::P_Vanish, 2, self->shadow->Position + Microsoft::Xna::Framework::Vector2(0.f, -6.f), Microsoft::Xna::Framework::Vector2::get_One() * 2.f);
        }
        if (t->get_Eased() >= 0.1f && t->get_Eased() <= 0.9f && self->get_Scene()->OnInterval(0.05f))
        {
            TrailManager::Add(self->shadow, Microsoft::Xna::Framework::Color::get_Red(), 0.5f, false, false);
        }
    })).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("start", start).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("end", end).template AddHeldVariable<System::Action<System::SharedPtr<Tween>>>("self", self);
    Monocle::Entity::Add(tween);
}

void NPC05_Badeline::SnapToNode(int32_t index)
{
    this->shadow->Position = this->nodes[index];
}

NPC05_Badeline::~NPC05_Badeline()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NPC05_Badeline::GetSharedMembers(System::Object::shared_members_type& result) const
{
    NPC::GetSharedMembers(result);
    
    result.Add("Celeste::NPC05_Badeline::shadow", this->shadow);
    result.Add("Celeste::NPC05_Badeline::nodes", this->nodes);
    result.Add("Celeste::NPC05_Badeline::levelBounds", this->levelBounds);
    result.Add("Celeste::NPC05_Badeline::moveSfx", this->moveSfx);
}
#endif

} // namespace Celeste
