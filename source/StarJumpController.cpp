#include "StarJumpController.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "Player.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "GFX.h"
#include "BeforeRenderHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2924686917u, ::Celeste::StarJumpController::Ray, ThisTypeBaseTypesInfo);

void StarJumpController::Ray::Reset()
{
    (*this).Percent = 0.f;
    (*this).X = Calc::NextFloat(Calc::Random, 320.f);
    (*this).Y = Calc::NextFloat(Calc::Random, 580.f);
    (*this).Duration = 4.f + Calc::NextFloat(Calc::Random) * 8.f;
    (*this).Width = (float)Calc::Random->Next(8, 80);
    (*this).Length = (float)Calc::Random->Next(20, 200);
}

StarJumpController::Ray::Ray() : X(0), Y(0), Percent(0), Duration(0), Width(0), Length(0)
{
}


RTTI_INFO_IMPL_HASH(1091764517u, ::Celeste::StarJumpController, ThisTypeBaseTypesInfo);

const int32_t StarJumpController::RayCount = 100;

StarJumpController::StarJumpController() : minY(0), maxY(0), minX(0), maxX(0), cameraOffsetMarker(0)
    , cameraOffsetTimer(0), vertexCount(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->vertices = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(600);
    this->rayColor = Calc::HexToColor(u"a3ffff") * 0.25f;
    this->rays = System::MakeArray<Celeste::StarJumpController::Ray>(100);
    
    this->InitBlockFill();
}

void StarJumpController::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    this->minY = (float)(this->level->get_Bounds().get_Top() + 80);
    this->maxY = (float)(this->level->get_Bounds().get_Top() + 1800);
    this->minX = (float)(this->level->get_Bounds().get_Left() + 80);
    this->maxX = (float)(this->level->get_Bounds().get_Right() - 80);
    this->level->Session->Audio->Music->Event = u"event:/music/lvl6/starjump";
    this->level->Session->Audio->Music->Layer(1, 1.f);
    this->level->Session->Audio->Music->Layer(2, 0.f);
    this->level->Session->Audio->Music->Layer(3, 0.f);
    this->level->Session->Audio->Music->Layer(4, 0.f);
    this->level->Session->Audio->Apply(false);
    this->random = System::MakeObject<System::Random>(666);
    Monocle::Entity::Add(System::MakeObject<BeforeRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&StarJumpController::BeforeRender, this))));
}

void StarJumpController::Update()
{
    Monocle::Entity::Update();
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        float centerY = entity->get_CenterY();
        this->level->Session->Audio->Music->Layer(1, Calc::ClampedMap(centerY, this->maxY, this->minY, 1.f, 0.f));
        this->level->Session->Audio->Music->Layer(2, Calc::ClampedMap(centerY, this->maxY, this->minY, 0.f, 1.f));
        this->level->Session->Audio->Apply(false);
        if (this->level->CameraOffset->Y == -38.4f)
        {
            if (entity->StateMachine->get_State() != 19)
            {
                this->cameraOffsetTimer += Engine::get_DeltaTime();
                if (this->cameraOffsetTimer >= 0.5f)
                {
                    this->cameraOffsetTimer = 0.f;
                    this->level->CameraOffset->Y = -12.8f;
                }
            }
            else
            {
                this->cameraOffsetTimer = 0.f;
            }
        }
        else if (entity->StateMachine->get_State() == 19)
        {
            this->cameraOffsetTimer += Engine::get_DeltaTime();
            if (this->cameraOffsetTimer >= 0.1f)
            {
                this->cameraOffsetTimer = 0.f;
                this->level->CameraOffset->Y = -38.4f;
            }
        }
        else
        {
            this->cameraOffsetTimer = 0.f;
        }
        this->cameraOffsetMarker = this->level->Camera->Y;
    }
    else
    {
        this->level->Session->Audio->Music->Layer(1, 1.f);
        this->level->Session->Audio->Music->Layer(2, 0.f);
        this->level->Session->Audio->Apply(false);
    }
    this->UpdateBlockFill();
}

void StarJumpController::InitBlockFill()
{
    for (int32_t i = 0; i < this->rays->get_Length(); i++)
    {
        this->rays[i].Reset();
        this->rays[i].Percent = Calc::NextFloat(Calc::Random);
    }
}

void StarJumpController::UpdateBlockFill()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(-1.6707964f, 1.f);
    Microsoft::Xna::Framework::Vector2 value(-vector.Y, vector.X);
    int32_t num = 0;
    for (int32_t i = 0; i < this->rays->get_Length(); i++)
    {
        if (this->rays[i].Percent >= 1.f)
        {
            this->rays[i].Reset();
        }
        System::ArrayPtr<StarJumpController::Ray> array = this->rays;
        int32_t num2 = i;
        array[num2].Percent = array[num2].Percent + Engine::get_DeltaTime() / this->rays[i].Duration;
        System::ArrayPtr<StarJumpController::Ray> array2 = this->rays;
        int32_t num3 = i;
        array2[num3].Y = array2[num3].Y + 8.f * Engine::get_DeltaTime();
        float percent = this->rays[i].Percent;
        float num4 = this->mod(this->rays[i].X - level->Camera->X * 0.9f, 320.f);
        float num5 = -200.f + this->mod(this->rays[i].Y - level->Camera->Y * 0.7f, 580.f);
        float width = this->rays[i].Width;
        float length = this->rays[i].Length;
        Microsoft::Xna::Framework::Vector2 value2((float)((int32_t)num4), (float)((int32_t)num5));
        Microsoft::Xna::Framework::Color color = this->rayColor * Ease::CubeInOut(Calc::YoYo(percent));
        Microsoft::Xna::Framework::Graphics::VertexPositionColor vertexPositionColor(Microsoft::Xna::Framework::Vector3(value2 + value * width + vector * length, 0.f), color);
        Microsoft::Xna::Framework::Graphics::VertexPositionColor vertexPositionColor2(Microsoft::Xna::Framework::Vector3(value2 - value * width, 0.f), color);
        Microsoft::Xna::Framework::Graphics::VertexPositionColor vertexPositionColor3(Microsoft::Xna::Framework::Vector3(value2 + value * width, 0.f), color);
        Microsoft::Xna::Framework::Graphics::VertexPositionColor vertexPositionColor4(Microsoft::Xna::Framework::Vector3(value2 - value * width - vector * length, 0.f), color);
        this->vertices[num++] = vertexPositionColor;
        this->vertices[num++] = vertexPositionColor2;
        this->vertices[num++] = vertexPositionColor3;
        this->vertices[num++] = vertexPositionColor2;
        this->vertices[num++] = vertexPositionColor3;
        this->vertices[num++] = vertexPositionColor4;
    }
    this->vertexCount = num;
}

void StarJumpController::BeforeRender()
{
    if (this->BlockFill == nullptr)
    {
        this->BlockFill = VirtualContent::CreateRenderTarget(u"block-fill", 320, 180, false, true, 0);
    }
    if (this->vertexCount > 0)
    {
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->BlockFill));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_Black(), Microsoft::Xna::Framework::Color::get_LightSkyBlue(), 0.3f));
        GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Matrix::get_Identity(), this->vertices, this->vertexCount, nullptr, nullptr);
    }
}

void StarJumpController::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Entity::Removed(scene);
}

void StarJumpController::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    this->Dispose();
    Monocle::Entity::SceneEnd(scene);
}

void StarJumpController::Dispose()
{
    if (this->BlockFill != nullptr)
    {
        this->BlockFill->Dispose();
    }
    this->BlockFill.reset();
}

float StarJumpController::mod(float x, float m)
{
    return System::Math::Modulus((System::Math::Modulus(x,m) + m),m);
}

StarJumpController::~StarJumpController()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StarJumpController::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::StarJumpController::BlockFill", this->BlockFill);
    result.Add("Celeste::StarJumpController::level", this->level);
    result.Add("Celeste::StarJumpController::random", this->random);
    result.Add("Celeste::StarJumpController::vertices", this->vertices);
    result.Add("Celeste::StarJumpController::rayColor", this->rayColor);
    result.Add("Celeste::StarJumpController::rays", this->rays);
}
#endif

} // namespace Celeste
