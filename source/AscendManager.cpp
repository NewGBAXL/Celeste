#include "AscendManager.h"

#include <system/string_comparison.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/default.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>

#include "WindSnowFG.h"
#include "Tags.h"
#include "SpeedRing.h"
#include "Snow.h"
#include "SFX.h"
#include "ScreenWipe.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "RainFG.h"
#include "PlayerSprite.h"
#include "Player.h"
#include "Parallax.h"
#include "MountainWipe.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "HeightDisplay.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "CS10_FreeBird.h"
#include "CS07_Ascend.h"
#include "Audio.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(875573409u, ::Celeste::AscendManager::Streaks::Particle, ThisTypeBaseTypesInfo);

AscendManager::Streaks::Particle::Particle() : Speed(0), Index(0), Color(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AscendManager::Streaks::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AscendManager::Streaks::Particle::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(2482772059u, ::Celeste::AscendManager::Streaks, ThisTypeBaseTypesInfo);

const float AscendManager::Streaks::MinSpeed = 600.f;
const float AscendManager::Streaks::MaxSpeed = 2000.f;

AscendManager::Streaks::Streaks(System::SharedPtr<AscendManager> manager) : Alpha(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<System::SharedPtr<Celeste::AscendManager::Streaks::Particle>>(80);
    
    this->manager = manager;
    if (manager == nullptr || !manager->Dark)
    {
        this->colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Microsoft::Xna::Framework::Color::get_White(), Calc::HexToColor(u"e69ecb")});
    }
    else
    {
        this->colors = System::MakeArray<Microsoft::Xna::Framework::Color>({Calc::HexToColor(u"041b44"), Calc::HexToColor(u"011230")});
    }
    Monocle::Entity::set_Depth(20);
    this->textures = GFX::Game->GetAtlasSubtextures(u"scenery/launch/slice");
    this->alphaColors = System::MakeArray<Microsoft::Xna::Framework::Color>(this->colors->get_Length());
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        float num = 160.f + Calc::Range(Calc::Random, 24.f, 144.f) * (float)Calc::Choose(Calc::Random, -1, 1);
        float y = Calc::NextFloat(Calc::Random, 436.f);
        float speed = Calc::ClampedMap(System::Math::Abs(num - 160.f), 0.f, 160.f, 0.25f, 1.f) * Calc::Range(Calc::Random, 600.f, 2000.f);
        this->particles[i] = [&]{ auto tmp_0 = System::MakeObject<AscendManager::Streaks::Particle>(); tmp_0->Position = Microsoft::Xna::Framework::Vector2(num, y); tmp_0->Speed = speed; tmp_0->Index = Calc::Random->Next(this->textures->get_Count()); tmp_0->Color = Calc::Random->Next(this->colors->get_Length()); return tmp_0; }();
    }
}

void AscendManager::Streaks::Update()
{
    Monocle::Entity::Update();
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        System::SharedPtr<AscendManager::Streaks::Particle> particle = this->particles[i];
        particle->Position.Y = particle->Position.Y + this->particles[i]->Speed * Engine::get_DeltaTime();
    }
}

void AscendManager::Streaks::Render()
{
    float scale = Ease::SineInOut(((this->manager != nullptr) ? this->manager->fade : 1.f) * this->Alpha);
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
    for (int32_t i = 0; i < this->colors->get_Length(); i++)
    {
        this->alphaColors[i] = this->colors[i] * scale;
    }
    for (int32_t j = 0; j < this->particles->get_Length(); j++)
    {
        Microsoft::Xna::Framework::Vector2 vector = this->particles[j]->Position;
        vector.X = AscendManager::Mod(vector.X, 320.f);
        vector.Y = -128.f + AscendManager::Mod(vector.Y, 436.f);
        vector += position;
        Microsoft::Xna::Framework::Vector2 scale2 = [&]{ auto tmp_1 = Microsoft::Xna::Framework::Vector2(); tmp_1.X = Calc::ClampedMap(this->particles[j]->Speed, 600.f, 2000.f, 1.f, 0.25f); tmp_1.Y = Calc::ClampedMap(this->particles[j]->Speed, 600.f, 2000.f, 1.f, 2.f); return tmp_1; }() * Calc::ClampedMap(this->particles[j]->Speed, 600.f, 2000.f, 1.f, 4.f);
        System::SharedPtr<MTexture> mtexture = this->textures->idx_get(this->particles[j]->Index);
        Microsoft::Xna::Framework::Color color = this->alphaColors[this->particles[j]->Color];
        mtexture->DrawCentered(vector, color, scale2);
    }
    Draw::Rect(position.X - 10.f, position.Y - 10.f, 26.f, 200.f, this->alphaColors[0]);
    Draw::Rect(position.X + 320.f - 16.f, position.Y - 10.f, 26.f, 200.f, this->alphaColors[0]);
}

AscendManager::Streaks::~Streaks()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AscendManager::Streaks::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::AscendManager::Streaks::particles", this->particles);
    result.Add("Celeste::AscendManager::Streaks::textures", this->textures);
    result.Add("Celeste::AscendManager::Streaks::colors", this->colors);
    result.Add("Celeste::AscendManager::Streaks::alphaColors", this->alphaColors);
    result.Add("Celeste::AscendManager::Streaks::manager", this->manager);
}
#endif

RTTI_INFO_IMPL_HASH(1548527742u, ::Celeste::AscendManager::Clouds::Particle, ThisTypeBaseTypesInfo);

AscendManager::Clouds::Particle::Particle() : Speed(0), Index(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AscendManager::Clouds::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AscendManager::Clouds::Particle::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(3525175480u, ::Celeste::AscendManager::Clouds, ThisTypeBaseTypesInfo);

AscendManager::Clouds::Clouds(System::SharedPtr<AscendManager> manager) : Alpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particles = System::MakeArray<System::SharedPtr<Celeste::AscendManager::Clouds::Particle>>(10);
    
    this->manager = manager;
    if (manager == nullptr || !manager->Dark)
    {
        this->color = Calc::HexToColor(u"b64a86");
    }
    else
    {
        this->color = Calc::HexToColor(u"082644");
    }
    Monocle::Entity::set_Depth(-1000000);
    this->textures = GFX::Game->GetAtlasSubtextures(u"scenery/launch/cloud");
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->particles[i] = [&]{ auto tmp_2 = System::MakeObject<AscendManager::Clouds::Particle>(); tmp_2->Position = Microsoft::Xna::Framework::Vector2(Calc::NextFloat(Calc::Random, 320.f), Calc::NextFloat(Calc::Random, 900.f)); tmp_2->Speed = (float)Calc::Range(Calc::Random, 400, 800); tmp_2->Index = Calc::Random->Next(this->textures->get_Count()); return tmp_2; }();
    }
}

void AscendManager::Clouds::Update()
{
    Monocle::Entity::Update();
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        System::SharedPtr<AscendManager::Clouds::Particle> particle = this->particles[i];
        particle->Position.Y = particle->Position.Y + this->particles[i]->Speed * Engine::get_DeltaTime();
    }
}

void AscendManager::Clouds::Render()
{
    float scale = ((this->manager != nullptr) ? this->manager->fade : 1.f) * this->Alpha;
    Microsoft::Xna::Framework::Color color = this->color * scale;
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 vector = this->particles[i]->Position;
        vector.Y = -360.f + AscendManager::Mod(vector.Y, 900.f);
        vector += position;
        this->textures->idx_get(this->particles[i]->Index)->DrawCentered(vector, color);
    }
}

AscendManager::Clouds::~Clouds()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AscendManager::Clouds::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::AscendManager::Clouds::manager", this->manager);
    result.Add("Celeste::AscendManager::Clouds::textures", this->textures);
    result.Add("Celeste::AscendManager::Clouds::particles", this->particles);
    result.Add("Celeste::AscendManager::Clouds::color", this->color);
}
#endif

RTTI_INFO_IMPL_HASH(1837771996u, ::Celeste::AscendManager::Fader, ThisTypeBaseTypesInfo);

AscendManager::Fader::Fader(System::SharedPtr<AscendManager> manager) : Fade(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->manager = manager;
    Monocle::Entity::set_Depth(-1000010);
}

void AscendManager::Fader::Render()
{
    if (this->Fade > 0.f)
    {
        Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
        Draw::Rect(position.X - 10.f, position.Y - 10.f, 340.f, 200.f, (this->manager->Dark ? Microsoft::Xna::Framework::Color::get_Black() : Microsoft::Xna::Framework::Color::get_White()) * this->Fade);
    }
}

AscendManager::Fader::~Fader()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AscendManager::Fader::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::AscendManager::Fader::manager", this->manager);
}
#endif


RTTI_INFO_IMPL_HASH(3304707194u, ::Celeste::AscendManager, ThisTypeBaseTypesInfo);

const System::String AscendManager::BeginSwapFlag = u"beginswap_";
const System::String AscendManager::BgSwapFlag = u"bgswap_";

AscendManager::AscendManager(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), Dark(false), Ch9Ending(false), introLaunch(false), index(0), fade(0), scroll(0)
    , outTheTop(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Depth(8900);
    this->index = data->Int(u"index", 0);
    this->cutscene = data->Attr(u"cutscene", u"");
    this->introLaunch = data->Bool(u"intro_launch", false);
    this->Dark = data->Bool(u"dark", false);
    this->Ch9Ending = this->cutscene.Equals(u"CH9_FREE_BIRD", System::StringComparison::InvariantCultureIgnoreCase);
    this->ambience = data->Attr(u"ambience", u"");
    this->background = (this->Dark ? Microsoft::Xna::Framework::Color::get_Black() : Calc::HexToColor(u"75a0ab"));
}

void AscendManager::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()));
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> AscendManager::Routine()
{
    System::SharedPtr<Player> player = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    while (player == nullptr || player->get_Y() > Monocle::Entity::get_Y())
    {
        player = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (this->index == 9)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 1.6f;
        
    }
    System::SharedPtr<AscendManager::Streaks> entity = System::MakeObject<AscendManager::Streaks>(System::MakeSharedPtr(this));
    Monocle::Entity::get_Scene()->Add(entity);
    if (!this->Dark)
    {
        System::SharedPtr<AscendManager::Clouds> entity2 = System::MakeObject<AscendManager::Clouds>(System::MakeSharedPtr(this));
        Monocle::Entity::get_Scene()->Add(entity2);
    }
    this->level->Session->SetFlag(System::String(u"beginswap_") + this->index, true);
    player->Sprite->Play(u"launch", false, false);
    player->Speed = Microsoft::Xna::Framework::Vector2::get_Zero();
    player->StateMachine->set_State(11);
    player->DummyGravity = false;
    player->DummyAutoAnimate = false;
    if (!System::String::IsNullOrWhiteSpace(this->ambience))
    {
        if (this->ambience.Equals(u"null", System::StringComparison::InvariantCultureIgnoreCase))
        {
            Audio::SetAmbience(nullptr, true);
        }
        else
        {
            Audio::SetAmbience(SFX::EventnameByHandle(this->ambience), true);
        }
    }
    if (this->introLaunch)
    {
        this->FadeSnapTo(1.f);
        this->level->Camera->Position = player->get_Center() + Microsoft::Xna::Framework::Vector2(-160.f, -90.f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2.3f;
        
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.FadeTo (1f, this.Dark ? 2f : 0.8f);
        
        if (this->Ch9Ending)
        {
            this->level->Add(System::MakeObject<CS10_FreeBird>());
            for (; ; )
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
        }
        else if (!System::String::IsNullOrEmpty(this->cutscene))
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.25f;
            
            System::SharedPtr<CS07_Ascend> cs = System::MakeObject<CS07_Ascend>(this->index, this->cutscene, this->Dark);
            this->level->Add(cs);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
            while (cs->get_Running())
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
            cs.reset();
        }
        else
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.5f;
            
        }
    }
    this->level->CanRetry = false;
    player->Sprite->Play(u"launch", false, false);
    Audio::Play(u"event:/char/madeline/summit_flytonext", player->Position);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    Microsoft::Xna::Framework::Vector2 from = player->Position;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 1.f)
    {
        player->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, from + Microsoft::Xna::Framework::Vector2(0.f, 60.f), Ease::CubeInOut(p)) + Calc::ShakeVector(Calc::Random);
        Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    System::SharedPtr<AscendManager::Fader> fader = System::MakeObject<AscendManager::Fader>(System::MakeSharedPtr(this));
    Monocle::Entity::get_Scene()->Add(fader);
    from = player->Position;
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.5f)
    {
        float y = player->get_Y();
        player->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, from + Microsoft::Xna::Framework::Vector2(0.f, -160.f), Ease::SineIn(p));
        if (p == 0.f || Calc::OnInterval(player->get_Y(), y, 16.f))
        {
            this->level->Add(Engine::get_Pooler()->Create<System::SharedPtr<SpeedRing> >()->Init(player->get_Center(), Calc::Angle(Microsoft::Xna::Framework::Vector2(0.f, -1.f)), Microsoft::Xna::Framework::Color::get_White()));
        }
        if (p >= 0.5f)
        {
            fader->Fade = (p - 0.5f) * 2.f;
        }
        else
        {
            fader->Fade = 0.f;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    from = System::Default<Microsoft::Xna::Framework::Vector2>();
    fader.reset();
    this->level->CanRetry = true;
    this->outTheTop = true;
    player->set_Y((float)this->level->get_Bounds().get_Top());
    player->SummitLaunch(player->get_X());
    player->DummyGravity = true;
    player->DummyAutoAnimate = true;
    this->level->Session->SetFlag(System::String(u"bgswap_") + this->index, true);
    this->level->NextTransitionDuration = 0.05f;
    if (this->introLaunch)
    {
        this->level->Add(System::MakeObject<HeightDisplay>(-1));
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void AscendManager::Update()
{
    this->scroll += Engine::get_DeltaTime() * 240.f;
    Monocle::Entity::Update();
}

void AscendManager::Render()
{
    Draw::Rect(this->level->Camera->X - 10.f, this->level->Camera->Y - 10.f, 340.f, 200.f, this->background * this->fade);
}

void AscendManager::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    this->FadeSnapTo(0.f);
    this->level->Session->SetFlag(System::String(u"bgswap_") + this->index, false);
    this->level->Session->SetFlag(System::String(u"beginswap_") + this->index, false);
    if (this->outTheTop)
    {
        ScreenWipe::WipeColor = (this->Dark ? Microsoft::Xna::Framework::Color::get_Black() : Microsoft::Xna::Framework::Color::get_White());
        if (this->introLaunch)
        {
            System::MakeObject<MountainWipe>(Monocle::Entity::get_Scene(), true, static_cast<System::Action<>>(nullptr));
        }
        else if (this->index == 0)
        {
            AreaData::Get(1)->DoScreenWipe(Monocle::Entity::get_Scene(), true, static_cast<System::Action<>>(nullptr));
        }
        else if (this->index == 1)
        {
            AreaData::Get(2)->DoScreenWipe(Monocle::Entity::get_Scene(), true, static_cast<System::Action<>>(nullptr));
        }
        else if (this->index == 2)
        {
            AreaData::Get(3)->DoScreenWipe(Monocle::Entity::get_Scene(), true, static_cast<System::Action<>>(nullptr));
        }
        else if (this->index == 3)
        {
            AreaData::Get(4)->DoScreenWipe(Monocle::Entity::get_Scene(), true, static_cast<System::Action<>>(nullptr));
        }
        else if (this->index == 4)
        {
            AreaData::Get(5)->DoScreenWipe(Monocle::Entity::get_Scene(), true, static_cast<System::Action<>>(nullptr));
        }
        else if (this->index == 5)
        {
            AreaData::Get(7)->DoScreenWipe(Monocle::Entity::get_Scene(), true, static_cast<System::Action<>>(nullptr));
        }
        else if (this->index >= 9)
        {
            AreaData::Get(10)->DoScreenWipe(Monocle::Entity::get_Scene(), true, static_cast<System::Action<>>(nullptr));
        }
        ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_Black();
    }
    Monocle::Entity::Removed(scene);
}

System::SharedPtr<System::Collections::IEnumerator> AscendManager::FadeTo(float target, float duration /* = 0.8f*/)
{
    while ((this->fade = Calc::Approach(this->fade, target, Engine::get_DeltaTime() / duration)) != target)
    {
        this->FadeSnapTo(this->fade);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->FadeSnapTo(target);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void AscendManager::FadeSnapTo(float target)
{
    this->fade = target;
    this->SetSnowAlpha(1.f - this->fade);
    this->SetBloom(this->fade * 0.1f);
    if (this->Dark)
    {
        
        {
            auto parallax_enumerator = (this->level->Background->GetEach<System::SharedPtr<Parallax> >())->GetEnumerator();
            while (parallax_enumerator->MoveNext())
            {
                auto&& parallax = parallax_enumerator->get_Current();
                
                parallax->CameraOffset.Y = parallax->CameraOffset.Y - 25.f * target;
            }
        }
        
        {
            auto parallax2_enumerator = (this->level->Foreground->GetEach<System::SharedPtr<Parallax> >())->GetEnumerator();
            while (parallax2_enumerator->MoveNext())
            {
                auto&& parallax2 = parallax2_enumerator->get_Current();
                
                parallax2->Alpha = 1.f - this->fade;
            }
        }
    }
}

void AscendManager::SetBloom(float add)
{
    this->level->Bloom->Base = AreaData::Get(this->level)->BloomBase + add;
}

void AscendManager::SetSnowAlpha(float value)
{
    System::SharedPtr<Snow> snow = this->level->Foreground->Get<System::SharedPtr<Snow> >();
    if (snow != nullptr)
    {
        snow->Alpha = value;
    }
    System::SharedPtr<RainFG> rainFG = this->level->Foreground->Get<System::SharedPtr<RainFG> >();
    if (rainFG != nullptr)
    {
        rainFG->Alpha = value;
    }
    System::SharedPtr<WindSnowFG> windSnowFG = this->level->Foreground->Get<System::SharedPtr<WindSnowFG> >();
    if (windSnowFG != nullptr)
    {
        windSnowFG->Alpha = value;
    }
}

float AscendManager::Mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

AscendManager::~AscendManager()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AscendManager::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::AscendManager::level", this->level);
    result.Add("Celeste::AscendManager::background", this->background);
}
#endif

} // namespace Celeste
