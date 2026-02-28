#include "Maddy3D.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/collections/list.h>
#include <functional>

#include "MTN.h"
#include "MountainRenderer.h"
#include "MountainModel.h"
#include "MountainCamera.h"
#include "Monocle/Wiggler.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Billboard.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3502720493u, ::Celeste::Maddy3D, ThisTypeBaseTypesInfo);

void Maddy3D::_anonymous_method_0(System::SharedPtr<Maddy3D> self)
{
    if (this->Disabled)
    {
        this->Image->Color = Microsoft::Xna::Framework::Color::get_Transparent();
        return;
    }
    this->Image->Position = this->Position + (float)this->hideDown * Microsoft::Xna::Framework::Vector3::get_Up() * (1.f - Ease::CubeOut(this->alpha)) * 0.25f;
    this->Image->Scale = this->Scale + Microsoft::Xna::Framework::Vector2::get_One() * this->Wiggler->get_Value() * this->Scale * 0.2f;
    this->Image->Scale *= (this->Renderer->Model->Camera.Position - this->Position).Length() / 20.f;
    this->Image->Color = Microsoft::Xna::Framework::Color::get_White() * this->alpha;
}

Maddy3D::Maddy3D(System::SharedPtr<MountainRenderer> renderer) : Scale(Microsoft::Xna::Framework::Vector2::get_One())
    , Show(true), Disabled(false), frame(0), frameSpeed(0), alpha(1.f), hideDown(0), running(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Renderer = renderer;
    Monocle::Entity::Add(this->Image = System::MakeObject<Billboard>(nullptr, Microsoft::Xna::Framework::Vector3::get_Zero(), nullptr, nullptr, nullptr));
    this->Image->BeforeRender = std::bind(&Maddy3D::_anonymous_method_0, this, System::MakeSharedPtr(this));
    Monocle::Entity::Add(this->Wiggler = Monocle::Wiggler::Create(0.5f, 3.f, static_cast<System::Action<float>>(nullptr), false, false));
    this->Running(renderer->get_Area() < 7);
}

void Maddy3D::Running(bool backpack /* = true*/)
{
    this->running = true;
    this->Show = true;
    this->hideDown = -1;
    this->SetRunAnim();
    this->frameSpeed = 8.f;
    this->frame = 0.f;
    this->Image->Size = Microsoft::Xna::Framework::Vector2((float)this->frames->idx_get(0)->get_ClipRect().Width, (float)this->frames->idx_get(0)->get_ClipRect().Height) / (float)this->frames->idx_get(0)->get_ClipRect().Width;
}

void Maddy3D::Falling()
{
    this->running = false;
    this->Show = true;
    this->hideDown = -1;
    this->frames = MTN::Mountain->GetAtlasSubtextures(u"marker/Fall");
    this->frameSpeed = 2.f;
    this->frame = 0.f;
    this->Image->Size = Microsoft::Xna::Framework::Vector2((float)this->frames->idx_get(0)->get_ClipRect().Width, (float)this->frames->idx_get(0)->get_ClipRect().Height) / (float)this->frames->idx_get(0)->get_ClipRect().Width;
}

void Maddy3D::Hide(bool down /* = true*/)
{
    this->running = false;
    this->Show = false;
    this->hideDown = (down ? -1 : 1);
}

void Maddy3D::SetRunAnim()
{
    if (this->Renderer->get_Area() < 7)
    {
        this->frames = MTN::Mountain->GetAtlasSubtextures(u"marker/runBackpack");
        return;
    }
    this->frames = MTN::Mountain->GetAtlasSubtextures(u"marker/runNoBackpack");
}

void Maddy3D::Update()
{
    Monocle::Entity::Update();
    if (this->running)
    {
        this->SetRunAnim();
    }
    if (this->frames != nullptr && this->frames->get_Count() > 0)
    {
        this->frame += Engine::get_DeltaTime() * this->frameSpeed;
        if (this->frame >= (float)this->frames->get_Count())
        {
            this->frame -= (float)this->frames->get_Count();
        }
        this->Image->Texture = this->frames->idx_get((int32_t)this->frame);
    }
    this->alpha = Calc::Approach(this->alpha, (float)(this->Show ? 1 : 0), Engine::get_DeltaTime() * 4.f);
}

Maddy3D::~Maddy3D()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Maddy3D::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Maddy3D::Renderer", this->Renderer);
    result.Add("Celeste::Maddy3D::Image", this->Image);
    result.Add("Celeste::Maddy3D::Wiggler", this->Wiggler);
    result.Add("Celeste::Maddy3D::Scale", this->Scale);
    result.Add("Celeste::Maddy3D::Position", this->Position);
    result.Add("Celeste::Maddy3D::frames", this->frames);
}
#endif

} // namespace Celeste
