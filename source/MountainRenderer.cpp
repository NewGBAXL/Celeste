#include "MountainRenderer.h"

#include <system/string_extra.h>
#include <system/scope_guard.h>
#include <system/convert.h>
#include <system/console.h>

#include "OVR.h"
#include "OverworldLoader.h"
#include "Overworld.h"
#include "MountainModel.h"
#include "Monocle/VirtualJoystick.h"
#include "Monocle/Scene.h"
#include "Monocle/QuaternionExt.h"
#include "Monocle/MTexture.h"
#include "Monocle/MInput.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Input.h"
#include "HiresSnow.h"
#include "FMOD/Studio/EventInstance.h"
#include "Celeste.h"
#include "Audio.h"
#include "AreaData.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2745419833u, ::Celeste::MountainRenderer, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector3 MountainRenderer::RotateLookAt = Microsoft::Xna::Framework::Vector3(0.f, 7.f, 0.f);
const float MountainRenderer::rotateDistance = 15.f;
const float MountainRenderer::rotateYPosition = 3.f;
const float MountainRenderer::DurationDivisor = 3.f;

MountainCamera MountainRenderer::get_Camera()
{
    return this->Model->Camera;
}

bool MountainRenderer::get_Animating()
{
    return pr_Animating;
}

void MountainRenderer::set_Animating(bool value)
{
    pr_Animating = value;
}

int32_t MountainRenderer::get_Area()
{
    return pr_Area;
}

void MountainRenderer::set_Area(int32_t value)
{
    pr_Area = value;
}

MountainRenderer::MountainRenderer() : pr_Animating(false), pr_Area(0), ForceNearFog(false), AllowUserRotation(true)
    , rotateAroundCenter(false), rotateAroundTarget(false), rotateAroundTargetDistance(0), rotateTimer(1.5707964f)
    , inFreeCameraDebugMode(false), percent(1.f), duration(1.f), easeCameraRotationAngleTo(0), timer(0), door(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Model = System::MakeObject<MountainModel>();
    this->GotoRotationMode();
}

void MountainRenderer::Dispose()
{
    this->Model->Dispose();
}

void MountainRenderer::Update(System::SharedPtr<Monocle::Scene> scene)
{
    this->timer += Engine::get_DeltaTime();
    this->Model->Update();
    Microsoft::Xna::Framework::Vector2 value = this->AllowUserRotation ? (-Input::MountainAim->get_Value() * 0.8f) : Microsoft::Xna::Framework::Vector2::get_Zero();
    this->userOffset += (value - this->userOffset) * (1.f - (float)System::Math::Pow(0.009999999776482582, (double)Engine::get_DeltaTime()));
    if (!this->rotateAroundCenter)
    {
        if (this->get_Area() == 8)
        {
            this->userOffset.Y = System::Math::Max(0.f, this->userOffset.Y);
        }
        if (this->get_Area() == 7)
        {
            this->userOffset.X = Calc::Clamp(this->userOffset.X, -0.4f, 0.4f);
        }
    }
    if (!this->inFreeCameraDebugMode)
    {
        if (this->rotateAroundCenter)
        {
            this->rotateTimer -= Engine::get_DeltaTime() * 0.1f;
            Microsoft::Xna::Framework::Vector3 value2((float)System::Math::Cos((double)this->rotateTimer) * 15.f, 3.f, (float)System::Math::Sin((double)this->rotateTimer) * 15.f);
            System::SharedPtr<MountainModel> model = this->Model;
            model->Camera.Position = model->Camera.Position + (value2 - this->Model->Camera.Position) * (1.f - (float)System::Math::Pow(0.10000000149011612, (double)Engine::get_DeltaTime()));
            this->Model->Camera.Target = MountainRenderer::RotateLookAt + Microsoft::Xna::Framework::Vector3::get_Up() * this->userOffset.Y;
            Microsoft::Xna::Framework::Quaternion quaternion = QuaternionExt::LookAt(System::Default<Microsoft::Xna::Framework::Quaternion>(), this->Model->Camera.Position, this->Model->Camera.Target, Microsoft::Xna::Framework::Vector3::get_Up());
            this->Model->Camera.Rotation = Microsoft::Xna::Framework::Quaternion::Slerp(this->Model->Camera.Rotation, quaternion, Engine::get_DeltaTime() * 4.f);
            this->UntiltedCamera = this->get_Camera();
        }
        else
        {
            if (this->get_Animating())
            {
                this->percent = Calc::Approach(this->percent, 1.f, Engine::get_DeltaTime() / this->duration);
                float num = Ease::SineOut(this->percent);
                this->Model->Camera.Position = this->GetBetween(this->easeCameraFrom.Position, this->easeCameraTo.Position, num);
                this->Model->Camera.Target = this->GetBetween(this->easeCameraFrom.Target, this->easeCameraTo.Target, num);
                Microsoft::Xna::Framework::Vector3 vector = QuaternionExt::Forward(this->easeCameraFrom.Rotation);
                Microsoft::Xna::Framework::Vector3 vector2 = QuaternionExt::Forward(this->easeCameraTo.Rotation);
                float length = Calc::LerpClamp(Calc::XZ(vector).Length(), Calc::XZ(vector2).Length(), num);
                Microsoft::Xna::Framework::Vector2 vector3 = Calc::AngleToVector(Microsoft::Xna::Framework::MathHelper::Lerp(Calc::Angle(Calc::XZ(vector)), this->easeCameraRotationAngleTo, num), length);
                float y = Calc::LerpClamp(vector.Y, vector2.Y, num);
                this->Model->Camera.Rotation = QuaternionExt::LookAt(System::Default<Microsoft::Xna::Framework::Quaternion>(), Microsoft::Xna::Framework::Vector3(vector3.X, y, vector3.Y), Microsoft::Xna::Framework::Vector3::get_Up());
                if (this->percent >= 1.f)
                {
                    this->rotateTimer = Calc::Angle(Microsoft::Xna::Framework::Vector2(this->Model->Camera.Position.X, this->Model->Camera.Position.Z));
                    this->set_Animating(false);
                    if (this->OnEaseEnd != nullptr)
                    {
                        this->OnEaseEnd();
                    }
                }
            }
            else if (this->rotateAroundTarget)
            {
                this->rotateTimer -= Engine::get_DeltaTime() * 0.1f;
                float num2 = (Microsoft::Xna::Framework::Vector2(this->easeCameraTo.Target.X, this->easeCameraTo.Target.Z) - Microsoft::Xna::Framework::Vector2(this->easeCameraTo.Position.X, this->easeCameraTo.Position.Z)).Length();
                Microsoft::Xna::Framework::Vector3 value3(this->easeCameraTo.Target.X + (float)System::Math::Cos((double)this->rotateTimer) * num2, this->easeCameraTo.Position.Y, this->easeCameraTo.Target.Z + (float)System::Math::Sin((double)this->rotateTimer) * num2);
                System::SharedPtr<MountainModel> model2 = this->Model;
                model2->Camera.Position = model2->Camera.Position + (value3 - this->Model->Camera.Position) * (1.f - (float)System::Math::Pow(0.10000000149011612, (double)Engine::get_DeltaTime()));
                this->Model->Camera.Target = this->easeCameraTo.Target + Microsoft::Xna::Framework::Vector3::get_Up() * this->userOffset.Y * 2.f + Microsoft::Xna::Framework::Vector3::get_Left() * this->userOffset.X * 2.f;
                Microsoft::Xna::Framework::Quaternion quaternion2 = QuaternionExt::LookAt(System::Default<Microsoft::Xna::Framework::Quaternion>(), this->Model->Camera.Position, this->Model->Camera.Target, Microsoft::Xna::Framework::Vector3::get_Up());
                this->Model->Camera.Rotation = Microsoft::Xna::Framework::Quaternion::Slerp(this->Model->Camera.Rotation, quaternion2, Engine::get_DeltaTime() * 4.f);
                this->UntiltedCamera = this->get_Camera();
            }
            else
            {
                this->Model->Camera.Rotation = this->easeCameraTo.Rotation;
                this->Model->Camera.Target = this->easeCameraTo.Target;
            }
            this->UntiltedCamera = this->get_Camera();
            if (this->userOffset != Microsoft::Xna::Framework::Vector2::get_Zero() && !this->rotateAroundTarget)
            {
                Microsoft::Xna::Framework::Vector3 value4 = QuaternionExt::Left(this->Model->Camera.Rotation) * this->userOffset.X * 0.25f;
                Microsoft::Xna::Framework::Vector3 value5 = QuaternionExt::Up(this->Model->Camera.Rotation) * this->userOffset.Y * 0.25f;
                Microsoft::Xna::Framework::Vector3 pos = this->Model->Camera.Position + QuaternionExt::Forward(this->Model->Camera.Rotation) + value4 + value5;
                this->Model->Camera.LookAt(pos);
            }
        }
    }
    else
    {
        Microsoft::Xna::Framework::Vector3 vector4 = Microsoft::Xna::Framework::Vector3::Transform(Microsoft::Xna::Framework::Vector3::get_Forward(), QuaternionExt::Conjugated(this->Model->Camera.Rotation));
        this->Model->Camera.Rotation = QuaternionExt::LookAt(this->Model->Camera.Rotation, Microsoft::Xna::Framework::Vector3::get_Zero(), vector4, Microsoft::Xna::Framework::Vector3::get_Up());
        Microsoft::Xna::Framework::Vector3 vector5 = Microsoft::Xna::Framework::Vector3::Transform(Microsoft::Xna::Framework::Vector3::get_Left(), QuaternionExt::Conjugated(this->Model->Camera.Rotation));
        Microsoft::Xna::Framework::Vector3 vector6(0.f, 0.f, 0.f);
        if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::W))
        {
            vector6 += vector4;
        }
        if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::S))
        {
            vector6 -= vector4;
        }
        if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::D))
        {
            vector6 -= vector5;
        }
        if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::A))
        {
            vector6 += vector5;
        }
        if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::Q))
        {
            vector6 += Microsoft::Xna::Framework::Vector3::get_Up();
        }
        if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::Z))
        {
            vector6 += Microsoft::Xna::Framework::Vector3::get_Down();
        }
        System::SharedPtr<MountainModel> model3 = this->Model;
        model3->Camera.Position = model3->Camera.Position + vector6 * (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::LeftShift) ? 0.5f : 5.f) * Engine::get_DeltaTime();
        if (MInput::get_Mouse()->get_CheckLeftButton())
        {
            Microsoft::Xna::Framework::Input::MouseState state = Microsoft::Xna::Framework::Input::Mouse::GetState();
            int32_t num3 = Engine::get_Graphics()->get_GraphicsDevice()->get_Viewport().get_Width() / 2;
            int32_t num4 = Engine::get_Graphics()->get_GraphicsDevice()->get_Viewport().get_Height() / 2;
            int32_t num5 = state.get_X() - num3;
            int32_t num6 = state.get_Y() - num4;
            System::SharedPtr<MountainModel> model4 = this->Model;
            model4->Camera.Rotation = model4->Camera.Rotation * Microsoft::Xna::Framework::Quaternion::CreateFromAxisAngle(Microsoft::Xna::Framework::Vector3::get_Up(), (float)num5 * 0.1f * Engine::get_DeltaTime());
            System::SharedPtr<MountainModel> model5 = this->Model;
            model5->Camera.Rotation = model5->Camera.Rotation * Microsoft::Xna::Framework::Quaternion::CreateFromAxisAngle(vector5, (float)(-(float)num6) * 0.1f * Engine::get_DeltaTime());
            Microsoft::Xna::Framework::Input::Mouse::SetPosition(num3, num4);
        }
        if (this->get_Area() >= 0)
        {
            Microsoft::Xna::Framework::Vector3 target = AreaData::Areas->idx_get(this->get_Area())->MountainIdle.Target;
            Microsoft::Xna::Framework::Vector3 vector7 = vector5 * 0.05f;
            Microsoft::Xna::Framework::Vector3 value6 = Microsoft::Xna::Framework::Vector3::get_Up() * 0.05f;
            this->Model->DebugPoints->Clear();
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target - vector7 + value6, Microsoft::Xna::Framework::Color::get_Red()));
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target + vector7 + value6, Microsoft::Xna::Framework::Color::get_Red()));
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target + vector7 - value6, Microsoft::Xna::Framework::Color::get_Red()));
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target - vector7 + value6, Microsoft::Xna::Framework::Color::get_Red()));
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target + vector7 - value6, Microsoft::Xna::Framework::Color::get_Red()));
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target - vector7 - value6, Microsoft::Xna::Framework::Color::get_Red()));
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target - vector7 * 0.25f - value6, Microsoft::Xna::Framework::Color::get_Red()));
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target + vector7 * 0.25f - value6, Microsoft::Xna::Framework::Color::get_Red()));
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target + vector7 * 0.25f + Microsoft::Xna::Framework::Vector3::get_Down() * 100.f, Microsoft::Xna::Framework::Color::get_Red()));
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target - vector7 * 0.25f - value6, Microsoft::Xna::Framework::Color::get_Red()));
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target + vector7 * 0.25f + Microsoft::Xna::Framework::Vector3::get_Down() * 100.f, Microsoft::Xna::Framework::Color::get_Red()));
            this->Model->DebugPoints->Add(Microsoft::Xna::Framework::Graphics::VertexPositionColor(target - vector7 * 0.25f + Microsoft::Xna::Framework::Vector3::get_Down() * 100.f, Microsoft::Xna::Framework::Color::get_Red()));
        }
    }
    this->door = Calc::Approach(this->door, (float)((this->get_Area() == 9 && !this->rotateAroundCenter) ? 1 : 0), Engine::get_DeltaTime() * 1.f);
    this->Model->CoreWallPosition = Microsoft::Xna::Framework::Vector3::Lerp(Microsoft::Xna::Framework::Vector3::get_Zero(), -Microsoft::Xna::Framework::Vector3(-1.5f, 1.5f, 1.f), Ease::CubeInOut(this->door));
    this->Model->NearFogAlpha = Calc::Approach(this->Model->NearFogAlpha, (float)((this->ForceNearFog || this->rotateAroundCenter) ? 1 : 0), (float)(this->rotateAroundCenter ? 1 : 4) * Engine::get_DeltaTime());
    if (Celeste::Celeste::PlayMode == Celeste::Celeste::PlayModes::Debug)
    {
        if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::P))
        {
            System::Console::WriteLine(this->GetCameraString());
        }
        if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::F2))
        {
            Engine::set_Scene(System::MakeObject<OverworldLoader>(Celeste::Overworld::StartMode::ReturnFromOptions, nullptr));
        }
        if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::Space))
        {
            this->inFreeCameraDebugMode = !this->inFreeCameraDebugMode;
        }
        this->Model->DrawDebugPoints = this->inFreeCameraDebugMode;
        if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::F1))
        {
            AreaData::ReloadMountainViews();
        }
    }
}

Microsoft::Xna::Framework::Vector3 MountainRenderer::GetBetween(Microsoft::Xna::Framework::Vector3 from, Microsoft::Xna::Framework::Vector3 to, float ease)
{
    Microsoft::Xna::Framework::Vector2 from2(from.X, from.Z);
    Microsoft::Xna::Framework::Vector2 from3(to.X, to.Z);
    float startAngle = Calc::Angle(from2, Microsoft::Xna::Framework::Vector2::get_Zero());
    float endAngle = Calc::Angle(from3, Microsoft::Xna::Framework::Vector2::get_Zero());
    float angleRadians = Calc::AngleLerp(startAngle, endAngle, ease);
    float num = from2.Length();
    float num2 = from3.Length();
    float length = num + (num2 - num) * ease;
    float y = from.Y + (to.Y - from.Y) * ease;
    Microsoft::Xna::Framework::Vector2 vector = -Calc::AngleToVector(angleRadians, length);
    return Microsoft::Xna::Framework::Vector3(vector.X, y, vector.Y);
}

void MountainRenderer::BeforeRender(System::SharedPtr<Monocle::Scene> scene)
{
    this->Model->BeforeRender(scene);
}

void MountainRenderer::Render(System::SharedPtr<Monocle::Scene> scene)
{
    this->Model->Render();
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Immediate, Microsoft::Xna::Framework::Graphics::BlendState::NonPremultiplied, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr, nullptr, Engine::ScreenMatrix);
    OVR::Atlas->idx_get(u"vignette")->Draw(Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White() * 0.2f);
    Draw::get_SpriteBatch()->End();
    if (this->inFreeCameraDebugMode)
    {
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Immediate, Microsoft::Xna::Framework::Graphics::BlendState::NonPremultiplied, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr, nullptr, Engine::ScreenMatrix);
        ActiveFont::DrawOutline(this->GetCameraString(), Microsoft::Xna::Framework::Vector2(8.f, 8.f), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Vector2::get_One() * 0.75f, Microsoft::Xna::Framework::Color::get_White(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
        Draw::get_SpriteBatch()->End();
    }
}

void MountainRenderer::SnapCamera(int32_t area, MountainCamera transform, bool targetRotate /* = false*/)
{
    this->set_Area(area);
    this->set_Animating(false);
    this->rotateAroundCenter = false;
    this->rotateAroundTarget = targetRotate;
    this->Model->Camera = transform;
    this->percent = 1.f;
}

void MountainRenderer::SnapState(int32_t state)
{
    this->Model->SnapState(state);
}

float MountainRenderer::EaseCamera(int32_t area, MountainCamera transform, System::Nullable<float> duration /* = nullptr*/, bool nearTarget /* = true*/, bool targetRotate /* = false*/)
{
    if (this->get_Area() != area && area >= 0)
    {
        this->PlayWhoosh(this->get_Area(), area);
    }
    this->set_Area(area);
    this->percent = 0.f;
    this->set_Animating(true);
    this->rotateAroundCenter = false;
    this->rotateAroundTarget = targetRotate;
    this->userOffset = Microsoft::Xna::Framework::Vector2::get_Zero();
    this->easeCameraFrom = this->Model->Camera;
    if (nearTarget)
    {
        this->easeCameraFrom.Target = this->easeCameraFrom.Position + Calc::SafeNormalize((this->easeCameraFrom.Target - this->easeCameraFrom.Position)) * 0.5f;
    }
    this->easeCameraTo = transform;
    float num = Calc::Angle(Calc::XZ(QuaternionExt::Forward(this->easeCameraFrom.Rotation)));
    float radiansB = Calc::Angle(Calc::XZ(QuaternionExt::Forward(this->easeCameraTo.Rotation)));
    float num2 = Calc::AngleDiff(num, radiansB);
    float num3 = (float)(-(float)System::Math::Sign(num2)) * (6.2831855f - System::Math::Abs(num2));
    Microsoft::Xna::Framework::Vector3 between = this->GetBetween(this->easeCameraFrom.Position, this->easeCameraTo.Position, 0.5f);
    Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(Microsoft::Xna::Framework::MathHelper::Lerp(num, num + num2, 0.5f), 1.f);
    Microsoft::Xna::Framework::Vector2 vector2 = Calc::AngleToVector(Microsoft::Xna::Framework::MathHelper::Lerp(num, num + num3, 0.5f), 1.f);
    if ((between + Microsoft::Xna::Framework::Vector3(vector.X, 0.f, vector.Y)).Length() < (between + Microsoft::Xna::Framework::Vector3(vector2.X, 0.f, vector2.Y)).Length())
    {
        this->easeCameraRotationAngleTo = num + num2;
    }
    else
    {
        this->easeCameraRotationAngleTo = num + num3;
    }
    if (duration == nullptr)
    {
        this->duration = this->GetDuration(this->easeCameraFrom, this->easeCameraTo);
    }
    else
    {
        this->duration = duration.get_Value();
    }
    return this->duration;
}

void MountainRenderer::EaseState(int32_t state)
{
    this->Model->EaseState(state);
}

void MountainRenderer::GotoRotationMode()
{
    if (!this->rotateAroundCenter)
    {
        this->rotateAroundCenter = true;
        this->rotateTimer = Calc::Angle(Microsoft::Xna::Framework::Vector2(this->Model->Camera.Position.X, this->Model->Camera.Position.Z));
        this->Model->EaseState(0);
    }
}

float MountainRenderer::GetDuration(MountainCamera from, MountainCamera to)
{
    float value = Calc::AngleDiff(Calc::Angle(Microsoft::Xna::Framework::Vector2(from.Position.X, from.Position.Z), Microsoft::Xna::Framework::Vector2(from.Target.X, from.Target.Z)), Calc::Angle(Microsoft::Xna::Framework::Vector2(to.Position.X, to.Position.Z), Microsoft::Xna::Framework::Vector2(to.Target.X, to.Target.Z)));
    double val = System::Math::Sqrt((double)(from.Position - to.Position).Length()) / 3.0;
    return Calc::Clamp((float)(System::Math::Max((double)(System::Math::Abs(value) * 0.5f), val) * 0.699999988079071), 0.3f, 1.1f);
}

void MountainRenderer::PlayWhoosh(int32_t from, int32_t to)
{
    System::String text = u"";
    if (from == 0 && to == 1)
    {
        text = u"event:/ui/world_map/whoosh/400ms_forward";
    }
    else if (from == 1 && to == 0)
    {
        text = u"event:/ui/world_map/whoosh/400ms_back";
    }
    else if (from == 1 && to == 2)
    {
        text = u"event:/ui/world_map/whoosh/600ms_forward";
    }
    else if (from == 2 && to == 1)
    {
        text = u"event:/ui/world_map/whoosh/600ms_back";
    }
    else if (from < to && from > 1 && from < 7)
    {
        text = u"event:/ui/world_map/whoosh/700ms_forward";
    }
    else if (from > to && from > 2 && from < 8)
    {
        text = u"event:/ui/world_map/whoosh/700ms_back";
    }
    else if (from == 7 && to == 8)
    {
        text = u"event:/ui/world_map/whoosh/1000ms_forward";
    }
    else if (from == 8 && to == 7)
    {
        text = u"event:/ui/world_map/whoosh/1000ms_back";
    }
    else if (from == 8 && to == 9)
    {
        text = u"event:/ui/world_map/whoosh/600ms_forward";
    }
    else if (from == 9 && to == 8)
    {
        text = u"event:/ui/world_map/whoosh/600ms_back";
    }
    else if (from == 9 && to == 10)
    {
        text = u"event:/ui/world_map/whoosh/1000ms_forward";
    }
    else if (from == 10 && to == 9)
    {
        text = u"event:/ui/world_map/whoosh/1000ms_back";
    }
    if (!System::String::IsNullOrEmpty(text))
    {
        Audio::Play(text);
    }
}

System::String MountainRenderer::GetCameraString()
{
    Microsoft::Xna::Framework::Vector3 position = this->Model->Camera.Position;
    Microsoft::Xna::Framework::Vector3 vector = position + Microsoft::Xna::Framework::Vector3::Transform(Microsoft::Xna::Framework::Vector3::get_Forward(), QuaternionExt::Conjugated(this->Model->Camera.Rotation)) * 2.f;
    return System::StringExtra::Concat(System::MakeArray<System::String>({u"position=\"", System::Convert::ToString(position.X, u"0.000"), u", ", System::Convert::ToString(position.Y, u"0.000"), u", ", System::Convert::ToString(position.Z, u"0.000"), u"\" \ntarget=\"", System::Convert::ToString(vector.X, u"0.000"), u", ", System::Convert::ToString(vector.Y, u"0.000"), u", ", System::Convert::ToString(vector.Z, u"0.000"), u"\""}));
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MountainRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Renderer::GetSharedMembers(result);
    
    result.Add("Celeste::MountainRenderer::OnEaseEnd", this->OnEaseEnd);
    result.Add("Celeste::MountainRenderer::UntiltedCamera", this->UntiltedCamera);
    result.Add("Celeste::MountainRenderer::Model", this->Model);
    result.Add("Celeste::MountainRenderer::userOffset", this->userOffset);
    result.Add("Celeste::MountainRenderer::easeCameraFrom", this->easeCameraFrom);
    result.Add("Celeste::MountainRenderer::easeCameraTo", this->easeCameraTo);
}
#endif

} // namespace Celeste
