#include "Water.h"

#include <system/scope_guard.h>
#include <system/multi_array.h>
#include <system/func.h>

#include "WaterInteraction.h"
#include "Tags.h"
#include "Solid.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Component.h"
#include "Monocle/Collider.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "GFX.h"
#include "GameplayRenderer.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "DisplacementRenderHook.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(22412414u, ::Celeste::Water::Ripple, ThisTypeBaseTypesInfo);

Water::Ripple::Ripple() : Position(0), Speed(0), Height(0), Percent(0), Duration(0)
{
}

RTTI_INFO_IMPL_HASH(2794914724u, ::Celeste::Water::Tension, ThisTypeBaseTypesInfo);

Water::Tension::Tension() : Position(0), Strength(0)
{
}

RTTI_INFO_IMPL_HASH(1777546556u, ::Celeste::Water::Ray, ThisTypeBaseTypesInfo);

Water::Ray::Ray(float maxWidth) : Position(0), Percent(0), Duration(0), Width(0), Length(0), MaxWidth(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->MaxWidth = maxWidth;
    this->Reset(Calc::NextFloat(Calc::Random));
}

void Water::Ray::Reset(float percent)
{
    this->Position = Calc::NextFloat(Calc::Random) * this->MaxWidth;
    this->Percent = percent;
    this->Duration = Calc::Range(Calc::Random, 2.f, 8.f);
    this->Width = (float)Calc::Range(Calc::Random, 2, 16);
    this->Length = Calc::Range(Calc::Random, 8.f, 128.f);
}

RTTI_INFO_IMPL_HASH(3792604255u, ::Celeste::Water::Surface, ThisTypeBaseTypesInfo);

const int32_t Water::Surface::Resolution = 4;
const float Water::Surface::RaysPerPixel = 0.2f;
const float Water::Surface::BaseHeight = 6.f;

Water::Surface::Surface(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Vector2 outwards, float width, float bodyHeight)
    : Width(0), BodyHeight(0)
    , Ripples(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Water::Ripple>>>())
    , Rays(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Water::Ray>>>())
    , Tensions(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Water::Tension>>>()), timer(0)
    , fillStartIndex(0), rayStartIndex(0), surfaceStartIndex(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    this->Outwards = outwards;
    this->Width = (int32_t)width;
    this->BodyHeight = (int32_t)bodyHeight;
    int32_t num = (int32_t)(width / 4.f);
    int32_t num2 = (int32_t)(width * 0.2f);
    this->Rays = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Water::Ray>>>();
    for (int32_t i = 0; i < num2; i++)
    {
        this->Rays->Add(System::MakeObject<Water::Ray>(width));
    }
    this->fillStartIndex = 0;
    this->rayStartIndex = num * 6;
    this->surfaceStartIndex = (num + num2) * 6;
    this->mesh = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColor>((num * 2 + num2) * 6);
    for (int32_t j = this->fillStartIndex; j < this->fillStartIndex + num * 6; j++)
    {
        this->mesh[j].Color = Water::FillColor;
    }
    for (int32_t k = this->rayStartIndex; k < this->rayStartIndex + num2 * 6; k++)
    {
        this->mesh[k].Color = Microsoft::Xna::Framework::Color::get_Transparent();
    }
    for (int32_t l = this->surfaceStartIndex; l < this->surfaceStartIndex + num * 6; l++)
    {
        this->mesh[l].Color = Water::SurfaceColor;
    }
}

float Water::Surface::GetPointAlong(Microsoft::Xna::Framework::Vector2 position)
{
    Microsoft::Xna::Framework::Vector2 value = Calc::Perpendicular(this->Outwards);
    Microsoft::Xna::Framework::Vector2 vector = this->Position + value * (float)(-(float)this->Width / 2);
    Microsoft::Xna::Framework::Vector2 lineB = this->Position + value * (float)(this->Width / 2);
    Microsoft::Xna::Framework::Vector2 value2 = Calc::ClosestPointOnLine(vector, lineB, position);
    return (vector - value2).Length();
}

System::SharedPtr<Water::Tension> Water::Surface::SetTension(Microsoft::Xna::Framework::Vector2 position, float strength)
{
    System::SharedPtr<Water::Tension> tension = System::MakeObject<Water::Tension>();
    tension->Position = this->GetPointAlong(position);
    tension->Strength = strength;
    this->Tensions->Add(tension);
    return tension;
}

void Water::Surface::RemoveTension(System::SharedPtr<Water::Tension> tension)
{
    this->Tensions->Remove(tension);
}

void Water::Surface::DoRipple(Microsoft::Xna::Framework::Vector2 position, float multiplier)
{
    float num = 80.f;
    float num2 = 3.f;
    float pointAlong = this->GetPointAlong(position);
    int32_t num3 = 2;
    if (this->Width < 200)
    {
        num2 *= Calc::ClampedMap((float)this->Width, 0.f, 200.f, 0.25f, 1.f);
        multiplier *= Calc::ClampedMap((float)this->Width, 0.f, 200.f, 0.5f, 1.f);
    }
    this->Ripples->Add([&]{ auto tmp_0 = System::MakeObject<Water::Ripple>(); tmp_0->Position = pointAlong; tmp_0->Speed = -num; tmp_0->Height = (float)num3 * multiplier; tmp_0->Percent = 0.f; tmp_0->Duration = num2; return tmp_0; }());
    this->Ripples->Add([&]{ auto tmp_1 = System::MakeObject<Water::Ripple>(); tmp_1->Position = pointAlong; tmp_1->Speed = num; tmp_1->Height = (float)num3 * multiplier; tmp_1->Percent = 0.f; tmp_1->Duration = num2; return tmp_1; }());
}

void Water::Surface::Update()
{
    this->timer += Engine::get_DeltaTime();
    Microsoft::Xna::Framework::Vector2 value = Calc::Perpendicular(this->Outwards);
    for (int32_t i = this->Ripples->get_Count() - 1; i >= 0; i--)
    {
        System::SharedPtr<Water::Ripple> ripple = this->Ripples->idx_get(i);
        if (ripple->Percent > 1.f)
        {
            this->Ripples->RemoveAt(i);
        }
        else
        {
            ripple->Position += ripple->Speed * Engine::get_DeltaTime();
            if (ripple->Position < 0.f || ripple->Position > (float)this->Width)
            {
                ripple->Speed = -ripple->Speed;
                ripple->Position = Calc::Clamp(ripple->Position, 0.f, (float)this->Width);
            }
            ripple->Percent += Engine::get_DeltaTime() / ripple->Duration;
        }
    }
    int32_t j = 0;
    int32_t num = this->fillStartIndex;
    int32_t num2 = this->surfaceStartIndex;
    while (j < this->Width)
    {
        int32_t num3 = j;
        float surfaceHeight = this->GetSurfaceHeight((float)num3);
        int32_t num4 = System::Math::Min(j + 4, this->Width);
        float surfaceHeight2 = this->GetSurfaceHeight((float)num4);
        this->mesh[num].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num3) + this->Outwards * surfaceHeight, 0.f);
        this->mesh[num + 1].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num4) + this->Outwards * surfaceHeight2, 0.f);
        this->mesh[num + 2].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num3), 0.f);
        this->mesh[num + 3].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num4) + this->Outwards * surfaceHeight2, 0.f);
        this->mesh[num + 4].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num4), 0.f);
        this->mesh[num + 5].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num3), 0.f);
        this->mesh[num2].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num3) + this->Outwards * (surfaceHeight + 1.f), 0.f);
        this->mesh[num2 + 1].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num4) + this->Outwards * (surfaceHeight2 + 1.f), 0.f);
        this->mesh[num2 + 2].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num3) + this->Outwards * surfaceHeight, 0.f);
        this->mesh[num2 + 3].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num4) + this->Outwards * (surfaceHeight2 + 1.f), 0.f);
        this->mesh[num2 + 4].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num4) + this->Outwards * surfaceHeight2, 0.f);
        this->mesh[num2 + 5].Position = Microsoft::Xna::Framework::Vector3(this->Position + value * (float)(-(float)this->Width / 2 + num3) + this->Outwards * surfaceHeight, 0.f);
        j += 4;
        num += 6;
        num2 += 6;
    }
    Microsoft::Xna::Framework::Vector2 value2 = this->Position + value * ((float)(-(float)this->Width) / 2.f);
    int32_t num5 = this->rayStartIndex;
    
    {
        auto ray_enumerator = (this->Rays)->GetEnumerator();
        while (ray_enumerator->MoveNext())
        {
            auto&& ray = ray_enumerator->get_Current();
            
            if (ray->Percent > 1.f)
            {
                ray->Reset(0.f);
            }
            ray->Percent += Engine::get_DeltaTime() / ray->Duration;
            float scale = 1.f;
            if (ray->Percent < 0.1f)
            {
                scale = Calc::ClampedMap(ray->Percent, 0.f, 0.1f, 0.f, 1.f);
            }
            else if (ray->Percent > 0.9f)
            {
                scale = Calc::ClampedMap(ray->Percent, 0.9f, 1.f, 1.f, 0.f);
            }
            float num6 = System::Math::Max(0.f, ray->Position - ray->Width / 2.f);
            float num7 = System::Math::Min((float)this->Width, ray->Position + ray->Width / 2.f);
            float scaleFactor = System::Math::Min((float)this->BodyHeight, 0.7f * ray->Length);
            float num8 = 0.3f * ray->Length;
            Microsoft::Xna::Framework::Vector2 value3 = value2 + value * num6 + this->Outwards * this->GetSurfaceHeight(num6);
            Microsoft::Xna::Framework::Vector2 value4 = value2 + value * num7 + this->Outwards * this->GetSurfaceHeight(num7);
            Microsoft::Xna::Framework::Vector2 value5 = value2 + value * (num7 - num8) - this->Outwards * scaleFactor;
            Microsoft::Xna::Framework::Vector2 value6 = value2 + value * (num6 - num8) - this->Outwards * scaleFactor;
            this->mesh[num5].Position = Microsoft::Xna::Framework::Vector3(value3, 0.f);
            this->mesh[num5].Color = Water::RayTopColor * scale;
            this->mesh[num5 + 1].Position = Microsoft::Xna::Framework::Vector3(value4, 0.f);
            this->mesh[num5 + 1].Color = Water::RayTopColor * scale;
            this->mesh[num5 + 2].Position = Microsoft::Xna::Framework::Vector3(value6, 0.f);
            this->mesh[num5 + 3].Position = Microsoft::Xna::Framework::Vector3(value4, 0.f);
            this->mesh[num5 + 3].Color = Water::RayTopColor * scale;
            this->mesh[num5 + 4].Position = Microsoft::Xna::Framework::Vector3(value5, 0.f);
            this->mesh[num5 + 5].Position = Microsoft::Xna::Framework::Vector3(value6, 0.f);
            num5 += 6;
        }
    }
}

float Water::Surface::GetSurfaceHeight(Microsoft::Xna::Framework::Vector2 position)
{
    return this->GetSurfaceHeight(this->GetPointAlong(position));
}

float Water::Surface::GetSurfaceHeight(float position)
{
    if (position < 0.f || position > (float)this->Width)
    {
        return 0.f;
    }
    float num = 0.f;
    
    {
        auto ripple_enumerator = (this->Ripples)->GetEnumerator();
        while (ripple_enumerator->MoveNext())
        {
            auto&& ripple = ripple_enumerator->get_Current();
            
            float num2 = System::Math::Abs(ripple->Position - position);
            float num3;
            if (num2 < 12.f)
            {
                num3 = Calc::ClampedMap(num2, 0.f, 16.f, 1.f, -0.75f);
            }
            else
            {
                num3 = Calc::ClampedMap(num2, 16.f, 32.f, -0.75f, 0.f);
            }
            num += num3 * ripple->Height * Ease::CubeIn(1.f - ripple->Percent);
        }
    }
    num = Calc::Clamp(num, -4.f, 4.f);
    
    {
        auto tension_enumerator = (this->Tensions)->GetEnumerator();
        while (tension_enumerator->MoveNext())
        {
            auto&& tension = tension_enumerator->get_Current();
            
            float t = Calc::ClampedMap(System::Math::Abs(tension->Position - position), 0.f, 24.f, 1.f, 0.f);
            num += Ease::CubeOut(t) * tension->Strength * 12.f;
        }
    }
    float val = position / (float)this->Width;
    num *= Calc::ClampedMap(val, 0.f, 0.1f, 0.5f, 1.f);
    num *= Calc::ClampedMap(val, 0.9f, 1.f, 1.f, 0.5f);
    num += (float)System::Math::Sin((double)(this->timer + position * 0.1f));
    num += 6.f;
    return num;
}

void Water::Surface::Render(System::SharedPtr<Monocle::Camera> camera)
{
    GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(camera->get_Matrix(), this->mesh, this->mesh->get_Length(), nullptr, nullptr);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Water::Surface::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Water::Surface::Outwards", this->Outwards);
    result.Add("Celeste::Water::Surface::Position", this->Position);
    result.Add("Celeste::Water::Surface::Ripples", this->Ripples);
    result.Add("Celeste::Water::Surface::Rays", this->Rays);
    result.Add("Celeste::Water::Surface::Tensions", this->Tensions);
    result.Add("Celeste::Water::Surface::mesh", this->mesh);
}
#endif


RTTI_INFO_IMPL_HASH(3464213870u, ::Celeste::Water, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> Water::P_Splash;
Microsoft::Xna::Framework::Color Water::FillColor = Microsoft::Xna::Framework::Color::get_LightSkyBlue() * 0.3f;
Microsoft::Xna::Framework::Color Water::SurfaceColor = Microsoft::Xna::Framework::Color::get_LightSkyBlue() * 0.8f;
Microsoft::Xna::Framework::Color Water::RayTopColor = Microsoft::Xna::Framework::Color::get_LightSkyBlue() * 0.6f;
Microsoft::Xna::Framework::Vector2 Water::RayAngle;

Water::__StaticConstructor__ Water::s_constructor__;

Water::Water(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Water(data->Position + offset, true, data->Bool(u"hasBottom", false), (float)data->Width, (float)data->Height)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

Water::Water(Microsoft::Xna::Framework::Vector2 position, bool topSurface, bool bottomSurface, float width, float height)
    : Surfaces(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Water::Surface>>>())
    , contains(System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<WaterInteraction>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Depth(-9999);
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(width, height, 0.f, 0.f));
    this->grid = System::MakeArray<std::vector<bool>>((int32_t)(width / 8.f));
    RESIZE_MARRAY_INIT(i1, this->grid->data(), (int32_t)(height / 8.f), false)
    RESIZE_MARRAY_END()
    
    this->fill = Microsoft::Xna::Framework::Rectangle(0, 0, (int32_t)width, (int32_t)height);
    int32_t num = 8;
    if (topSurface)
    {
        this->TopSurface = System::MakeObject<Water::Surface>(this->Position + Microsoft::Xna::Framework::Vector2(width / 2.f, (float)num), Microsoft::Xna::Framework::Vector2(0.f, -1.f), width, height);
        this->Surfaces->Add(this->TopSurface);
        this->fill.Y = this->fill.Y + num;
        this->fill.Height = this->fill.Height - num;
    }
    if (bottomSurface)
    {
        this->BottomSurface = System::MakeObject<Water::Surface>(this->Position + Microsoft::Xna::Framework::Vector2(width / 2.f, height - (float)num), Microsoft::Xna::Framework::Vector2(0.f, 1.f), width, height);
        this->Surfaces->Add(this->BottomSurface);
        this->fill.Height = this->fill.Height - num;
    }
    Monocle::Entity::Add(System::MakeObject<DisplacementRenderHook>(static_cast<System::Action<>>(System::Delegate<void()>(&Water::RenderDisplacement, this))));
}

void Water::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    int32_t i = 0;
    int32_t length = this->grid->GetLength(0);
    while (i < length)
    {
        int32_t j = 0;
        int32_t length2 = this->grid->GetLength(1);
        while (j < length2)
        {
            this->grid[i][j] = !Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)Monocle::Entity::get_X() + i * 8, (int32_t)Monocle::Entity::get_Y() + j * 8, 8, 8));
            j++;
        }
        i++;
    }
}

void Water::Update()
{
    Monocle::Entity::Update();
    
    {
        auto surface_enumerator = (this->Surfaces)->GetEnumerator();
        while (surface_enumerator->MoveNext())
        {
            auto&& surface = surface_enumerator->get_Current();
            
            surface->Update();
        }
    }
    
    {
        auto component_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetComponents<System::SharedPtr<WaterInteraction> >())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<WaterInteraction> waterInteraction = System::ExplicitCast<Celeste::WaterInteraction>(component);
            System::SharedPtr<Entity> entity = waterInteraction->get_Entity();
            bool flag = this->contains->Contains(waterInteraction);
            bool flag2 = Monocle::Entity::CollideCheck(entity);
            if (flag != flag2)
            {
                if (entity->get_Center().Y <= Monocle::Entity::get_Center().Y && this->TopSurface != nullptr)
                {
                    this->TopSurface->DoRipple(entity->get_Center(), 1.f);
                }
                else if (entity->get_Center().Y > Monocle::Entity::get_Center().Y && this->BottomSurface != nullptr)
                {
                    this->BottomSurface->DoRipple(entity->get_Center(), 1.f);
                }
                bool flag3 = waterInteraction->IsDashing();
                int32_t num = (entity->get_Center().Y < Monocle::Entity::get_Center().Y && !Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Microsoft::Xna::Framework::Rectangle((int32_t)entity->get_Center().X - 4, (int32_t)entity->get_Center().Y, 8, 16))) ? 1 : 0;
                if (flag)
                {
                    if (flag3)
                    {
                        Audio::Play(u"event:/char/madeline/water_dash_out", entity->get_Center(), u"deep", (float)num);
                    }
                    else
                    {
                        Audio::Play(u"event:/char/madeline/water_out", entity->get_Center(), u"deep", (float)num);
                    }
                    waterInteraction->DrippingTimer = 2.f;
                }
                else
                {
                    if (flag3 && num == 1)
                    {
                        Audio::Play(u"event:/char/madeline/water_dash_in", entity->get_Center(), u"deep", (float)num);
                    }
                    else
                    {
                        Audio::Play(u"event:/char/madeline/water_in", entity->get_Center(), u"deep", (float)num);
                    }
                    waterInteraction->DrippingTimer = 0.f;
                }
                if (flag)
                {
                    this->contains->Remove(waterInteraction);
                }
                else
                {
                    this->contains->TryAdd(waterInteraction);
                }
            }
            if (this->BottomSurface != nullptr && System::ObjectExt::Is<Player>(entity))
            {
                if (flag2 && entity->get_Y() > Monocle::Entity::get_Bottom() - 8.f)
                {
                    if (this->playerBottomTension == nullptr)
                    {
                        this->playerBottomTension = this->BottomSurface->SetTension(entity->Position, 0.f);
                    }
                    this->playerBottomTension->Position = this->BottomSurface->GetPointAlong(entity->Position);
                    this->playerBottomTension->Strength = Calc::ClampedMap(entity->get_Y(), Monocle::Entity::get_Bottom() - 8.f, Monocle::Entity::get_Bottom() + 4.f, 0.f, 1.f);
                }
                else if (this->playerBottomTension != nullptr)
                {
                    this->BottomSurface->RemoveTension(this->playerBottomTension);
                    this->playerBottomTension.reset();
                }
            }
        }
    }
}

void Water::RenderDisplacement()
{
    Microsoft::Xna::Framework::Color color(0.5f, 0.5f, 0.25f, 1.f);
    int32_t i = 0;
    int32_t length = this->grid->GetLength(0);
    int32_t length2 = this->grid->GetLength(1);
    while (i < length)
    {
        if (length2 > 0 && this->grid[i][0])
        {
            Draw::Rect(Monocle::Entity::get_X() + (float)(i * 8), Monocle::Entity::get_Y() + 3.f, 8.f, 5.f, color);
        }
        for (int32_t j = 1; j < length2; j++)
        {
            if (this->grid[i][j])
            {
                int32_t num = 1;
                while (j + num < length2 && this->grid[i][j + num])
                {
                    num++;
                }
                Draw::Rect(Monocle::Entity::get_X() + (float)(i * 8), Monocle::Entity::get_Y() + (float)(j * 8), 8.f, (float)(num * 8), color);
                j += num - 1;
            }
        }
        i++;
    }
}

void Water::Render()
{
    Draw::Rect(Monocle::Entity::get_X() + (float)this->fill.X, Monocle::Entity::get_Y() + (float)this->fill.Y, (float)this->fill.Width, (float)this->fill.Height, Water::FillColor);
    GameplayRenderer::End();
    
    {
        auto surface_enumerator = (this->Surfaces)->GetEnumerator();
        while (surface_enumerator->MoveNext())
        {
            auto&& surface = surface_enumerator->get_Current();
            
            surface->Render((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera);
        }
    }
    GameplayRenderer::Begin();
}

Water::__StaticConstructor__::__StaticConstructor__()
{
    RayAngle = Calc::SafeNormalize(Microsoft::Xna::Framework::Vector2(-4.f, 8.f));
}

Water::~Water()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Water::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Water::TopSurface", this->TopSurface);
    result.Add("Celeste::Water::BottomSurface", this->BottomSurface);
    result.Add("Celeste::Water::Surfaces", this->Surfaces);
    result.Add("Celeste::Water::fill", this->fill);
    result.Add("Celeste::Water::grid", this->grid);
    result.Add("Celeste::Water::playerBottomTension", this->playerBottomTension);
    result.Add("Celeste::Water::contains", this->contains);
}
#endif

} // namespace Celeste
