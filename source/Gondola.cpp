#include "Gondola.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/collections/ienumerator_ng.h>

#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "JumpThru.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3611778703u, ::Celeste::Gondola::Rope, ThisTypeBaseTypesInfo);

Gondola::Rope::Rope()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(8999);
}

void Gondola::Rope::Render()
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::Floor((this->Gondola->LeftCliffside->Position + Microsoft::Xna::Framework::Vector2(40.f, -12.f)));
    Microsoft::Xna::Framework::Vector2 value = Calc::Floor((this->Gondola->RightCliffside->Position + Microsoft::Xna::Framework::Vector2(-40.f, -4.f)));
    Microsoft::Xna::Framework::Vector2 value2 = Calc::SafeNormalize((value - vector));
    Microsoft::Xna::Framework::Vector2 value3 = this->Gondola->Position + Microsoft::Xna::Framework::Vector2(0.f, -55.f) - value2 * 6.f;
    Microsoft::Xna::Framework::Vector2 value4 = this->Gondola->Position + Microsoft::Xna::Framework::Vector2(0.f, -55.f) + value2 * 6.f;
    for (int32_t i = 0; i < 2; i++)
    {
        Microsoft::Xna::Framework::Vector2 value5 = Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)i;
        Draw::Line(vector + value5, value3 + value5, Microsoft::Xna::Framework::Color::get_Black());
        Draw::Line(value4 + value5, value + value5, Microsoft::Xna::Framework::Color::get_Black());
    }
}

Gondola::Rope::~Rope()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Gondola::Rope::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Gondola::Rope::Gondola", this->Gondola);
}
#endif


RTTI_INFO_IMPL_HASH(2763729277u, ::Celeste::Gondola, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 Gondola::get_Start()
{
    return pr_Start;
}

void Gondola::set_Start(Microsoft::Xna::Framework::Vector2 value)
{
    pr_Start = value;
}

Microsoft::Xna::Framework::Vector2 Gondola::get_Destination()
{
    return pr_Destination;
}

void Gondola::set_Destination(Microsoft::Xna::Framework::Vector2 value)
{
    pr_Destination = value;
}

Microsoft::Xna::Framework::Vector2 Gondola::get_Halfway()
{
    return pr_Halfway;
}

void Gondola::set_Halfway(Microsoft::Xna::Framework::Vector2 value)
{
    pr_Halfway = value;
}

Gondola::Gondola(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Solid(data->Position + offset, 64.f, 8.f, true), Rotation(0), RotationSpeed(0), brokenLever(false)
    , inCliffside(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->EnableAssistModeChecks = false;
    Monocle::Entity::Add(this->front = GFX::SpriteBank->Create(u"gondola"));
    this->front->Play(u"idle", false, false);
    this->front->Origin = Microsoft::Xna::Framework::Vector2(this->front->get_Width() / 2.f, 12.f);
    this->front->set_Y(-52.f);
    Monocle::Entity::Add(this->top = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/gondola/top")));
    this->top->Origin = Microsoft::Xna::Framework::Vector2(this->top->get_Width() / 2.f, 12.f);
    this->top->set_Y(-52.f);
    Monocle::Entity::Add(this->Lever = System::MakeObject<Sprite>(GFX::Game, u"objects/gondola/lever"));
    this->Lever->Add(u"idle", u"", 0.f, System::MakeArray<int32_t>(1, 0));
    this->Lever->Add(u"pulled", u"", 0.5f, u"idle", System::MakeArray<int32_t>({1, 1}));
    this->Lever->Origin = Microsoft::Xna::Framework::Vector2(this->front->get_Width() / 2.f, 12.f);
    this->Lever->set_Y(-52.f);
    this->Lever->Play(u"idle", false, false);
    (System::AsCast<Monocle::Hitbox>(Celeste::Solid::get_Collider()))->Position.X = -Celeste::Solid::get_Collider()->get_Width() / 2.f;
    this->set_Start(this->Position);
    this->set_Destination(offset + data->Nodes[0]);
    this->set_Halfway((this->Position + this->get_Destination()) / 2.f);
    Celeste::Solid::set_Depth(-10500);
    this->inCliffside = data->Bool(u"active", true);
    this->SurfaceSoundIndex = 28;
}

void Gondola::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    scene->Add(this->back = System::MakeObject<Entity>(this->Position));
    this->back->set_Depth(9000);
    this->backImg = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/gondola/back"));
    this->backImg->Origin = Microsoft::Xna::Framework::Vector2(this->backImg->get_Width() / 2.f, 12.f);
    this->backImg->set_Y(-52.f);
    this->back->Add(this->backImg);
    scene->Add(this->LeftCliffside = System::MakeObject<Entity>(this->Position + Microsoft::Xna::Framework::Vector2(-124.f, 0.f)));
    System::SharedPtr<Image> image = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/gondola/cliffsideLeft"));
    image->JustifyOrigin(0.f, 1.f);
    this->LeftCliffside->Add(image);
    this->LeftCliffside->set_Depth(8998);
    scene->Add(this->RightCliffside = System::MakeObject<Entity>(this->get_Destination() + Microsoft::Xna::Framework::Vector2(144.f, -104.f)));
    System::SharedPtr<Image> image2 = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/gondola/cliffsideRight"));
    image2->JustifyOrigin(0.f, 0.5f);
    image2->Scale.X = -1.f;
    this->RightCliffside->Add(image2);
    this->RightCliffside->set_Depth(8998);
    scene->Add([&]{ auto tmp_0 = System::MakeObject<Gondola::Rope>(); tmp_0->Gondola = System::MakeSharedPtr(this); return tmp_0; }());
    if (!this->inCliffside)
    {
        this->Position = this->get_Destination();
        this->Lever->Visible = false;
        this->UpdatePositions();
        System::SharedPtr<JumpThru> jumpThru = System::MakeObject<JumpThru>(this->Position + Microsoft::Xna::Framework::Vector2(-Celeste::Solid::get_Width() / 2.f, -36.f), (int32_t)Celeste::Solid::get_Width(), true);
        jumpThru->SurfaceSoundIndex = 28;
        Celeste::Solid::get_Scene()->Add(jumpThru);
    }
    this->top->Rotation = Calc::Angle(this->get_Start(), this->get_Destination());
}

void Gondola::Update()
{
    if (this->inCliffside)
    {
        float num = (System::Math::Sign(this->Rotation) == System::Math::Sign(this->RotationSpeed)) ? 8.f : 6.f;
        if (System::Math::Abs(this->Rotation) < 0.5f)
        {
            num *= 0.5f;
        }
        if (System::Math::Abs(this->Rotation) < 0.25f)
        {
            num *= 0.5f;
        }
        this->RotationSpeed += (float)(-(float)System::Math::Sign(this->Rotation)) * num * Engine::get_DeltaTime();
        this->Rotation += this->RotationSpeed * Engine::get_DeltaTime();
        this->Rotation = Calc::Clamp(this->Rotation, -0.4f, 0.4f);
        if (System::Math::Abs(this->Rotation) < 0.02f && System::Math::Abs(this->RotationSpeed) < 0.2f)
        {
            this->Rotation = (this->RotationSpeed = 0.f);
        }
    }
    this->UpdatePositions();
    Celeste::Solid::Update();
}

void Gondola::UpdatePositions()
{
    this->back->Position = this->Position;
    this->backImg->Rotation = this->Rotation;
    this->front->Rotation = this->Rotation;
    if (!this->brokenLever)
    {
        this->Lever->Rotation = this->Rotation;
    }
    this->top->Rotation = Calc::Angle(this->get_Start(), this->get_Destination());
}

Microsoft::Xna::Framework::Vector2 Gondola::GetRotatedFloorPositionAt(float x, float y /* = 52.f*/)
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(this->Rotation + 1.5707964f, 1.f);
    Microsoft::Xna::Framework::Vector2 value(-vector.Y, vector.X);
    return this->Position + Microsoft::Xna::Framework::Vector2(0.f, -52.f) + vector * y - value * x;
}

void Gondola::BreakLever()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->BreakLeverRoutine(), true));
}

System::SharedPtr<System::Collections::IEnumerator> Gondola::BreakLeverRoutine()
{
    this->brokenLever = true;
    Microsoft::Xna::Framework::Vector2 speed(240.f, -130.f);
    for (; ; )
    {
        this->Lever->Position += speed * Engine::get_DeltaTime();
        this->Lever->Rotation += 2.f * Engine::get_DeltaTime();
        speed.Y += 400.f * Engine::get_DeltaTime();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Gondola::PullSides()
{
    this->front->Play(u"pull", false, false);
}

void Gondola::CancelPullSides()
{
    this->front->Play(u"idle", false, false);
}

Gondola::~Gondola()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Gondola::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::Gondola::LeftCliffside", this->LeftCliffside);
    result.Add("Celeste::Gondola::RightCliffside", this->RightCliffside);
    result.Add("Celeste::Gondola::Lever", this->Lever);
    result.Add("Celeste::Gondola::pr_Start", this->pr_Start);
    result.Add("Celeste::Gondola::pr_Destination", this->pr_Destination);
    result.Add("Celeste::Gondola::pr_Halfway", this->pr_Halfway);
    result.Add("Celeste::Gondola::back", this->back);
    result.Add("Celeste::Gondola::backImg", this->backImg);
    result.Add("Celeste::Gondola::front", this->front);
    result.Add("Celeste::Gondola::top", this->top);
}
#endif

} // namespace Celeste
