#include "BreathingMinigame.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/enum_helpers.h>
#include <system/collections/ienumerator_ng.h>

#include "Tags.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "OVR.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualJoystick.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/GraphicsComponent.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "MagicGlow.h"
#include "Level.h"
#include "Language.h"
#include "Input.h"
#include "GFX.h"
#include "GaussianBlur.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "BreathingRumbler.h"
#include "BeforeRenderHook.h"
#include "Audio.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2027788808u, ::Celeste::BreathingMinigame::Particle, ThisTypeBaseTypesInfo);

void BreathingMinigame::Particle::Reset()
{
    float num = Calc::NextFloat(Calc::Random);
    num *= num * num * num;
    (*this).Position = Microsoft::Xna::Framework::Vector2(Calc::NextFloat(Calc::Random) * 1920.f, Calc::NextFloat(Calc::Random) * 1080.f);
    (*this).Scale = Calc::Map(num, 0.f, 1.f, 0.05f, 0.8f);
    (*this).Speed = (*this).Scale * Calc::Range(Calc::Random, 2.f, 8.f);
    (*this).Sin = Calc::NextFloat(Calc::Random, 6.2831855f);
}

BreathingMinigame::Particle::Particle() : Speed(0), Scale(0), Sin(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BreathingMinigame::Particle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::BreathingMinigame::Particle::Position", this->Position);
}
#endif


RTTI_INFO_IMPL_HASH(2451116866u, ::Celeste::BreathingMinigame, ThisTypeBaseTypesInfo);

const float BreathingMinigame::StablizeDuration = 30.f;
const float BreathingMinigame::StablizeLossRate = 0.5f;
const float BreathingMinigame::StablizeIncreaseDelay = 0.2f;
const float BreathingMinigame::StablizeLossPenalty = 0.5f;
const float BreathingMinigame::Acceleration = 280.f;
const float BreathingMinigame::Gravity = 280.f;
const float BreathingMinigame::Maxspeed = 200.f;
const float BreathingMinigame::Bounds = 450.f;
const float BreathingMinigame::BGFadeStart = 0.65f;
const float BreathingMinigame::featherSpriteOffset = -128.f;
const float BreathingMinigame::FadeBoxInMargin = 300.f;
const float BreathingMinigame::TargetSineAmplitude = 300.f;
const float BreathingMinigame::TargetSineFreq = 0.25f;
const float BreathingMinigame::TargetBoundsAtStart = 160.f;
const float BreathingMinigame::TargetBoundsAtEnd = 100.f;
const float BreathingMinigame::MaxRumble = 0.5f;
const float BreathingMinigame::PercentBeforeStartLosing = 0.4f;
const float BreathingMinigame::LoseDuration = 5.f;

Microsoft::Xna::Framework::Vector2 BreathingMinigame::get_screenCenter()
{
    return Microsoft::Xna::Framework::Vector2(1920.f, 1080.f) / 2.f;
}

BreathingMinigame::BreathingMinigame(bool winnable /* = true*/, System::SharedPtr<BreathingRumbler> rumbler /* = nullptr*/)
    : Completed(false), Pausing(false), winnable(false), boxAlpha(0), featherAlpha(0), bgAlpha(0), feather(0)
    , speed(0), stablizedTimer(0), currentTargetBounds(160.f), currentTargetCenter(0), speedMultiplier(1.f)
    , insideTargetTimer(0), boxEnabled(false), trailSpeed(0), losing(false), losingTimer(0), textAlpha(0), timer(0)
    , particleSpeed(0), particleAlpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->particleTexture = OVR::Atlas->idx_get(u"snow")->GetSubtexture(1, 1, 254, 254, nullptr);
    
    this->rumbler = rumbler;
    this->winnable = winnable;
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    Monocle::Entity::set_Depth(100);
    Monocle::Entity::Add(this->featherSprite = GFX::GuiSpriteBank->Create(u"feather"));
    this->featherSprite->Position = this->get_screenCenter() + Microsoft::Xna::Framework::Vector2::get_UnitY() * (this->feather + -128.f);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
    Monocle::Entity::Add(this->featherWave = System::MakeObject<SineWave>(0.25f, 0.f));
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&BreathingMinigame::BeforeRender, this))));
    this->particles = System::MakeArray<Celeste::BreathingMinigame::Particle>(50);
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        this->particles[i].Reset();
    }
    this->particleSpeed = 120.f;
}

System::SharedPtr<System::Collections::IEnumerator> BreathingMinigame::Routine()
{
    this->insideTargetTimer = 1.f;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        if (p > 1.f)
        {
            p = 1.f;
        }
        this->bgAlpha = p * 0.65f;
    }
    if (this->winnable)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.ShowText (1);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.FadeGameIn ();
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.ShowText (2);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.ShowText (3);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.ShowText (4);
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.ShowText (5);
        
    }
    else
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.FadeGameIn ();
        
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->FadeBoxIn(), true));
    float activeBounds = 450.f;
    while (this->stablizedTimer < 30.f)
    {
        float num = this->stablizedTimer / 30.f;
        bool flag = Input::Jump->get_Check() || Input::Dash->get_Check() || Input::Aim->get_Value().Y < 0.f;
        if (this->winnable)
        {
            Audio::SetMusicParam(u"calm", num);
            Audio::SetMusicParam(u"gondola_idle", num);
        }
        else
        {
            System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
            if (!this->losing)
            {
                float num2 = num / 0.4f;
                level->Session->Audio->Music->Layer(1, num2);
                level->Session->Audio->Music->Layer(3, 1.f - num2);
                level->Session->Audio->Apply(false);
            }
            else
            {
                level->Session->Audio->Music->Layer(1, 1.f - this->losingTimer);
                level->Session->Audio->Music->Layer(3, this->losingTimer);
                level->Session->Audio->Apply(false);
            }
        }
        if (!this->winnable && this->losing)
        {
            if (Calc::BetweenInterval(this->losingTimer * 10.f, 0.5f))
            {
                flag = !flag;
            }
            activeBounds = 450.f - Ease::CubeIn(this->losingTimer) * 200.f;
        }
        if (flag)
        {
            if (this->feather > -activeBounds)
            {
                this->speed -= 280.f * Engine::get_DeltaTime();
            }
            this->particleSpeed -= 2800.f * Engine::get_DeltaTime();
        }
        else
        {
            if (this->feather < activeBounds)
            {
                this->speed += 280.f * Engine::get_DeltaTime();
            }
            this->particleSpeed += 2800.f * Engine::get_DeltaTime();
        }
        this->speed = Calc::Clamp(this->speed, -200.f, 200.f);
        if (this->feather > activeBounds && this->speedMultiplier == 0.f && this->speed > 0.f)
        {
            this->speed = 0.f;
        }
        if (this->feather < activeBounds && this->speedMultiplier == 0.f && this->speed < 0.f)
        {
            this->speed = 0.f;
        }
        this->particleSpeed = Calc::Clamp(this->particleSpeed, -1600.f, 120.f);
        this->speedMultiplier = Calc::Approach(this->speedMultiplier, (float)(((this->feather < -activeBounds && this->speed < 0.f) || (this->feather > activeBounds && this->speed > 0.f)) ? 0 : 1), Engine::get_DeltaTime() * 4.f);
        this->currentTargetBounds = Calc::Approach(this->currentTargetBounds, 160.f + -60.f * num, Engine::get_DeltaTime() * 16.f);
        this->feather += this->speed * this->speedMultiplier * Engine::get_DeltaTime();
        if (this->boxEnabled)
        {
            this->currentTargetCenter = -this->sine->get_Value() * 300.f * Microsoft::Xna::Framework::MathHelper::Lerp(1.f, 0.f, Ease::CubeIn(num));
            float num3 = this->currentTargetCenter - this->currentTargetBounds;
            float num4 = this->currentTargetCenter + this->currentTargetBounds;
            if (this->feather > num3 && this->feather < num4)
            {
                this->insideTargetTimer += Engine::get_DeltaTime();
                if (this->insideTargetTimer > 0.2f)
                {
                    this->stablizedTimer += Engine::get_DeltaTime();
                }
                if (this->rumbler != nullptr)
                {
                    this->rumbler->Strength = 0.3f * (1.f - num);
                }
            }
            else
            {
                if (this->insideTargetTimer > 0.2f)
                {
                    this->stablizedTimer = System::Math::Max(0.f, this->stablizedTimer - 0.5f);
                }
                if (this->stablizedTimer > 0.f)
                {
                    this->stablizedTimer -= 0.5f * Engine::get_DeltaTime();
                }
                this->insideTargetTimer = 0.f;
                if (this->rumbler != nullptr)
                {
                    this->rumbler->Strength = 0.5f * (1.f - num);
                }
            }
        }
        else if (this->rumbler != nullptr)
        {
            this->rumbler->Strength = 0.2f;
        }
        float target = 0.65f + System::Math::Min(1.f, num / 0.8f) * 0.35000002f;
        this->bgAlpha = Calc::Approach(this->bgAlpha, target, Engine::get_DeltaTime());
        this->featherSprite->Position = this->get_screenCenter() + Microsoft::Xna::Framework::Vector2::get_UnitY() * (this->feather + -128.f);
        this->featherSprite->Play((this->insideTargetTimer > 0.f || !this->boxEnabled) ? System::String(u"hover") : System::String(u"flutter"), false, false);
        this->particleAlpha = Calc::Approach(this->particleAlpha, 1.f, Engine::get_DeltaTime());
        if (!this->winnable && this->stablizedTimer > 12.f)
        {
            this->losing = true;
        }
        if (this->losing)
        {
            this->losingTimer += Engine::get_DeltaTime() / 5.f;
            if (this->losingTimer > 1.f)
            {
                break;
            }
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (!this->winnable)
    {
        this->Pausing = true;
        while (this->Pausing)
        {
            if (this->rumbler != nullptr)
            {
                this->rumbler->Strength = Calc::Approach(this->rumbler->Strength, 1.f, 2.f * Engine::get_DeltaTime());
            }
            this->featherSprite->Position += (this->get_screenCenter() - this->featherSprite->Position) * (1.f - (float)System::Math::Pow(0.009999999776482582, (double)Engine::get_DeltaTime()));
            this->boxAlpha -= Engine::get_DeltaTime() * 10.f;
            this->particleAlpha = this->boxAlpha;
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->losing = false;
        this->losingTimer = 0.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.PopFeather ();
        
    }
    else
    {
        this->bgAlpha = 1.f;
        if (this->rumbler != nullptr)
        {
            this->rumbler->RemoveSelf();
            this->rumbler.reset();
        }
        while (this->boxAlpha > 0.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
            this->boxAlpha -= Engine::get_DeltaTime();
            this->particleAlpha = this->boxAlpha;
        }
        this->particleAlpha = 0.f;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 2f;
        
        while (this->featherAlpha > 0.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
            this->featherAlpha -= Engine::get_DeltaTime();
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 1f;
        
    }
    this->Completed = true;
    while (this->bgAlpha > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->bgAlpha -= Engine::get_DeltaTime() * (this->winnable ? 1.f : 10.f);
    }
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BreathingMinigame::ShowText(int32_t num)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.FadeTextTo (0f);
    
    this->text = Dialog::Clean(System::String(u"CH4_GONDOLA_FEATHER_") + num, nullptr);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.FadeTextTo (1f);
    
    while (!Input::MenuConfirm->get_Pressed())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.FadeTextTo (0f);
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BreathingMinigame::FadeGameIn()
{
    while (this->featherAlpha < 1.f)
    {
        this->featherAlpha += Engine::get_DeltaTime();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->featherAlpha = 1.f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BreathingMinigame::FadeBoxIn()
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.winnable ? 5f : 2f;
    
    while (System::Math::Abs(this->feather) > 300.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->boxEnabled = true;
    Monocle::Entity::Add(this->sine = System::MakeObject<SineWave>(0.12f, 0.f));
    while (this->boxAlpha < 1.f)
    {
        this->boxAlpha += Engine::get_DeltaTime();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->boxAlpha = 1.f;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BreathingMinigame::FadeTextTo(float v)
{
    if (this->textAlpha == v)
    {
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    float from = this->textAlpha;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 4.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->textAlpha = from + (v - from) * p;
    }
    this->textAlpha = v;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> BreathingMinigame::PopFeather()
{
    Audio::Play(u"event:/game/06_reflection/badeline_feather_slice");
    Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    if (this->rumbler != nullptr)
    {
        this->rumbler->RemoveSelf();
        this->rumbler.reset();
    }
    this->featherSprite->Rotation = 0.f;
    this->featherSprite->Play(u"hover", false, false);
    this->featherSprite->CenterOrigin();
    System::setter_add_wrap(this->featherSprite.GetPointer(), &GraphicsComponent::get_Y, &GraphicsComponent::set_Y, this->featherSprite->get_Height() / 2.f);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    this->featherSlice = System::MakeObject<Image>(GFX::Gui->idx_get(u"feather/slice"));
    this->featherSlice->CenterOrigin();
    this->featherSlice->Position = this->featherSprite->Position;
    this->featherSlice->Rotation = Calc::Angle(Microsoft::Xna::Framework::Vector2(96.f, 165.f), Microsoft::Xna::Framework::Vector2(140.f, 112.f));
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() * 8.f)
    {
        this->featherSlice->Scale.X = (0.25f + Calc::YoYo(p) * 0.75f) * 8.f;
        this->featherSlice->Scale.Y = (0.5f + (1.f - Calc::YoYo(p)) * 0.5f) * 8.f;
        this->featherSlice->Position = this->featherSprite->Position + Microsoft::Xna::Framework::Vector2::Lerp(Microsoft::Xna::Framework::Vector2(128.f, -128.f), Microsoft::Xna::Framework::Vector2(-128.f, 128.f), p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->featherSlice->Visible = false;
    (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Shake(0.3f);
    (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Flash(Microsoft::Xna::Framework::Color::get_White(), false);
    this->featherSprite->Visible = false;
    this->featherHalfLeft = System::MakeObject<Image>(GFX::Gui->idx_get(u"feather/feather_half0"));
    this->featherHalfLeft->CenterOrigin();
    this->featherHalfRight = System::MakeObject<Image>(GFX::Gui->idx_get(u"feather/feather_half1"));
    this->featherHalfRight->CenterOrigin();
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime())
    {
        this->featherHalfLeft->Position = this->featherSprite->Position + Microsoft::Xna::Framework::Vector2::Lerp(Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2(-128.f, -32.f), p);
        this->featherHalfRight->Position = this->featherSprite->Position + Microsoft::Xna::Framework::Vector2::Lerp(Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2(128.f, 32.f), p);
        this->featherAlpha = 1.f - p;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void BreathingMinigame::Update()
{
    this->timer += Engine::get_DeltaTime();
    this->trailSpeed = Calc::Approach(this->trailSpeed, this->speed, Engine::get_DeltaTime() * 200.f * 8.f);
    if (this->featherWave != nullptr)
    {
        this->featherSprite->Rotation = this->featherWave->get_Value() * 0.25f + 0.1f;
    }
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        System::ArrayPtr<BreathingMinigame::Particle> array = this->particles;
        int32_t num = i;
        array[num].Position.Y = array[num].Position.Y + this->particles[i].Speed * this->particleSpeed * Engine::get_DeltaTime();
        if (this->particleSpeed > -400.f)
        {
            System::ArrayPtr<BreathingMinigame::Particle> array2 = this->particles;
            int32_t num2 = i;
            array2[num2].Position.X = array2[num2].Position.X + (this->particleSpeed + 400.f) * (float)System::Math::Sin((double)this->particles[i].Sin) * 0.1f * Engine::get_DeltaTime();
        }
        System::ArrayPtr<BreathingMinigame::Particle> array3 = this->particles;
        int32_t num3 = i;
        array3[num3].Sin = array3[num3].Sin + Engine::get_DeltaTime();
        if (this->particles[i].Position.Y < -128.f || this->particles[i].Position.Y > 1208.f)
        {
            this->particles[i].Reset();
            if (this->particleSpeed < 0.f)
            {
                this->particles[i].Position.Y = 1208.f;
            }
            else
            {
                this->particles[i].Position.Y = -128.f;
            }
        }
    }
    Monocle::Entity::Update();
}

void BreathingMinigame::BeforeRender()
{
    if (this->featherBuffer == nullptr)
    {
        int32_t num = System::Math::Min(1920, Engine::get_ViewWidth());
        int32_t num2 = System::Math::Min(1080, Engine::get_ViewHeight());
        this->featherBuffer = VirtualContent::CreateRenderTarget(u"breathing-minigame-a", num, num2, false, true, 0);
        this->smokeBuffer = VirtualContent::CreateRenderTarget(u"breathing-minigame-b", num / 2, num2 / 2, false, true, 0);
        this->tempBuffer = VirtualContent::CreateRenderTarget(u"breathing-minigame-c", num / 2, num2 / 2, false, true, 0);
    }
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(this->featherBuffer->Target);
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
    Microsoft::Xna::Framework::Matrix transformMatrix = Microsoft::Xna::Framework::Matrix::CreateScale((float)this->featherBuffer->get_Width() / 1920.f);
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr, nullptr, transformMatrix);
    if (this->losing)
    {
        this->featherSprite->Position += Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, -1, 1), (float)Calc::Range(Calc::Random, -1, 1))) * this->losingTimer * 10.f;
        this->featherSprite->Rotation += (float)Calc::Range(Calc::Random, -1, 1) * this->losingTimer * 0.1f;
    }
    this->featherSprite->Color = Microsoft::Xna::Framework::Color::get_White() * this->featherAlpha;
    if (this->featherSprite->Visible)
    {
        this->featherSprite->Render();
    }
    if (this->featherSlice != nullptr && this->featherSlice->Visible)
    {
        this->featherSlice->Render();
    }
    if (this->featherHalfLeft != nullptr && this->featherHalfLeft->Visible)
    {
        this->featherHalfLeft->Color = Microsoft::Xna::Framework::Color::get_White() * this->featherAlpha;
        this->featherHalfRight->Color = Microsoft::Xna::Framework::Color::get_White() * this->featherAlpha;
        this->featherHalfLeft->Render();
        this->featherHalfRight->Render();
    }
    Draw::get_SpriteBatch()->End();
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(this->smokeBuffer->Target);
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
    MagicGlow::Render(this->featherBuffer->Target, this->timer, -this->trailSpeed / 200.f * 2.f, Microsoft::Xna::Framework::Matrix::CreateScale(0.5f));
    GaussianBlur::Blur(this->smokeBuffer->Target, this->tempBuffer, this->smokeBuffer, 0.f, true, Celeste::GaussianBlur::Samples::Nine, 1.f, Celeste::GaussianBlur::Direction::Both, 1.f);
}

void BreathingMinigame::Render()
{
    Microsoft::Xna::Framework::Color value = (this->insideTargetTimer > 0.2f) ? Microsoft::Xna::Framework::Color::get_White() : (Microsoft::Xna::Framework::Color::get_White() * 0.6f);
    Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * this->bgAlpha);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level != nullptr && (level->get_FrozenOrPaused() || level->RetryPlayerCorpse != nullptr || level->SkippingCutscene))
    {
        return;
    }
    System::SharedPtr<MTexture> mtexture = GFX::Gui->idx_get(u"feather/border");
    System::SharedPtr<MTexture> mtexture2 = GFX::Gui->idx_get(u"feather/box");
    Microsoft::Xna::Framework::Vector2 scale(((float)mtexture->get_Width() * 2.f - 32.f) / (float)mtexture2->get_Width(), (this->currentTargetBounds * 2.f - 32.f) / (float)mtexture2->get_Height());
    mtexture2->DrawCentered(this->get_screenCenter() + Microsoft::Xna::Framework::Vector2(0.f, this->currentTargetCenter), Microsoft::Xna::Framework::Color::get_White() * this->boxAlpha * 0.25f, scale);
    mtexture->Draw(this->get_screenCenter() + Microsoft::Xna::Framework::Vector2((float)(-(float)mtexture->get_Width()), this->currentTargetCenter - this->currentTargetBounds), Microsoft::Xna::Framework::Vector2::get_Zero(), value * this->boxAlpha, Microsoft::Xna::Framework::Vector2::get_One());
    mtexture->Draw(this->get_screenCenter() + Microsoft::Xna::Framework::Vector2((float)mtexture->get_Width(), this->currentTargetCenter + this->currentTargetBounds), Microsoft::Xna::Framework::Vector2::get_Zero(), value * this->boxAlpha, Microsoft::Xna::Framework::Vector2(-1.f, -1.f));
    if (this->featherBuffer != nullptr && !this->featherBuffer->get_IsDisposed())
    {
        float num = 1920.f / (float)this->featherBuffer->get_Width();
        Draw::get_SpriteBatch()->Draw(this->smokeBuffer->Target, Microsoft::Xna::Framework::Vector2::get_Zero(), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->smokeBuffer->get_Bounds()), Microsoft::Xna::Framework::Color::get_White() * 0.3f, 0.f, Microsoft::Xna::Framework::Vector2::get_Zero(), num * 2.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
        Draw::get_SpriteBatch()->Draw(this->featherBuffer->Target, Microsoft::Xna::Framework::Vector2::get_Zero(), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->featherBuffer->get_Bounds()), Microsoft::Xna::Framework::Color::get_White(), 0.f, Microsoft::Xna::Framework::Vector2::get_Zero(), num, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
    }
    Microsoft::Xna::Framework::Vector2 value2(1.f, 1.f);
    if (this->particleSpeed < 0.f)
    {
        value2 = Microsoft::Xna::Framework::Vector2(System::Math::Min(1.f, 1.f / (-this->particleSpeed * 0.004f)), System::Math::Max(1.f, 1.f * -this->particleSpeed * 0.004f));
    }
    for (int32_t i = 0; i < this->particles->get_Length(); i++)
    {
        Microsoft::Xna::Framework::Vector2 position = this->particles[i].Position;
        Microsoft::Xna::Framework::Vector2 scale2 = this->particles[i].Scale * value2;
        this->particleTexture->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White() * (0.5f * this->particleAlpha), scale2);
    }
    if (!System::String::IsNullOrEmpty(this->text) && this->textAlpha > 0.f)
    {
        ActiveFont::Draw(this->text, Microsoft::Xna::Framework::Vector2(960.f, 920.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_White() * this->textAlpha);
    }
    if (!System::String::IsNullOrEmpty(this->text) && this->textAlpha >= 1.f)
    {
        Microsoft::Xna::Framework::Vector2 vector = ActiveFont::Measure(this->text);
        Microsoft::Xna::Framework::Vector2 position2 = Microsoft::Xna::Framework::Vector2((1920.f + vector.X) / 2.f + 40.f, 920.f + vector.Y / 2.f - 16.f) + Microsoft::Xna::Framework::Vector2(0.f, (float)((System::Math::Modulus(this->timer,1.f) < 0.25f) ? 6 : 0));
        GFX::Gui->idx_get(u"textboxbutton")->DrawCentered(position2);
    }
}

void BreathingMinigame::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Entity::Removed(scene);
}

void BreathingMinigame::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Entity::SceneEnd(scene);
}

void BreathingMinigame::Dispose()
{
    if (this->featherBuffer != nullptr && !this->featherBuffer->get_IsDisposed())
    {
        this->featherBuffer->Dispose();
        this->featherBuffer.reset();
        this->smokeBuffer->Dispose();
        this->smokeBuffer.reset();
        this->tempBuffer->Dispose();
        this->tempBuffer.reset();
    }
}

BreathingMinigame::~BreathingMinigame()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BreathingMinigame::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::BreathingMinigame::featherSprite", this->featherSprite);
    result.Add("Celeste::BreathingMinigame::featherSlice", this->featherSlice);
    result.Add("Celeste::BreathingMinigame::featherHalfLeft", this->featherHalfLeft);
    result.Add("Celeste::BreathingMinigame::featherHalfRight", this->featherHalfRight);
    result.Add("Celeste::BreathingMinigame::sine", this->sine);
    result.Add("Celeste::BreathingMinigame::featherWave", this->featherWave);
    result.Add("Celeste::BreathingMinigame::rumbler", this->rumbler);
    result.Add("Celeste::BreathingMinigame::featherBuffer", this->featherBuffer);
    result.Add("Celeste::BreathingMinigame::smokeBuffer", this->smokeBuffer);
    result.Add("Celeste::BreathingMinigame::tempBuffer", this->tempBuffer);
    result.Add("Celeste::BreathingMinigame::particles", this->particles);
    result.Add("Celeste::BreathingMinigame::particleTexture", this->particleTexture);
}
#endif

} // namespace Celeste
