#include "DustGraphic.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <functional>

#include "TransitionListener.h"
#include "Solid.h"
#include "SaveData.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "DustStyles.h"
#include "DustStaticSpinner.h"
#include "DustEdges.h"
#include "DustEdge.h"
#include "Assists.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2806056975u, ::Celeste::DustGraphic::Node, ThisTypeBaseTypesInfo);

DustGraphic::Node::Node() : Rotation(0), Enabled(false)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DustGraphic::Node::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::DustGraphic::Node::Base", this->Base);
    result.Add("Celeste::DustGraphic::Node::Overlay", this->Overlay);
    result.Add("Celeste::DustGraphic::Node::Angle", this->Angle);
}
#endif

RTTI_INFO_IMPL_HASH(3879185520u, ::Celeste::DustGraphic::Eyeballs, ThisTypeBaseTypesInfo);

DustGraphic::Eyeballs::Eyeballs(System::SharedPtr<DustGraphic> dust)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Dust = dust;
    Monocle::Entity::set_Depth(this->Dust->get_Entity()->get_Depth() - 1);
}

void DustGraphic::Eyeballs::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->Color = DustStyles::Get(scene).EyeColor;
}

void DustGraphic::Eyeballs::Update()
{
    Monocle::Entity::Update();
    if (this->Dust->get_Entity() == nullptr || this->Dust->get_Scene() == nullptr)
    {
        Monocle::Entity::RemoveSelf();
    }
}

void DustGraphic::Eyeballs::Render()
{
    if (this->Dust->Visible && this->Dust->get_Entity()->Visible)
    {
        Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2(-this->Dust->EyeDirection.Y, this->Dust->EyeDirection.X));
        if (this->Dust->leftEyeVisible)
        {
            this->Dust->eyeTexture->DrawCentered(this->Dust->get_RenderPosition() + (this->Dust->EyeDirection * 5.f + value * 3.f) * this->Dust->Scale, this->Color, this->Dust->Scale);
        }
        if (this->Dust->rightEyeVisible)
        {
            this->Dust->eyeTexture->DrawCentered(this->Dust->get_RenderPosition() + (this->Dust->EyeDirection * 5.f - value * 3.f) * this->Dust->Scale, this->Color, this->Dust->Scale);
        }
    }
}

DustGraphic::Eyeballs::~Eyeballs()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DustGraphic::Eyeballs::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::DustGraphic::Eyeballs::Dust", this->Dust);
    result.Add("Celeste::DustGraphic::Eyeballs::Color", this->Color);
}
#endif


RTTI_INFO_IMPL_HASH(4045816045u, ::Celeste::DustGraphic, ThisTypeBaseTypesInfo);

bool DustGraphic::get_Estableshed()
{
    return pr_Estableshed;
}

void DustGraphic::set_Estableshed(bool value)
{
    pr_Estableshed = value;
}

Microsoft::Xna::Framework::Vector2 DustGraphic::get_RenderPosition()
{
    return Monocle::Component::get_Entity()->Position + this->Position + this->shakeValue;
}

bool DustGraphic::get_InView()
{
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Component::get_Scene()))->Camera;
    Microsoft::Xna::Framework::Vector2 position = Monocle::Component::get_Entity()->Position;
    return position.X + 16.f >= camera->get_Left() && position.Y + 16.f >= camera->get_Top() && position.X - 16.f <= camera->get_Right() && position.Y - 16.f <= camera->get_Bottom();
}

DustGraphic::DustGraphic(bool ignoreSolids, bool autoControlEyes /* = false*/, bool autoExpandDust /* = false*/)
    : Component(true, true), pr_Estableshed(false), Scale(1.f)
    , LeftNodes(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>>())
    , RightNodes(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>>())
    , TopNodes(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>>())
    , BottomNodes(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>>())
    , EyeFlip(1)
    , nodes(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>>())
    , eyesExist(false), eyeTextureIndex(0), eyesMoveByRotation(false), autoControlEyes(false), eyesFollowPlayer(false)
    , leftEyeVisible(true), rightEyeVisible(true), timer(0), offset(0), ignoreSolids(false), autoExpandDust(false)
    , shakeTimer(0), randomSeed(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->ignoreSolids = ignoreSolids;
    this->autoControlEyes = autoControlEyes;
    this->autoExpandDust = autoExpandDust;
    this->center = Calc::Choose(Calc::Random, GFX::Game->GetAtlasSubtextures(u"danger/dustcreature/center"));
    this->offset = Calc::NextFloat(Calc::Random) * 4.f;
    this->timer = Calc::NextFloat(Calc::Random);
    this->EyeTargetDirection = (this->EyeDirection = Calc::AngleToVector(Calc::NextFloat(Calc::Random, 6.2831855f), 1.f));
    this->eyeTextureIndex = Calc::Random->Next(128);
    this->eyesExist = true;
    if (autoControlEyes)
    {
        this->eyesExist = Calc::Chance(Calc::Random, 0.5f);
        this->eyesFollowPlayer = Calc::Chance(Calc::Random, 0.3f);
    }
    this->randomSeed = Calc::Random->Next();
}

void DustGraphic::_anonymous_method_0(System::SharedPtr<DustGraphic> self, float f)
{
    this->AddDustNodesIfInCamera();
}

void DustGraphic::Added(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Added(entity);
    entity->Add([&]{ auto tmp_0 = System::MakeObject<TransitionListener>(); tmp_0->OnIn = std::bind(&DustGraphic::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1); return tmp_0; }());
    entity->Add(System::MakeObject<DustEdge>(static_cast<System::Action<>>(System::Delegate<void()>(&DustGraphic::Render, this))));
}

void DustGraphic::Update()
{
    this->timer += Engine::get_DeltaTime() * 0.6f;
    bool inView = this->get_InView();
    if (this->shakeTimer > 0.f)
    {
        this->shakeTimer -= Engine::get_DeltaTime();
        if (this->shakeTimer <= 0.f)
        {
            this->shakeValue = Microsoft::Xna::Framework::Vector2::get_Zero();
        }
        else if (Monocle::Component::get_Scene()->OnInterval(0.05f))
        {
            this->shakeValue = Calc::ShakeVector(Calc::Random);
        }
    }
    if (this->eyesExist)
    {
        if (this->EyeDirection != this->EyeTargetDirection && inView)
        {
            if (!this->eyesMoveByRotation)
            {
                this->EyeDirection = Calc::Approach(this->EyeDirection, this->EyeTargetDirection, 12.f * Engine::get_DeltaTime());
            }
            else
            {
                float num = Calc::Angle(this->EyeDirection);
                float num2 = Calc::Angle(this->EyeTargetDirection);
                num = Calc::AngleApproach(num, num2, 8.f * Engine::get_DeltaTime());
                if (num == num2)
                {
                    this->EyeDirection = this->EyeTargetDirection;
                }
                else
                {
                    this->EyeDirection = Calc::AngleToVector(num, 1.f);
                }
            }
        }
        if (this->eyesFollowPlayer && inView)
        {
            System::SharedPtr<Player> entity = Monocle::Component::get_Entity()->get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
            if (entity != nullptr)
            {
                Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((entity->Position - Monocle::Component::get_Entity()->Position));
                if (this->eyesMoveByRotation)
                {
                    float target = Calc::Angle(vector);
                    float val = Calc::Angle(this->eyeLookRange);
                    this->EyeTargetDirection = Calc::AngleToVector(Calc::AngleApproach(val, target, 0.7853982f), 1.f);
                }
                else
                {
                    this->EyeTargetDirection = vector;
                }
            }
        }
        if (this->blink != nullptr)
        {
            this->blink->Update();
        }
    }
    if (this->nodes->get_Count() <= 0 && Monocle::Component::get_Entity()->get_Scene() != nullptr && !this->get_Estableshed())
    {
        this->AddDustNodesIfInCamera();
        return;
    }
    
    {
        auto node_enumerator = (this->nodes)->GetEnumerator();
        while (node_enumerator->MoveNext())
        {
            auto&& node = node_enumerator->get_Current();
            
            node->Rotation += Engine::get_DeltaTime() * 0.5f;
        }
    }
}

void DustGraphic::OnHitPlayer()
{
    if (SaveData::Instance->Assists.Invincible)
    {
        return;
    }
    this->shakeTimer = 0.6f;
    if (this->eyesExist)
    {
        this->blink.reset();
        this->leftEyeVisible = true;
        this->rightEyeVisible = true;
        this->eyeTexture = GFX::Game->idx_get(u"danger/dustcreature/deadEyes");
    }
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
void DustGraphic::AddDustNodesIfInCamera()
{
    if (this->nodes->get_Count() > 0 || !this->get_InView() || DustEdges::DustGraphicEstabledCounter > 25 || this->get_Estableshed())
    {
        return;
    }
    Calc::PushRandom(this->randomSeed);
    int32_t num = (int32_t)Monocle::Component::get_Entity()->get_X();
    int32_t num2 = (int32_t)Monocle::Component::get_Entity()->get_Y();
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2(1.f, 1.f));
    this->AddNode(Microsoft::Xna::Framework::Vector2(-vector.X, -vector.Y), this->ignoreSolids || !Monocle::Component::get_Entity()->get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle(num - 8, num2 - 8, 8, 8)));
    this->AddNode(Microsoft::Xna::Framework::Vector2(vector.X, -vector.Y), this->ignoreSolids || !Monocle::Component::get_Entity()->get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle(num, num2 - 8, 8, 8)));
    this->AddNode(Microsoft::Xna::Framework::Vector2(-vector.X, vector.Y), this->ignoreSolids || !Monocle::Component::get_Entity()->get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle(num - 8, num2, 8, 8)));
    this->AddNode(Microsoft::Xna::Framework::Vector2(vector.X, vector.Y), this->ignoreSolids || !Monocle::Component::get_Entity()->get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle(num, num2, 8, 8)));
    if (this->nodes->idx_get(0)->Enabled || this->nodes->idx_get(2)->Enabled)
    {
        this->Position.X = this->Position.X - 1.f;
    }
    if (this->nodes->idx_get(1)->Enabled || this->nodes->idx_get(3)->Enabled)
    {
        this->Position.X = this->Position.X + 1.f;
    }
    if (this->nodes->idx_get(0)->Enabled || this->nodes->idx_get(1)->Enabled)
    {
        this->Position.Y = this->Position.Y - 1.f;
    }
    if (this->nodes->idx_get(2)->Enabled || this->nodes->idx_get(3)->Enabled)
    {
        this->Position.Y = this->Position.Y + 1.f;
    }
    int32_t num3 = 0;
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<DustGraphic::Node>>::Enumerator>(this->nodes->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (enumerator->get_Current()->Enabled)
                {
                    num3++;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    this->eyesMoveByRotation = (num3 < 4);
    if (this->autoControlEyes && this->eyesExist && this->eyesMoveByRotation)
    {
        this->eyeLookRange = Microsoft::Xna::Framework::Vector2::get_Zero();
        if (this->nodes->idx_get(0)->Enabled)
        {
            this->eyeLookRange += Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2(-1.f, -1.f));
        }
        if (this->nodes->idx_get(1)->Enabled)
        {
            this->eyeLookRange += Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2(1.f, -1.f));
        }
        if (this->nodes->idx_get(2)->Enabled)
        {
            this->eyeLookRange += Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2(-1.f, 1.f));
        }
        if (this->nodes->idx_get(3)->Enabled)
        {
            this->eyeLookRange += Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2(1.f, 1.f));
        }
        if (num3 > 0 && this->eyeLookRange.Length() > 0.f)
        {
            this->eyeLookRange /= (float)num3;
            this->eyeLookRange = Calc::SafeNormalize(this->eyeLookRange);
        }
        this->EyeTargetDirection = (this->EyeDirection = this->eyeLookRange);
    }
    if (this->eyesExist)
    {
        this->blink = System::MakeObject<Coroutine>(this->BlinkRoutine(), true);
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(DustStyles::Get(Monocle::Component::get_Scene()).EyeTextures);
        this->eyeTexture = atlasSubtextures->idx_get(this->eyeTextureIndex % atlasSubtextures->get_Count());
        Monocle::Component::get_Entity()->get_Scene()->Add(this->eyes = System::MakeObject<DustGraphic::Eyeballs>(System::MakeSharedPtr(this)));
    }
    DustEdges::DustGraphicEstabledCounter++;
    this->set_Estableshed(true);
    if (this->OnEstablish != nullptr)
    {
        this->OnEstablish();
    }
    Calc::PopRandom();
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void DustGraphic::AddNode(Microsoft::Xna::Framework::Vector2 angle, bool enabled)
{
    Microsoft::Xna::Framework::Vector2 value(1.f, 1.f);
    if (this->autoExpandDust)
    {
        int32_t num = System::Math::Sign(angle.X);
        int32_t num2 = System::Math::Sign(angle.Y);
        Monocle::Component::get_Entity()->Collidable = false;
        if (Monocle::Component::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)(Monocle::Component::get_Entity()->get_X() - 4.f + (float)(num * 16)), (int32_t)(Monocle::Component::get_Entity()->get_Y() - 4.f + (float)(num2 * 4)), 8, 8)) || Monocle::Component::get_Scene()->CollideCheck<System::SharedPtr<DustStaticSpinner> >(Microsoft::Xna::Framework::Rectangle((int32_t)(Monocle::Component::get_Entity()->get_X() - 4.f + (float)(num * 16)), (int32_t)(Monocle::Component::get_Entity()->get_Y() - 4.f + (float)(num2 * 4)), 8, 8)))
        {
            value.X = 5.f;
        }
        if (Monocle::Component::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)(Monocle::Component::get_Entity()->get_X() - 4.f + (float)(num * 4)), (int32_t)(Monocle::Component::get_Entity()->get_Y() - 4.f + (float)(num2 * 16)), 8, 8)) || Monocle::Component::get_Scene()->CollideCheck<System::SharedPtr<DustStaticSpinner> >(Microsoft::Xna::Framework::Rectangle((int32_t)(Monocle::Component::get_Entity()->get_X() - 4.f + (float)(num * 4)), (int32_t)(Monocle::Component::get_Entity()->get_Y() - 4.f + (float)(num2 * 16)), 8, 8)))
        {
            value.Y = 5.f;
        }
        Monocle::Component::get_Entity()->Collidable = true;
    }
    System::SharedPtr<DustGraphic::Node> node = System::MakeObject<DustGraphic::Node>();
    node->Base = Calc::Choose(Calc::Random, GFX::Game->GetAtlasSubtextures(u"danger/dustcreature/base"));
    node->Overlay = Calc::Choose(Calc::Random, GFX::Game->GetAtlasSubtextures(u"danger/dustcreature/overlay"));
    node->Rotation = Calc::NextFloat(Calc::Random, 6.2831855f);
    node->Angle = angle * value;
    node->Enabled = enabled;
    this->nodes->Add(node);
    if (angle.X < 0.f)
    {
        this->LeftNodes->Add(node);
    }
    else
    {
        this->RightNodes->Add(node);
    }
    if (angle.Y < 0.f)
    {
        this->TopNodes->Add(node);
        return;
    }
    this->BottomNodes->Add(node);
}

System::SharedPtr<System::Collections::IEnumerator> DustGraphic::BlinkRoutine()
{
    for (; ; )
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f + Calc.Random.NextFloat (1.5f);
        
        this->leftEyeVisible = false;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.02f + Calc.Random.NextFloat (0.05f);
        
        this->rightEyeVisible = false;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.25f;
        
        this->leftEyeVisible = (this->rightEyeVisible = true);
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void DustGraphic::Render()
{
    if (!this->get_InView())
    {
        return;
    }
    Microsoft::Xna::Framework::Vector2 renderPosition = this->get_RenderPosition();
    
    {
        auto node_enumerator = (this->nodes)->GetEnumerator();
        while (node_enumerator->MoveNext())
        {
            auto&& node = node_enumerator->get_Current();
            
            if (node->Enabled)
            {
                node->Base->DrawCentered(renderPosition + node->Angle * this->Scale, Microsoft::Xna::Framework::Color::get_White(), this->Scale, node->Rotation);
                node->Overlay->DrawCentered(renderPosition + node->Angle * this->Scale, Microsoft::Xna::Framework::Color::get_White(), this->Scale, -node->Rotation);
            }
        }
    }
    this->center->DrawCentered(renderPosition, Microsoft::Xna::Framework::Color::get_White(), this->Scale, this->timer);
}

DustGraphic::~DustGraphic()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DustGraphic::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::DustGraphic::Position", this->Position);
    result.Add("Celeste::DustGraphic::OnEstablish", this->OnEstablish);
    result.Add("Celeste::DustGraphic::LeftNodes", this->LeftNodes);
    result.Add("Celeste::DustGraphic::RightNodes", this->RightNodes);
    result.Add("Celeste::DustGraphic::TopNodes", this->TopNodes);
    result.Add("Celeste::DustGraphic::BottomNodes", this->BottomNodes);
    result.Add("Celeste::DustGraphic::EyeTargetDirection", this->EyeTargetDirection);
    result.Add("Celeste::DustGraphic::EyeDirection", this->EyeDirection);
    result.Add("Celeste::DustGraphic::center", this->center);
    result.Add("Celeste::DustGraphic::nodes", this->nodes);
    result.Add("Celeste::DustGraphic::eyeTexture", this->eyeTexture);
    result.Add("Celeste::DustGraphic::eyeLookRange", this->eyeLookRange);
    result.Add("Celeste::DustGraphic::blink", this->blink);
    result.Add("Celeste::DustGraphic::eyes", this->eyes);
    result.Add("Celeste::DustGraphic::shakeValue", this->shakeValue);
}
#endif

} // namespace Celeste
