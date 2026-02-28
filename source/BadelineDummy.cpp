#include "BadelineDummy.h"

#include <system/scope_guard.h>
#include <system/math.h>
#include <system/action.h>
#include <functional>

#include "VertexLight.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "PlayerSpriteMode.h"
#include "PlayerSprite.h"
#include "PlayerHair.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Hitbox.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Input.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "DashBlock.h"
#include "BadelineOldsite.h"
#include "BadelineAutoAnimator.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(172410283u, ::Celeste::BadelineDummy, ThisTypeBaseTypesInfo);

void BadelineDummy::_anonymous_method_0(System::SharedPtr<BadelineDummy> self, System::String anim)
{
    int32_t currentAnimationFrame = this->Sprite->get_CurrentAnimationFrame();
    if ((anim == u"walk" && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (anim == u"runSlow" && (currentAnimationFrame == 0 || currentAnimationFrame == 6)) || (anim == u"runFast" && (currentAnimationFrame == 0 || currentAnimationFrame == 6)))
    {
        Audio::Play(u"event:/char/badeline/footstep", this->Position);
    }
}

void BadelineDummy::_anonymous_method_1(System::SharedPtr<BadelineDummy> self, float f)
{
    this->Sprite->Position = this->floatNormal * f * this->Floatness;
}

BadelineDummy::BadelineDummy(Microsoft::Xna::Framework::Vector2 position) : Entity(position), FloatSpeed(120.f)
    , FloatAccel(240.f), Floatness(2.f), floatNormal(Microsoft::Xna::Framework::Vector2(0.f, 1.f))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(6.f, 6.f, -3.f, -7.f));
    this->Sprite = System::MakeObject<PlayerSprite>(Celeste::PlayerSpriteMode::Badeline);
    this->Sprite->Play(u"fallSlow", false, false);
    this->Sprite->Scale.X = -1.f;
    this->Hair = System::MakeObject<PlayerHair>(this->Sprite);
    this->Hair->Color = BadelineOldsite::HairColor;
    this->Hair->Border = Microsoft::Xna::Framework::Color::get_Black();
    this->Hair->Facing = Celeste::Facings::Left;
    Monocle::Entity::Add(this->Hair);
    Monocle::Entity::Add(this->Sprite);
    Monocle::Entity::Add(this->AutoAnimator = System::MakeObject<BadelineAutoAnimator>());
    this->Sprite->OnFrameChange = std::bind(&BadelineDummy::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(this->Wave = System::MakeObject<SineWave>(0.25f, 0.f));
    this->Wave->OnUpdate = std::bind(&BadelineDummy::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(this->Light = System::MakeObject<VertexLight>(Microsoft::Xna::Framework::Vector2(0.f, -8.f), Microsoft::Xna::Framework::Color::get_PaleVioletRed(), 1.f, 20, 60));
}

void BadelineDummy::Appear(System::SharedPtr<Level> level, bool silent /* = false*/)
{
    if (!silent)
    {
        Audio::Play(u"event:/char/badeline/appear", this->Position);
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
    }
    level->Displacement->AddBurst(Monocle::Entity::get_Center(), 0.5f, 24.f, 96.f, 0.4f, nullptr, nullptr);
    level->Particles->Emit(BadelineOldsite::P_Vanish, 12, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 6.f);
}

void BadelineDummy::Vanish()
{
    Audio::Play(u"event:/char/badeline/disappear", this->Position);
    this->Shockwave();
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(BadelineOldsite::P_Vanish, 12, Monocle::Entity::get_Center(), Microsoft::Xna::Framework::Vector2::get_One() * 6.f);
    Monocle::Entity::RemoveSelf();
}

void BadelineDummy::Shockwave()
{
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Displacement->AddBurst(Monocle::Entity::get_Center(), 0.5f, 24.f, 96.f, 0.4f, nullptr, nullptr);
}

System::SharedPtr<System::Collections::IEnumerator> BadelineDummy::FloatTo(Microsoft::Xna::Framework::Vector2 target, System::Nullable<int32_t> turnAtEndTo /* = nullptr*/, bool faceDirection /* = true*/, bool fadeLight /* = false*/, bool quickEnd /* = false*/)
{
    this->Sprite->Play(u"fallSlow", false, false);
    if (faceDirection && System::Math::Sign(target.X - Monocle::Entity::get_X()) != 0)
    {
        this->Sprite->Scale.X = (float)System::Math::Sign(target.X - Monocle::Entity::get_X());
    }
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((target - this->Position));
    Microsoft::Xna::Framework::Vector2 perp(-vector.Y, vector.X);
    float speed = 0.f;
    while (this->Position != target)
    {
        speed = Calc::Approach(speed, this->FloatSpeed, this->FloatAccel * Engine::get_DeltaTime());
        this->Position = Calc::Approach(this->Position, target, speed * Engine::get_DeltaTime());
        this->Floatness = Calc::Approach(this->Floatness, 4.f, 8.f * Engine::get_DeltaTime());
        this->floatNormal = Calc::Approach(this->floatNormal, perp, Engine::get_DeltaTime() * 12.f);
        if (fadeLight)
        {
            this->Light->Alpha = Calc::Approach(this->Light->Alpha, 0.f, Engine::get_DeltaTime() * 2.f);
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (quickEnd)
    {
        this->Floatness = 2.f;
    }
    else
    {
        while (this->Floatness != 2.f)
        {
            this->Floatness = Calc::Approach(this->Floatness, 2.f, 8.f * Engine::get_DeltaTime());
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    if (turnAtEndTo != nullptr)
    {
        this->Sprite->Scale.X = (float)turnAtEndTo.get_Value();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BadelineDummy::WalkTo(float x, float speed /* = 64.f*/)
{
    this->Floatness = 0.f;
    this->Sprite->Play(u"walk", false, false);
    if (System::Math::Sign(x - Monocle::Entity::get_X()) != 0)
    {
        this->Sprite->Scale.X = (float)System::Math::Sign(x - Monocle::Entity::get_X());
    }
    while (Monocle::Entity::get_X() != x)
    {
        Monocle::Entity::set_X(Calc::Approach(Monocle::Entity::get_X(), x, Engine::get_DeltaTime() * speed));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Sprite->Play(u"idle", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BadelineDummy::SmashBlock(Microsoft::Xna::Framework::Vector2 target)
{
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Displacement->AddBurst(this->Position, 0.5f, 24.f, 96.f, 1.f, nullptr, nullptr);
    this->Sprite->Play(u"dreamDashLoop", false, false);
    Microsoft::Xna::Framework::Vector2 from = this->Position;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 6.f)
    {
        this->Position = from + (target - from) * Ease::CubeOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<DashBlock> >()->Break(this->Position, Microsoft::Xna::Framework::Vector2(0.f, -1.f), false, true);
    this->Sprite->Play(u"idle", false, false);
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        this->Position = target + (from - target) * Ease::CubeOut(p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->Sprite->Play(u"fallSlow", false, false);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void BadelineDummy::Update()
{
    if (this->Sprite->Scale.X != 0.f)
    {
        this->Hair->Facing = (Facings)System::Math::Sign(this->Sprite->Scale.X);
    }
    Monocle::Entity::Update();
}

void BadelineDummy::Render()
{
    Microsoft::Xna::Framework::Vector2 renderPosition = this->Sprite->get_RenderPosition();
    this->Sprite->set_RenderPosition(Calc::Floor(this->Sprite->get_RenderPosition()));
    Monocle::Entity::Render();
    this->Sprite->set_RenderPosition(renderPosition);
}

BadelineDummy::~BadelineDummy()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BadelineDummy::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::BadelineDummy::Sprite", this->Sprite);
    result.Add("Celeste::BadelineDummy::Hair", this->Hair);
    result.Add("Celeste::BadelineDummy::AutoAnimator", this->AutoAnimator);
    result.Add("Celeste::BadelineDummy::Wave", this->Wave);
    result.Add("Celeste::BadelineDummy::Light", this->Light);
    result.Add("Celeste::BadelineDummy::floatNormal", this->floatNormal);
}
#endif

} // namespace Celeste
