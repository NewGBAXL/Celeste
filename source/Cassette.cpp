#include "Cassette.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/default.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>

#include "VertexLight.h"
#include "Tags.h"
#include "SaveData.h"
#include "SandwichLava.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Wiggler.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/PixelFontSize.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Hitbox.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Language.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Dialog.h"
#include "Celeste.h"
#include "CassetteBlockManager.h"
#include "BloomPoint.h"
#include "Audio.h"
#include "AreaStats.h"
#include "AreaKey.h"
#include "ActiveFont.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4201281039u, ::Celeste::Cassette::UnlockedBSide, ThisTypeBaseTypesInfo);

void Cassette::UnlockedBSide::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::PauseUpdate)));
    this->text = ActiveFont::get_FontSize()->AutoNewline(Dialog::Clean(u"UI_REMIX_UNLOCKED", nullptr), 900);
    Monocle::Entity::set_Depth(-10000);
}

System::SharedPtr<System::Collections::IEnumerator> Cassette::UnlockedBSide::EaseIn()
{
    System::SharedPtr<Monocle::Scene> scene = Monocle::Entity::get_Scene();
    while ((this->alpha += Engine::get_DeltaTime() / 0.5f) < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->alpha = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.5f;
    
    this->waitForKeyPress = true;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> Cassette::UnlockedBSide::EaseOut()
{
    this->waitForKeyPress = false;
    while ((this->alpha -= Engine::get_DeltaTime() / 0.5f) > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->alpha = 0.f;
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Cassette::UnlockedBSide::Update()
{
    this->timer += Engine::get_DeltaTime();
    Monocle::Entity::Update();
}

void Cassette::UnlockedBSide::Render()
{
    float num = Ease::CubeOut(this->alpha);
    Microsoft::Xna::Framework::Vector2 value = Celeste::Celeste::get_TargetCenter() + Microsoft::Xna::Framework::Vector2(0.f, 64.f);
    Microsoft::Xna::Framework::Vector2 value2 = Microsoft::Xna::Framework::Vector2::get_UnitY() * 64.f * (1.f - num);
    Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * num * 0.8f);
    GFX::Gui->idx_get(u"collectables/cassette")->DrawJustified(value - value2 + Microsoft::Xna::Framework::Vector2(0.f, 32.f), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Color::get_White() * num);
    ActiveFont::Draw(this->text, value + value2, Microsoft::Xna::Framework::Vector2(0.5f, 0.f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_White() * num);
    if (this->waitForKeyPress)
    {
        GFX::Gui->idx_get(u"textboxbutton")->DrawCentered(Microsoft::Xna::Framework::Vector2(1824.f, (float)(984 + ((System::Math::Modulus(this->timer,1.f) < 0.25f) ? 6 : 0))));
    }
}

Cassette::UnlockedBSide::UnlockedBSide() : alpha(0), waitForKeyPress(false), timer(0)
{
}

Cassette::UnlockedBSide::~UnlockedBSide()
{
}


RTTI_INFO_IMPL_HASH(224605351u, ::Celeste::Cassette, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Cassette::P_Shine;
System::SharedPtr<Monocle::ParticleType> Cassette::P_Collect;

Cassette::Cassette(Microsoft::Xna::Framework::Vector2 position, System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes)
    : Entity(position), IsGhost(false), collected(false), collecting(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(16.f, 16.f, -8.f, -8.f));
    this->nodes = nodes;
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&Cassette::OnPlayer, this)), nullptr, nullptr));
}

Cassette::Cassette(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Cassette(data->Position + offset, data->NodesOffset(offset))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void Cassette::_anonymous_method_0(System::SharedPtr<Cassette> self, float f)
{
    this->sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + f * 0.25f);
}

void Cassette::_anonymous_method_1(System::SharedPtr<Cassette> self, float f)
{
    this->sprite->set_Y((System::setter_wrap(static_cast<VertexLight*>(this->light.GetPointer()), &VertexLight::set_Y, (System::setter_wrap(static_cast<BloomPoint*>(this->bloom.GetPointer()), &BloomPoint::set_Y, f * 2.f)))));
}

void Cassette::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->IsGhost = SaveData::Instance->Areas->idx_get(Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->Area->ID)->Cassette;
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(this->IsGhost ? System::String(u"cassetteGhost") : System::String(u"cassette")));
    this->sprite->Play(u"idle", false, false);
    Monocle::Entity::Add(this->scaleWiggler = Wiggler::Create(0.25f, 4.f, static_cast<System::Action<float>>(std::bind(&Cassette::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    Monocle::Entity::Add(this->bloom = System::MakeObject<BloomPoint>(0.25f, 16.f));
    Monocle::Entity::Add(this->light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_White(), 0.4f, 32, 64));
    Monocle::Entity::Add(this->hover = System::MakeObject<SineWave>(0.5f, 0.f));
    this->hover->OnUpdate = std::bind(&Cassette::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1);
    if (this->IsGhost)
    {
        this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * 0.8f;
    }
}

void Cassette::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::SceneEnd(scene);
    Audio::Stop(this->remixSfx, true);
}

void Cassette::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    Audio::Stop(this->remixSfx, true);
}

void Cassette::Update()
{
    Monocle::Entity::Update();
    if (!this->collecting && Monocle::Entity::get_Scene()->OnInterval(0.1f))
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(Cassette::P_Shine, 1, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2(12.f, 10.f));
    }
}

void Cassette::OnPlayer(System::SharedPtr<Player> player)
{
    if (!this->collected)
    {
        if (player != nullptr)
        {
            player->RefillStamina();
        }
        Audio::Play(u"event:/game/general/cassette_get", this->Position);
        this->collected = true;
        Celeste::Celeste::Freeze(0.1f);
        Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CollectRoutine(player), true));
    }
}

System::SharedPtr<System::Collections::IEnumerator> Cassette::CollectRoutine(System::SharedPtr<Player> player)
{
    this->collecting = true;
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    System::SharedPtr<CassetteBlockManager> cbm = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<CassetteBlockManager> >();
    level->PauseLock = true;
    level->Frozen = true;
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::FrozenUpdate));
    level->Session->Cassette = true;
    level->Session->RespawnPoint = System::Nullable<Microsoft::Xna::Framework::Vector2>(level->GetSpawnPoint(this->nodes[1]));
    level->Session->UpdateLevelStartDashes();
    SaveData::Instance->RegisterCassette(level->Session->Area);
    if (cbm != nullptr)
    {
        cbm->StopBlocks();
    }
    Monocle::Entity::set_Depth(-1000000);
    level->Shake(0.3f);
    level->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    level->Displacement->Clear();
    Microsoft::Xna::Framework::Vector2 camWas = level->Camera->Position;
    Microsoft::Xna::Framework::Vector2 camTo = Calc::Clamp((this->Position - Microsoft::Xna::Framework::Vector2(160.f, 90.f)), (float)(level->get_Bounds().get_Left() - 64), (float)(level->get_Bounds().get_Top() - 32), (float)(level->get_Bounds().get_Right() + 64 - 320), (float)(level->get_Bounds().get_Bottom() + 32 - 180));
    level->Camera->Position = camTo;
    level->ZoomSnap(Calc::Clamp((this->Position - level->Camera->Position), 60.f, 60.f, 260.f, 120.f), 2.f);
    this->sprite->Play(u"spin", true, false);
    this->sprite->Rate = 2.f;
    for (float p = 0.f; p < 1.5f; p += Engine::get_DeltaTime())
    {
        this->sprite->Rate += Engine::get_DeltaTime() * 4.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->sprite->Rate = 0.f;
    this->sprite->SetAnimationFrame(0);
    this->scaleWiggler->Start();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    Microsoft::Xna::Framework::Vector2 from = this->Position;
    Microsoft::Xna::Framework::Vector2 to(Monocle::Entity::get_X(), level->Camera->Top - 16.f);
    float duration = 0.4f;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / duration)
    {
        this->sprite->Scale.X = Microsoft::Xna::Framework::MathHelper::Lerp(1.f, 0.1f, p);
        this->sprite->Scale.Y = Microsoft::Xna::Framework::MathHelper::Lerp(1.f, 3.f, p);
        this->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, to, Ease::CubeIn(p));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Visible = false;
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    to = System::Default<Microsoft::Xna::Framework::Vector2>();
    this->remixSfx = Audio::Play(u"event:/game/general/cassette_preview", u"remix", System::ExplicitCast<float>(level->Session->Area->ID));
    System::SharedPtr<Cassette::UnlockedBSide> message = System::MakeObject<Cassette::UnlockedBSide>();
    Monocle::Entity::get_Scene()->Add(message);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return message.EaseIn ();
    
    while (!Input::MenuConfirm->get_Pressed())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Audio::SetParameter(this->remixSfx, u"end", 1.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return message.EaseOut ();
    
    message.reset();
    duration = 0.25f;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(level->ZoomBack(duration - 0.05f), true));
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / duration)
    {
        level->Camera->Position = Microsoft::Xna::Framework::Vector2::Lerp(camTo, camWas, Ease::SineInOut(p));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (!player->get_Dead() && this->nodes != nullptr && this->nodes->get_Length() >= 2)
    {
        Audio::Play(u"event:/game/general/cassette_bubblereturn", level->Camera->Position + Microsoft::Xna::Framework::Vector2(160.f, 90.f));
        player->StartCassetteFly(this->nodes[1], this->nodes[0]);
    }
    
    {
        auto sandwichLava_enumerator = (level->get_Entities()->FindAll<System::SharedPtr<SandwichLava> >())->GetEnumerator();
        while (sandwichLava_enumerator->MoveNext())
        {
            auto&& sandwichLava = sandwichLava_enumerator->get_Current();
            
            sandwichLava->Leave();
        }
    }
    level->Frozen = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    if (cbm != nullptr)
    {
        cbm->Finish();
    }
    level->PauseLock = false;
    level->ResetZoom();
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

Cassette::~Cassette()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Cassette::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Cassette::sprite", this->sprite);
    result.Add("Celeste::Cassette::hover", this->hover);
    result.Add("Celeste::Cassette::bloom", this->bloom);
    result.Add("Celeste::Cassette::light", this->light);
    result.Add("Celeste::Cassette::scaleWiggler", this->scaleWiggler);
    result.Add("Celeste::Cassette::nodes", this->nodes);
    result.Add("Celeste::Cassette::remixSfx", this->remixSfx);
}
#endif

} // namespace Celeste
