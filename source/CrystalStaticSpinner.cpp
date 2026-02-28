#include "CrystalStaticSpinner.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/func.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/ienumerable.h>
#include <system/collections/dictionary.h>
#include <system/action.h>

#include "Tags.h"
#include "StaticMover.h"
#include "SolidTiles.h"
#include "Solid.h"
#include "Session.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/ComponentList.h"
#include "Monocle/ColliderList.h"
#include "Monocle/Collider.h"
#include "Monocle/Circle.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "LedgeBlocker.h"
#include "HoldableCollider.h"
#include "Holdable.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "CrystalDebris.h"
#include "CrystalColor.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(57037780u, ::Celeste::CrystalStaticSpinner::CoreModeListener, ThisTypeBaseTypesInfo);

CrystalStaticSpinner::CoreModeListener::CoreModeListener(System::SharedPtr<CrystalStaticSpinner> parent)
    : Component(true, false)
{
    this->Parent = parent;
}

void CrystalStaticSpinner::CoreModeListener::Update()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Component::get_Scene());
    if ((this->Parent->color == Celeste::CrystalColor::Blue && static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Hot) || (this->Parent->color == Celeste::CrystalColor::Red && static_cast<Session::CoreModes>(level->CoreMode) == Celeste::Session::CoreModes::Cold))
    {
        if (this->Parent->color == Celeste::CrystalColor::Blue)
        {
            this->Parent->color = Celeste::CrystalColor::Red;
        }
        else
        {
            this->Parent->color = Celeste::CrystalColor::Blue;
        }
        this->Parent->ClearSprites();
        this->Parent->CreateSprites();
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CrystalStaticSpinner::CoreModeListener::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::CrystalStaticSpinner::CoreModeListener::Parent", this->Parent);
}
#endif

RTTI_INFO_IMPL_HASH(3600391690u, ::Celeste::CrystalStaticSpinner::Border, ThisTypeBaseTypesInfo);

CrystalStaticSpinner::Border::Border(System::SharedPtr<Monocle::Entity> parent, System::SharedPtr<Monocle::Entity> filler)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->drawing = System::MakeArray<System::SharedPtr<Monocle::Entity>>(2);
    
    this->drawing[0] = parent;
    this->drawing[1] = filler;
    Monocle::Entity::set_Depth(parent->get_Depth() + 2);
}

void CrystalStaticSpinner::Border::Render()
{
    if (!this->drawing[0]->Visible)
    {
        return;
    }
    this->DrawBorder(this->drawing[0]);
    this->DrawBorder(this->drawing[1]);
}

void CrystalStaticSpinner::Border::DrawBorder(System::SharedPtr<Monocle::Entity> entity)
{
    if (entity == nullptr)
    {
        return;
    }
    
    {
        auto component_enumerator = (entity->get_Components())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<Image> image = System::AsCast<Monocle::Image>(component);
            if (image != nullptr)
            {
                Microsoft::Xna::Framework::Color color = image->Color;
                Microsoft::Xna::Framework::Vector2 position = image->Position;
                image->Color = Microsoft::Xna::Framework::Color::get_Black();
                image->Position = position + Microsoft::Xna::Framework::Vector2(0.f, -1.f);
                image->Render();
                image->Position = position + Microsoft::Xna::Framework::Vector2(0.f, 1.f);
                image->Render();
                image->Position = position + Microsoft::Xna::Framework::Vector2(-1.f, 0.f);
                image->Render();
                image->Position = position + Microsoft::Xna::Framework::Vector2(1.f, 0.f);
                image->Render();
                image->Color = color;
                image->Position = position;
            }
        }
    }
}

CrystalStaticSpinner::Border::~Border()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CrystalStaticSpinner::Border::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::CrystalStaticSpinner::Border::drawing", this->drawing);
}
#endif


RTTI_INFO_IMPL_HASH(55880478u, ::Celeste::CrystalStaticSpinner, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> CrystalStaticSpinner::P_Move;
const float CrystalStaticSpinner::ParticleInterval = 0.02f;
System::SharedPtr<System::Collections::Generic::Dictionary<CrystalColor, System::String>> CrystalStaticSpinner::fgTextureLookup;
System::SharedPtr<System::Collections::Generic::Dictionary<CrystalColor, System::String>> CrystalStaticSpinner::bgTextureLookup;

CrystalStaticSpinner::__StaticConstructor__ CrystalStaticSpinner::s_constructor__;

CrystalStaticSpinner::CrystalStaticSpinner(Microsoft::Xna::Framework::Vector2 position, bool attachToSolid, CrystalColor color)
    : Entity(position), AttachToSolid(false), expanded(false), randomSeed(0), color(((Celeste::CrystalColor)0))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->offset = Calc::NextFloat(Calc::Random);
    
    this->color = color;
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Collider(System::MakeObject<ColliderList>(System::MakeArray<System::SharedPtr<Monocle::Collider>>({System::MakeObject<Circle>(6.f, 0.f, 0.f), System::MakeObject<Hitbox>(16.f, 4.f, -8.f, -3.f)})));
    this->Visible = false;
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&CrystalStaticSpinner::OnPlayer, this)), nullptr, nullptr));
    Monocle::Entity::Add(System::MakeObject<HoldableCollider>(static_cast<System::Action<System::SharedPtr<Holdable>>>(System::Delegate<void(System::SharedPtr<Holdable>)>(&CrystalStaticSpinner::OnHoldable, this)), nullptr));
    Monocle::Entity::Add(System::MakeObject<LedgeBlocker>(static_cast<System::Func<System::SharedPtr<Player>, bool>>(nullptr)));
    Monocle::Entity::set_Depth(-8500);
    this->AttachToSolid = attachToSolid;
    if (attachToSolid)
    {
        Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<StaticMover>(); tmp_0->OnShake = System::Delegate<void(Microsoft::Xna::Framework::Vector2)>(&CrystalStaticSpinner::OnShake, this); tmp_0->SolidChecker = System::Delegate<bool(System::SharedPtr<Solid>)>(&CrystalStaticSpinner::IsRiding, this); tmp_0->OnDestroy = System::Delegate<void()>(static_cast<void(CrystalStaticSpinner::*)()>(&CrystalStaticSpinner::RemoveSelf), this); return tmp_0; }());
    }
    this->randomSeed = Calc::Random->Next();
}

CrystalStaticSpinner::CrystalStaticSpinner(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, CrystalColor color)
    : CrystalStaticSpinner(data->Position + offset, data->Bool(u"attachToSolid", false), color)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void CrystalStaticSpinner::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    if ((System::AsCast<Celeste::Level>(scene))->Session->Area->ID == 9)
    {
        Monocle::Entity::Add(System::MakeObject<CrystalStaticSpinner::CoreModeListener>(System::MakeSharedPtr(this)));
        if (static_cast<Session::CoreModes>((System::AsCast<Celeste::Level>(scene))->CoreMode) == Celeste::Session::CoreModes::Cold)
        {
            this->color = Celeste::CrystalColor::Blue;
        }
        else
        {
            this->color = Celeste::CrystalColor::Red;
        }
    }
    if (this->InView())
    {
        this->CreateSprites();
    }
}

void CrystalStaticSpinner::ForceInstantiate()
{
    this->CreateSprites();
    this->Visible = true;
}

void CrystalStaticSpinner::Update()
{
    if (!this->Visible)
    {
        this->Collidable = false;
        if (this->InView())
        {
            this->Visible = true;
            if (!this->expanded)
            {
                this->CreateSprites();
            }
            if (this->color == Celeste::CrystalColor::Rainbow)
            {
                this->UpdateHue();
            }
        }
    }
    else
    {
        Monocle::Entity::Update();
        if (this->color == Celeste::CrystalColor::Rainbow && Monocle::Entity::get_Scene()->OnInterval(0.08f, this->offset))
        {
            this->UpdateHue();
        }
        if (Monocle::Entity::get_Scene()->OnInterval(0.25f, this->offset) && !this->InView())
        {
            this->Visible = false;
        }
        if (Monocle::Entity::get_Scene()->OnInterval(0.05f, this->offset))
        {
            System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
            if (entity != nullptr)
            {
                this->Collidable = (System::Math::Abs(entity->get_X() - Monocle::Entity::get_X()) < 128.f && System::Math::Abs(entity->get_Y() - Monocle::Entity::get_Y()) < 128.f);
            }
        }
    }
    if (this->filler != nullptr)
    {
        this->filler->Position = this->Position;
    }
}

void CrystalStaticSpinner::UpdateHue()
{
    
    {
        auto component_enumerator = (Monocle::Entity::get_Components())->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<Image> image = System::AsCast<Monocle::Image>(component);
            if (image != nullptr)
            {
                image->Color = this->GetHue(this->Position + image->Position);
            }
        }
    }
    if (this->filler != nullptr)
    {
        auto component2_enumerator = (this->filler->get_Components())->GetEnumerator();
        while (component2_enumerator->MoveNext())
        {
            auto&& component2 = component2_enumerator->get_Current();
            
            System::SharedPtr<Image> image2 = System::AsCast<Monocle::Image>(component2);
            if (image2 != nullptr)
            {
                image2->Color = this->GetHue(this->Position + image2->Position);
            }
        }
    }
}

bool CrystalStaticSpinner::InView()
{
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    return Monocle::Entity::get_X() > camera->get_X() - 16.f && Monocle::Entity::get_Y() > camera->get_Y() - 16.f && Monocle::Entity::get_X() < camera->get_X() + 320.f + 16.f && Monocle::Entity::get_Y() < camera->get_Y() + 180.f + 16.f;
}

void CrystalStaticSpinner::CreateSprites()
{
    if (!this->expanded)
    {
        Calc::PushRandom(this->randomSeed);
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(CrystalStaticSpinner::fgTextureLookup->idx_get(this->color));
        System::SharedPtr<MTexture> mtexture = Calc::Choose(Calc::Random, atlasSubtextures);
        Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White();
        if (this->color == Celeste::CrystalColor::Rainbow)
        {
            color = this->GetHue(this->Position);
        }
        if (!this->SolidCheck(Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_X() - 4.f, Monocle::Entity::get_Y() - 4.f)))
        {
            Monocle::Entity::Add(System::MakeObject<Image>(mtexture->GetSubtexture(0, 0, 14, 14, nullptr))->SetOrigin(12.f, 12.f)->SetColor(color));
        }
        if (!this->SolidCheck(Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_X() + 4.f, Monocle::Entity::get_Y() - 4.f)))
        {
            Monocle::Entity::Add(System::MakeObject<Image>(mtexture->GetSubtexture(10, 0, 14, 14, nullptr))->SetOrigin(2.f, 12.f)->SetColor(color));
        }
        if (!this->SolidCheck(Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_X() + 4.f, Monocle::Entity::get_Y() + 4.f)))
        {
            Monocle::Entity::Add(System::MakeObject<Image>(mtexture->GetSubtexture(10, 10, 14, 14, nullptr))->SetOrigin(2.f, 2.f)->SetColor(color));
        }
        if (!this->SolidCheck(Microsoft::Xna::Framework::Vector2(Monocle::Entity::get_X() - 4.f, Monocle::Entity::get_Y() + 4.f)))
        {
            Monocle::Entity::Add(System::MakeObject<Image>(mtexture->GetSubtexture(0, 10, 14, 14, nullptr))->SetOrigin(12.f, 2.f)->SetColor(color));
        }
        
        {
            auto entity_enumerator = (Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<CrystalStaticSpinner> >())->GetEnumerator();
            while (entity_enumerator->MoveNext())
            {
                auto&& entity = entity_enumerator->get_Current();
                
                System::SharedPtr<CrystalStaticSpinner> crystalStaticSpinner = System::ExplicitCast<Celeste::CrystalStaticSpinner>(entity);
                if (crystalStaticSpinner != this && crystalStaticSpinner->AttachToSolid == this->AttachToSolid && crystalStaticSpinner->get_X() >= Monocle::Entity::get_X() && (crystalStaticSpinner->Position - this->Position).Length() < 24.f)
                {
                    this->AddSprite((this->Position + crystalStaticSpinner->Position) / 2.f - this->Position);
                }
            }
        }
        Monocle::Entity::get_Scene()->Add(this->border = System::MakeObject<CrystalStaticSpinner::Border>(System::MakeSharedPtr(this), this->filler));
        this->expanded = true;
        Calc::PopRandom();
    }
}

void CrystalStaticSpinner::AddSprite(Microsoft::Xna::Framework::Vector2 offset)
{
    if (this->filler == nullptr)
    {
        Monocle::Entity::get_Scene()->Add(this->filler = System::MakeObject<Entity>(this->Position));
        this->filler->set_Depth(Monocle::Entity::get_Depth() + 1);
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(CrystalStaticSpinner::bgTextureLookup->idx_get(this->color));
    System::SharedPtr<Image> image = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures));
    image->Position = offset;
    image->Rotation = (float)Calc::Choose(Calc::Random, 0, 1, 2, 3) * 1.5707964f;
    image->CenterOrigin();
    if (this->color == Celeste::CrystalColor::Rainbow)
    {
        image->Color = this->GetHue(this->Position + offset);
    }
    this->filler->Add(image);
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
bool CrystalStaticSpinner::SolidCheck(Microsoft::Xna::Framework::Vector2 position)
{
    if (this->AttachToSolid)
    {
        return false;
    }
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Solid>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Solid>>::Enumerator>(Monocle::Entity::get_Scene()->CollideAll<System::SharedPtr<Solid> >(position)->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (System::ObjectExt::Is<SolidTiles>(enumerator->get_Current()))
                {
                    return true;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return false;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void CrystalStaticSpinner::ClearSprites()
{
    if (this->filler != nullptr)
    {
        this->filler->RemoveSelf();
    }
    this->filler.reset();
    if (this->border != nullptr)
    {
        this->border->RemoveSelf();
    }
    this->border.reset();
    
    {
        auto image_enumerator = (Monocle::Entity::get_Components()->GetAll<System::SharedPtr<Image> >())->GetEnumerator();
        while (image_enumerator->MoveNext())
        {
            auto&& image = image_enumerator->get_Current();
            
            image->RemoveSelf();
        }
    }
    this->expanded = false;
}

void CrystalStaticSpinner::OnShake(Microsoft::Xna::Framework::Vector2 pos)
{
    auto component_enumerator = (Monocle::Entity::get_Components())->GetEnumerator();
    while (component_enumerator->MoveNext())
    {
        auto&& component = component_enumerator->get_Current();
        
        if (System::ObjectExt::Is<Image>(component))
        {
            (System::AsCast<Monocle::Image>(component))->Position = pos;
        }
    }
}

bool CrystalStaticSpinner::IsRiding(System::SharedPtr<Solid> solid)
{
    return Monocle::Entity::CollideCheck(solid);
}

void CrystalStaticSpinner::OnPlayer(System::SharedPtr<Player> player)
{
    player->Die(Calc::SafeNormalize((player->Position - this->Position)), false, true);
}

void CrystalStaticSpinner::OnHoldable(System::SharedPtr<Holdable> h)
{
    h->HitSpinner(System::MakeSharedPtr(this));
}

void CrystalStaticSpinner::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    if (this->filler != nullptr && this->filler->get_Scene() == scene)
    {
        this->filler->RemoveSelf();
    }
    if (this->border != nullptr && this->border->get_Scene() == scene)
    {
        this->border->RemoveSelf();
    }
    Monocle::Entity::Removed(scene);
}

void CrystalStaticSpinner::Destroy(bool boss /* = false*/)
{
    if (this->InView())
    {
        Audio::Play(u"event:/game/06_reflection/fall_spike_smash", this->Position);
        Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White();
        if (this->color == Celeste::CrystalColor::Red)
        {
            color = Calc::HexToColor(u"ff4f4f");
        }
        else if (this->color == Celeste::CrystalColor::Blue)
        {
            color = Calc::HexToColor(u"639bff");
        }
        else if (this->color == Celeste::CrystalColor::Purple)
        {
            color = Calc::HexToColor(u"ff4fef");
        }
        CrystalDebris::Burst(this->Position, color, boss, 8);
    }
    Monocle::Entity::RemoveSelf();
}

Microsoft::Xna::Framework::Color CrystalStaticSpinner::GetHue(Microsoft::Xna::Framework::Vector2 position)
{
    float num = 280.f;
    float value = System::Math::Modulus((position.Length() + Monocle::Entity::get_Scene()->TimeActive * 50.f),num) / num;
    return Calc::HsvToColor(0.4f + Calc::YoYo(value) * 0.4f, 0.4f, 0.9f);
}

CrystalStaticSpinner::__StaticConstructor__::__StaticConstructor__()
{
    fgTextureLookup = [&]
    {
        auto dictionary_1 = System::MakeObject<System::Collections::Generic::Dictionary<CrystalColor, System::String>>();
        dictionary_1->data()[Celeste::CrystalColor::Blue] = u"danger/crystal/fg_blue";
        dictionary_1->data()[Celeste::CrystalColor::Red] = u"danger/crystal/fg_red";
        dictionary_1->data()[Celeste::CrystalColor::Purple] = u"danger/crystal/fg_purple";
        dictionary_1->data()[Celeste::CrystalColor::Rainbow] = u"danger/crystal/fg_white";
        return dictionary_1;
    }();
    bgTextureLookup = [&]
    {
        auto dictionary_2 = System::MakeObject<System::Collections::Generic::Dictionary<CrystalColor, System::String>>();
        dictionary_2->data()[Celeste::CrystalColor::Blue] = u"danger/crystal/bg_blue";
        dictionary_2->data()[Celeste::CrystalColor::Red] = u"danger/crystal/bg_red";
        dictionary_2->data()[Celeste::CrystalColor::Purple] = u"danger/crystal/bg_purple";
        dictionary_2->data()[Celeste::CrystalColor::Rainbow] = u"danger/crystal/bg_white";
        return dictionary_2;
    }();
}

CrystalStaticSpinner::~CrystalStaticSpinner()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CrystalStaticSpinner::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::CrystalStaticSpinner::filler", this->filler);
    result.Add("Celeste::CrystalStaticSpinner::border", this->border);
    result.Add("Celeste::CrystalStaticSpinner::color", this->color);
}
#endif

} // namespace Celeste
