#include "ReflectionHeartStatue.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/linq/enumerable.h>
#include <system/details/dispose_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "VertexLight.h"
#include "Session.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Monocle/Alarm.h"
#include "Level.h"
#include "HeartGem.h"
#include "GFX.h"
#include "ForsakenCitySatellite.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "DashListener.h"
#include "BloomPoint.h"
#include "Audio.h"
#include "AbsorbOrb.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(795849414u, ::Celeste::ReflectionHeartStatue::Torch, ThisTypeBaseTypesInfo);

System::String ReflectionHeartStatue::Torch::get_Flag()
{
    return System::String(u"heartTorch_") + this->get_Index();
}

bool ReflectionHeartStatue::Torch::get_Activated()
{
    return this->session->GetFlag(this->get_Flag());
}

int32_t ReflectionHeartStatue::Torch::get_Index()
{
    return pr_Index;
}

void ReflectionHeartStatue::Torch::set_Index(int32_t value)
{
    pr_Index = value;
}

ReflectionHeartStatue::Torch::Torch(System::SharedPtr<Session> session, Microsoft::Xna::Framework::Vector2 position, int32_t index, System::ArrayPtr<System::String> code)
    : Entity(position), pr_Index(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Index(index);
    this->Code = code;
    Monocle::Entity::set_Depth(8999);
    this->session = session;
    System::SharedPtr<Image> image = System::MakeObject<Image>(GFX::Game->GetAtlasSubtextures(u"objects/reflectionHeart/hint")->idx_get(index));
    image->CenterOrigin();
    image->Position = Microsoft::Xna::Framework::Vector2(0.f, 28.f);
    Monocle::Entity::Add(image);
    Monocle::Entity::Add(this->sprite = System::MakeObject<Sprite>(GFX::Game, u"objects/reflectionHeart/torch"));
    this->sprite->AddLoop(u"idle", u"", 0.f, System::MakeArray<int32_t>(1, 0));
    this->sprite->AddLoop(u"lit", u"", 0.08f, System::MakeArray<int32_t>({1, 2, 3, 4, 5, 6}));
    this->sprite->Play(u"idle", false, false);
    this->sprite->Origin = Microsoft::Xna::Framework::Vector2(32.f, 64.f);
}

void ReflectionHeartStatue::Torch::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (this->get_Activated())
    {
        this->PlayLit();
    }
}

void ReflectionHeartStatue::Torch::_anonymous_method_1(System::SharedPtr<ReflectionHeartStatue::Torch> self)
{
    Audio::Play(System::String(u"event:/game/06_reflection/supersecret_torch_") + (this->get_Index() + 1), this->Position);
    this->PlayLit();
}

void ReflectionHeartStatue::Torch::Activate()
{
    this->session->SetFlag(this->get_Flag(), true);
    Alarm::Set(System::MakeSharedPtr(this), 0.2f, static_cast<System::Action<>>(std::bind(&ReflectionHeartStatue::Torch::_anonymous_method_1, this, System::MakeSharedPtr(this))), Monocle::Alarm::AlarmMode::Oneshot);
}

void ReflectionHeartStatue::Torch::PlayLit()
{
    this->sprite->Play(u"lit", false, false);
    this->sprite->SetAnimationFrame(Calc::Random->Next(this->sprite->get_CurrentAnimationTotalFrames()));
    Monocle::Entity::Add(System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Color::get_LightSeaGreen(), 1.f, 24, 48));
    Monocle::Entity::Add(System::MakeObject<BloomPoint>(0.6f, 16.f));
}

ReflectionHeartStatue::Torch::~Torch()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ReflectionHeartStatue::Torch::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ReflectionHeartStatue::Torch::Code", this->Code);
    result.Add("Celeste::ReflectionHeartStatue::Torch::sprite", this->sprite);
    result.Add("Celeste::ReflectionHeartStatue::Torch::session", this->session);
}
#endif


RTTI_INFO_IMPL_HASH(1318794390u, ::Celeste::ReflectionHeartStatue, ThisTypeBaseTypesInfo);

System::ArrayPtr<System::String> ReflectionHeartStatue::Code;
const System::String ReflectionHeartStatue::FlagPrefix = u"heartTorch_";

ReflectionHeartStatue::__StaticConstructor__ ReflectionHeartStatue::s_constructor__;

ReflectionHeartStatue::ReflectionHeartStatue(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset)
    , currentInputs(System::MakeObject<System::Collections::Generic::List<System::String>>())
    , torches(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ReflectionHeartStatue::Torch>>>())
    , enabled(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->offset = offset;
    this->nodes = data->Nodes;
    Monocle::Entity::set_Depth(8999);
}

void ReflectionHeartStatue::_anonymous_method_0(System::SharedPtr<ReflectionHeartStatue> self, Microsoft::Xna::Framework::Vector2 dir)
{
    System::String text = u"";
    if (dir.Y < 0.f)
    {
        text = u"U";
    }
    else if (dir.Y > 0.f)
    {
        text = u"D";
    }
    if (dir.X < 0.f)
    {
        text += u"L";
    }
    else if (dir.X > 0.f)
    {
        text += u"R";
    }
    int32_t num2 = 0;
    if (dir.X < 0.f && dir.Y == 0.f)
    {
        num2 = 1;
    }
    else if (dir.X < 0.f && dir.Y < 0.f)
    {
        num2 = 2;
    }
    else if (dir.X == 0.f && dir.Y < 0.f)
    {
        num2 = 3;
    }
    else if (dir.X > 0.f && dir.Y < 0.f)
    {
        num2 = 4;
    }
    else if (dir.X > 0.f && dir.Y == 0.f)
    {
        num2 = 5;
    }
    else if (dir.X > 0.f && dir.Y > 0.f)
    {
        num2 = 6;
    }
    else if (dir.X == 0.f && dir.Y > 0.f)
    {
        num2 = 7;
    }
    else if (dir.X < 0.f && dir.Y > 0.f)
    {
        num2 = 8;
    }
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    Audio::Play(u"event:/game/06_reflection/supersecret_dashflavour", (entity != nullptr) ? entity->Position : Microsoft::Xna::Framework::Vector2::get_Zero(), u"dash_direction", (float)num2);
    this->currentInputs->Add(text);
    if (this->currentInputs->get_Count() > ReflectionHeartStatue::Code->get_Length())
    {
        this->currentInputs->RemoveAt(0);
    }
    
    {
        auto torch2_enumerator = (this->torches)->GetEnumerator();
        while (torch2_enumerator->MoveNext())
        {
            auto&& torch2 = torch2_enumerator->get_Current();
            
            if (!torch2->get_Activated() && this->CheckCode(torch2->Code))
            {
                torch2->Activate();
            }
        }
    }
    this->CheckIfAllActivated(false);
}

void ReflectionHeartStatue::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<Session> session = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session;
    System::SharedPtr<Image> image = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/reflectionHeart/statue"));
    image->JustifyOrigin(0.5f, 1.f);
    System::SharedPtr<Image> image2 = image;
    image2->Origin.Y = image2->Origin.Y - 1.f;
    Monocle::Entity::Add(image);
    System::SharedPtr<System::Collections::Generic::List<System::ArrayPtr<System::String>>> list = System::MakeObject<System::Collections::Generic::List<System::ArrayPtr<System::String>>>();
    list->Add(ReflectionHeartStatue::Code);
    list->Add(this->FlipCode(true, false));
    list->Add(this->FlipCode(false, true));
    list->Add(this->FlipCode(true, true));
    for (int32_t i = 0; i < 4; i++)
    {
        System::SharedPtr<ReflectionHeartStatue::Torch> torch = System::MakeObject<ReflectionHeartStatue::Torch>(session, this->offset + this->nodes[i], i, list->idx_get(i));
        Monocle::Entity::get_Scene()->Add(torch);
        this->torches->Add(torch);
    }
    int32_t num = ReflectionHeartStatue::Code->get_Length();
    Microsoft::Xna::Framework::Vector2 value = this->nodes[4] + this->offset - this->Position;
    for (int32_t j = 0; j < num; j++)
    {
        System::SharedPtr<Image> image3 = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/reflectionHeart/gem"));
        image3->CenterOrigin();
        image3->Color = ForsakenCitySatellite::Colors->idx_get(ReflectionHeartStatue::Code[j]);
        image3->Position = value + Microsoft::Xna::Framework::Vector2(((float)j - (float)(num - 1) / 2.f) * 24.f, 0.f);
        Monocle::Entity::Add(image3);
        Monocle::Entity::Add(System::MakeObject<BloomPoint>(image3->Position, 0.3f, 12.f));
    }
    this->enabled = !session->HeartGem;
    if (this->enabled)
    {
        Monocle::Entity::Add(this->dashListener = System::MakeObject<DashListener>());
        this->dashListener->OnDash = std::bind(&ReflectionHeartStatue::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
        this->CheckIfAllActivated(true);
    }
}

System::ArrayPtr<System::String> ReflectionHeartStatue::FlipCode(bool h, bool v)
{
    System::ArrayPtr<System::String> array = System::MakeArray<System::String>(ReflectionHeartStatue::Code->get_Length());
    for (int32_t i = 0; i < ReflectionHeartStatue::Code->get_Length(); i++)
    {
        System::String text = ReflectionHeartStatue::Code[i];
        if (h)
        {
            text = (text.LINQ_Contains(u'L') ? text.Replace(u'L', u'R') : text.Replace(u'R', u'L'));
        }
        if (v)
        {
            text = (text.LINQ_Contains(u'U') ? text.Replace(u'U', u'D') : text.Replace(u'D', u'U'));
        }
        array[i] = text;
    }
    return array;
}

bool ReflectionHeartStatue::CheckCode(System::ArrayPtr<System::String> code)
{
    if (this->currentInputs->get_Count() < code->get_Length())
    {
        return false;
    }
    for (int32_t i = 0; i < code->get_Length(); i++)
    {
        if (!System::ObjectExt::Equals(this->currentInputs->idx_get(i), code[i]))
        {
            return false;
        }
    }
    return true;
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
void ReflectionHeartStatue::CheckIfAllActivated(bool skipActivateRoutine /* = false*/)
{
    if (this->enabled)
    {
        bool flag = true;
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ReflectionHeartStatue::Torch>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<ReflectionHeartStatue::Torch>>::Enumerator>(this->torches->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    if (!enumerator->get_Current()->get_Activated())
                    {
                        flag = false;
                    }
                }
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
        if (flag)
        {
            this->Activate(skipActivateRoutine);
        }
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void ReflectionHeartStatue::Activate(bool skipActivateRoutine)
{
    this->enabled = false;
    if (skipActivateRoutine)
    {
        Monocle::Entity::get_Scene()->Add(System::MakeObject<HeartGem>(this->Position + Microsoft::Xna::Framework::Vector2(0.f, -52.f)));
        return;
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->ActivateRoutine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> ReflectionHeartStatue::ActivateRoutine()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.533f;
    
    Audio::Play(u"event:/game/06_reflection/supersecret_heartappear");
    System::SharedPtr<Entity> dummy = System::MakeObject<Entity>(this->Position + Microsoft::Xna::Framework::Vector2(0.f, -52.f));
    dummy->set_Depth(1);
    Monocle::Entity::get_Scene()->Add(dummy);
    System::SharedPtr<Image> white = System::MakeObject<Image>(GFX::Game->idx_get(u"collectables/heartgem/white00"));
    white->CenterOrigin();
    white->Scale = Microsoft::Xna::Framework::Vector2::get_Zero();
    dummy->Add(white);
    System::SharedPtr<BloomPoint> glow = System::MakeObject<BloomPoint>(0.f, 16.f);
    dummy->Add(glow);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> absorbs = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Entity>>>();
    int32_t num;
    for (int32_t i = 0; i < 20; i = num + 1)
    {
        System::SharedPtr<AbsorbOrb> absorbOrb = System::MakeObject<AbsorbOrb>(this->Position + Microsoft::Xna::Framework::Vector2(0.f, -20.f), dummy, nullptr);
        Monocle::Entity::get_Scene()->Add(absorbOrb);
        absorbs->Add(absorbOrb);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        num = i;
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.8f;
    
    float duration = 0.6f;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / duration)
    {
        white->Scale = Microsoft::Xna::Framework::Vector2::get_One() * p;
        glow->Alpha = p;
        (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Shake(0.3f);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    
    {
        auto entity_enumerator = (absorbs)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            entity->RemoveSelf();
        }
    }
    (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    Monocle::Entity::get_Scene()->Remove(dummy);
    Monocle::Entity::get_Scene()->Add(System::MakeObject<HeartGem>(this->Position + Microsoft::Xna::Framework::Vector2(0.f, -52.f)));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void ReflectionHeartStatue::Update()
{
    if (this->dashListener != nullptr && !this->enabled)
    {
        Monocle::Entity::Remove(this->dashListener);
        this->dashListener.reset();
    }
    Monocle::Entity::Update();
}

ReflectionHeartStatue::__StaticConstructor__::__StaticConstructor__()
{
    Code = System::MakeArray<System::String>({u"U", u"L", u"DR", u"UR", u"L", u"UL"});
}

ReflectionHeartStatue::~ReflectionHeartStatue()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ReflectionHeartStatue::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ReflectionHeartStatue::currentInputs", this->currentInputs);
    result.Add("Celeste::ReflectionHeartStatue::torches", this->torches);
    result.Add("Celeste::ReflectionHeartStatue::offset", this->offset);
    result.Add("Celeste::ReflectionHeartStatue::nodes", this->nodes);
    result.Add("Celeste::ReflectionHeartStatue::dashListener", this->dashListener);
}
#endif

} // namespace Celeste
