#include "SpeedRing.h"

#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Tracker.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "GameplayBuffers.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3686408846u, ::Celeste::SpeedRing, ThisTypeBaseTypesInfo);

System::SharedPtr<SpeedRing> SpeedRing::Init(Microsoft::Xna::Framework::Vector2 position, float angle, Microsoft::Xna::Framework::Color color)
{
    this->Position = position;
    this->angle = angle;
    this->color = color;
    this->lerp = 0.f;
    this->normal = Calc::AngleToVector(angle, 1.f);
    return System::MakeSharedPtr(this);
}

void SpeedRing::Update()
{
    this->lerp += 3.f * Engine::get_DeltaTime();
    this->Position += this->normal * 10.f * Engine::get_DeltaTime();
    if (this->lerp >= 1.f)
    {
        Monocle::Entity::RemoveSelf();
    }
}

void SpeedRing::Render()
{
    Microsoft::Xna::Framework::Color color = this->color * Microsoft::Xna::Framework::MathHelper::Lerp(0.6f, 0.f, this->lerp);
    if (color.get_A() > 0)
    {
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::SpeedRings)), this->Position + Microsoft::Xna::Framework::Vector2(-32.f, -32.f), System::Nullable<Microsoft::Xna::Framework::Rectangle>(Microsoft::Xna::Framework::Rectangle(this->index % 4 * 64, this->index / 4 * 64, 64, 64)), color);
    }
}

void SpeedRing::DrawRing(Microsoft::Xna::Framework::Vector2 position)
{
    float maxRadius = Microsoft::Xna::Framework::MathHelper::Lerp(4.f, 14.f, this->lerp);
    Microsoft::Xna::Framework::Vector2 value = this->GetVectorAtAngle(0.f, maxRadius);
    for (int32_t i = 1; i <= 8; i++)
    {
        float radians = (float)i * 0.3926991f;
        Microsoft::Xna::Framework::Vector2 vectorAtAngle = this->GetVectorAtAngle(radians, maxRadius);
        Draw::Line(position + value, position + vectorAtAngle, Microsoft::Xna::Framework::Color::get_White());
        Draw::Line(position - value, position - vectorAtAngle, Microsoft::Xna::Framework::Color::get_White());
        value = vectorAtAngle;
    }
}

Microsoft::Xna::Framework::Vector2 SpeedRing::GetVectorAtAngle(float radians, float maxRadius)
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::AngleToVector(radians, 1.f);
    float scaleFactor = Microsoft::Xna::Framework::MathHelper::Lerp(maxRadius, maxRadius * 0.5f, System::Math::Abs(Microsoft::Xna::Framework::Vector2::Dot(vector, this->normal)));
    return vector * scaleFactor;
}

void SpeedRing::DrawToBuffer(System::SharedPtr<Level> level)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> entities = level->get_Tracker()->GetEntities<System::SharedPtr<SpeedRing> >();
    int32_t num = 0;
    if (entities->get_Count() > 0)
    {
        Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(GameplayBuffers::SpeedRings));
        Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone);
        
        {
            auto entity_enumerator = (entities)->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                System::SharedPtr<SpeedRing> speedRing = System::ExplicitCast<Celeste::SpeedRing>(entity);
                speedRing->index = num;
                speedRing->DrawRing(Microsoft::Xna::Framework::Vector2((float)(num % 4 * 64 + 32), (float)(num / 4 * 64 + 32)));
                num++;
            }
        }
        Draw::get_SpriteBatch()->End();
    }
}

SpeedRing::SpeedRing() : index(0), angle(0), lerp(0)
{
}

SpeedRing::~SpeedRing()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SpeedRing::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SpeedRing::color", this->color);
    result.Add("Celeste::SpeedRing::normal", this->normal);
}
#endif

} // namespace Celeste
