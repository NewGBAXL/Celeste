#include "CassetteBlock.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>

#include "TheoCrystal.h"
#include "StaticMover.h"
#include "Spring.h"
#include "Spikes.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Draw.h"
#include "Monocle/ComponentList.h"
#include "Monocle/Component.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LightOcclude.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2293562684u, ::Celeste::CassetteBlock::BoxSide, ThisTypeBaseTypesInfo);

CassetteBlock::BoxSide::BoxSide(System::SharedPtr<CassetteBlock> block, Microsoft::Xna::Framework::Color color)
{
    this->block = block;
    this->color = color;
}

void CassetteBlock::BoxSide::Render()
{
    Draw::Rect(this->block->get_X(), this->block->get_Y() + this->block->get_Height() - 8.f, this->block->get_Width(), (float)(8 + this->block->blockHeight), this->color);
}

CassetteBlock::BoxSide::~BoxSide()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CassetteBlock::BoxSide::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::CassetteBlock::BoxSide::block", this->block);
    result.Add("Celeste::CassetteBlock::BoxSide::color", this->color);
}
#endif


RTTI_INFO_IMPL_HASH(2750258342u, ::Celeste::CassetteBlock, ThisTypeBaseTypesInfo);

CassetteBlock::CassetteBlock(Microsoft::Xna::Framework::Vector2 position, EntityID id, float width, float height, int32_t index, float tempo)
    : Solid(position, width, height, false), Index(0), Tempo(0), Activated(false)
    , Mode(((Celeste::CassetteBlock::Modes)0)), blockHeight(2), groupLeader(false)
    , pressed(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>())
    , solid(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>())
    , all(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->SurfaceSoundIndex = 35;
    this->Index = index;
    this->Tempo = tempo;
    this->Collidable = false;
    this->ID = id;
    switch (this->Index)
    {
        default: 
            this->color = Calc::HexToColor(u"49aaf0");
            break;
        
        case 1:
            this->color = Calc::HexToColor(u"f049be");
            break;
        
        case 2:
            this->color = Calc::HexToColor(u"fcdc3a");
            break;
        
        case 3:
            this->color = Calc::HexToColor(u"38e04e");
            break;
        
    }
    Monocle::Entity::Add(this->occluder = System::MakeObject<LightOcclude>(1.f));
}

CassetteBlock::CassetteBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, EntityID id)
    : CassetteBlock(data->Position + offset, id, (float)data->Width, (float)data->Height, data->Int(u"index", 0), data->Float(u"tempo", 1.f))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void CassetteBlock::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    Microsoft::Xna::Framework::Color color = Calc::HexToColor(u"667da5");
    Microsoft::Xna::Framework::Color disabledColor((float)color.get_R() / 255.f * ((float)this->color.get_R() / 255.f), (float)color.get_G() / 255.f * ((float)this->color.get_G() / 255.f), (float)color.get_B() / 255.f * ((float)this->color.get_B() / 255.f), 1.f);
    scene->Add(this->side = System::MakeObject<CassetteBlock::BoxSide>(System::MakeSharedPtr(this), disabledColor));
    
    {
        auto staticMover_enumerator = (this->staticMovers)->GetEnumerator();
        while (staticMover_enumerator->MoveNext())
        {
            auto&& staticMover = staticMover_enumerator->get_Current();
            
            System::SharedPtr<Spikes> spikes = System::AsCast<Celeste::Spikes>(staticMover->get_Entity());
            if (spikes != nullptr)
            {
                spikes->EnabledColor = this->color;
                spikes->DisabledColor = disabledColor;
                spikes->VisibleWhenDisabled = true;
                spikes->SetSpikeColor(this->color);
            }
            System::SharedPtr<Spring> spring = System::AsCast<Celeste::Spring>(staticMover->get_Entity());
            if (spring != nullptr)
            {
                spring->DisabledColor = disabledColor;
                spring->VisibleWhenDisabled = true;
            }
        }
    }
    if (this->group == nullptr)
    {
        this->groupLeader = true;
        this->group = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<CassetteBlock>>>();
        this->group->Add(System::MakeSharedPtr(this));
        this->FindInGroup(System::MakeSharedPtr(this));
        float num = std::numeric_limits<float>::max();
        float num2 = std::numeric_limits<float>::lowest();
        float num3 = std::numeric_limits<float>::max();
        float num4 = std::numeric_limits<float>::lowest();
        
        {
            auto cassetteBlock_enumerator = (this->group)->GetEnumerator();
            while (cassetteBlock_enumerator->MoveNext())
            {
                auto&& cassetteBlock = cassetteBlock_enumerator->get_Current();
                
                if (cassetteBlock->get_Left() < num)
                {
                    num = cassetteBlock->get_Left();
                }
                if (cassetteBlock->get_Right() > num2)
                {
                    num2 = cassetteBlock->get_Right();
                }
                if (cassetteBlock->get_Bottom() > num4)
                {
                    num4 = cassetteBlock->get_Bottom();
                }
                if (cassetteBlock->get_Top() < num3)
                {
                    num3 = cassetteBlock->get_Top();
                }
            }
        }
        this->groupOrigin = Microsoft::Xna::Framework::Vector2((float)((int32_t)(num + (num2 - num) / 2.f)), (float)((int32_t)num4));
        this->wigglerScaler = Microsoft::Xna::Framework::Vector2(Calc::ClampedMap(num2 - num, 32.f, 96.f, 1.f, 0.2f), Calc::ClampedMap(num4 - num3, 32.f, 96.f, 1.f, 0.2f));
        Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.3f, 3.f, static_cast<System::Action<float>>(nullptr), false, false));
        
        {
            auto cassetteBlock2_enumerator = (this->group)->GetEnumerator();
            while (cassetteBlock2_enumerator->MoveNext())
            {
                auto&& cassetteBlock2 = cassetteBlock2_enumerator->get_Current();
                
                cassetteBlock2->wiggler = this->wiggler;
                cassetteBlock2->wigglerScaler = this->wigglerScaler;
                cassetteBlock2->groupOrigin = this->groupOrigin;
            }
        }
    }
    
    {
        auto staticMover2_enumerator = (this->staticMovers)->GetEnumerator();
        while (staticMover2_enumerator->MoveNext())
        {
            auto&& staticMover2 = staticMover2_enumerator->get_Current();
            
            System::SharedPtr<Spikes> spikes2 = System::AsCast<Celeste::Spikes>(staticMover2->get_Entity());
            if (spikes2 != nullptr)
            {
                spikes2->SetOrigins(this->groupOrigin);
            }
        }
    }
    for (float num5 = Celeste::Solid::get_Left(); num5 < Celeste::Solid::get_Right(); num5 += 8.f)
    {
        for (float num6 = Celeste::Solid::get_Top(); num6 < Celeste::Solid::get_Bottom(); num6 += 8.f)
        {
            bool flag = this->CheckForSame(num5 - 8.f, num6);
            bool flag2 = this->CheckForSame(num5 + 8.f, num6);
            bool flag3 = this->CheckForSame(num5, num6 - 8.f);
            bool flag4 = this->CheckForSame(num5, num6 + 8.f);
            if (flag && flag2 && flag3 && flag4)
            {
                if (!this->CheckForSame(num5 + 8.f, num6 - 8.f))
                {
                    this->SetImage(num5, num6, 3, 0);
                }
                else if (!this->CheckForSame(num5 - 8.f, num6 - 8.f))
                {
                    this->SetImage(num5, num6, 3, 1);
                }
                else if (!this->CheckForSame(num5 + 8.f, num6 + 8.f))
                {
                    this->SetImage(num5, num6, 3, 2);
                }
                else if (!this->CheckForSame(num5 - 8.f, num6 + 8.f))
                {
                    this->SetImage(num5, num6, 3, 3);
                }
                else
                {
                    this->SetImage(num5, num6, 1, 1);
                }
            }
            else if (flag && flag2 && !flag3 && flag4)
            {
                this->SetImage(num5, num6, 1, 0);
            }
            else if (flag && flag2 && flag3 && !flag4)
            {
                this->SetImage(num5, num6, 1, 2);
            }
            else if (flag && !flag2 && flag3 && flag4)
            {
                this->SetImage(num5, num6, 2, 1);
            }
            else if (!flag && flag2 && flag3 && flag4)
            {
                this->SetImage(num5, num6, 0, 1);
            }
            else if (flag && !flag2 && !flag3 && flag4)
            {
                this->SetImage(num5, num6, 2, 0);
            }
            else if (!flag && flag2 && !flag3 && flag4)
            {
                this->SetImage(num5, num6, 0, 0);
            }
            else if (flag && !flag2 && flag3 && !flag4)
            {
                this->SetImage(num5, num6, 2, 2);
            }
            else if (!flag && flag2 && flag3 && !flag4)
            {
                this->SetImage(num5, num6, 0, 2);
            }
        }
    }
    this->UpdateVisualState();
}

void CassetteBlock::FindInGroup(System::SharedPtr<CassetteBlock> block)
{
    auto entity_enumerator = (Celeste::Solid::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<CassetteBlock> >())->GetEnumerator();
    while (entity_enumerator->MoveNext())
    {
        auto&& entity = entity_enumerator->get_Current();
        
        System::SharedPtr<CassetteBlock> cassetteBlock = System::ExplicitCast<Celeste::CassetteBlock>(entity);
        if (cassetteBlock != this && cassetteBlock != block && cassetteBlock->Index == this->Index && (cassetteBlock->CollideRect(Microsoft::Xna::Framework::Rectangle((int32_t)block->get_X() - 1, (int32_t)block->get_Y(), (int32_t)block->get_Width() + 2, (int32_t)block->get_Height())) || cassetteBlock->CollideRect(Microsoft::Xna::Framework::Rectangle((int32_t)block->get_X(), (int32_t)block->get_Y() - 1, (int32_t)block->get_Width(), (int32_t)block->get_Height() + 2))) && !this->group->Contains(cassetteBlock))
        {
            this->group->Add(cassetteBlock);
            this->FindInGroup(cassetteBlock);
            cassetteBlock->group = this->group;
        }
    }
}

bool CassetteBlock::CheckForSame(float x, float y)
{
    
    {
        auto entity_enumerator = (Celeste::Solid::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<CassetteBlock> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<CassetteBlock> cassetteBlock = System::ExplicitCast<Celeste::CassetteBlock>(entity);
            if (cassetteBlock->Index == this->Index && cassetteBlock->get_Collider()->Collide(Microsoft::Xna::Framework::Rectangle((int32_t)x, (int32_t)y, 8, 8)))
            {
                return true;
            }
        }
    }
    return false;
}

void CassetteBlock::SetImage(float x, float y, int32_t tx, int32_t ty)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(u"objects/cassetteblock/pressed");
    this->pressed->Add(this->CreateImage(x, y, tx, ty, atlasSubtextures->idx_get(this->Index % atlasSubtextures->get_Count())));
    this->solid->Add(this->CreateImage(x, y, tx, ty, GFX::Game->idx_get(u"objects/cassetteblock/solid")));
}

System::SharedPtr<Monocle::Image> CassetteBlock::CreateImage(float x, float y, int32_t tx, int32_t ty, System::SharedPtr<Monocle::MTexture> tex)
{
    Microsoft::Xna::Framework::Vector2 value(x - Celeste::Solid::get_X(), y - Celeste::Solid::get_Y());
    System::SharedPtr<Image> image = System::MakeObject<Image>(tex->GetSubtexture(tx * 8, ty * 8, 8, 8, nullptr));
    Microsoft::Xna::Framework::Vector2 vector = this->groupOrigin - this->Position;
    image->Origin = vector - value;
    image->Position = vector;
    image->Color = this->color;
    Monocle::Entity::Add(image);
    this->all->Add(image);
    return image;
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
void CassetteBlock::Update()
{
    Celeste::Solid::Update();
    if (this->groupLeader && this->Activated && !this->Collidable)
    {
        bool flag = false;
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<CassetteBlock>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<CassetteBlock>>::Enumerator>(this->group->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    if (enumerator->get_Current()->BlockedCheck())
                    {
                        flag = true;
                        break;
                    }
                }
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
        if (!flag)
        {
            
            {
                auto cassetteBlock_enumerator = (this->group)->GetEnumerator();
                while (cassetteBlock_enumerator->MoveNext())
                {
                    auto&& cassetteBlock = cassetteBlock_enumerator->get_Current();
                    
                    cassetteBlock->Collidable = true;
                    cassetteBlock->EnableStaticMovers();
                    cassetteBlock->ShiftSize(-1);
                }
            }
            this->wiggler->Start();
        }
    }
    else if (!this->Activated && this->Collidable)
    {
        this->ShiftSize(1);
        this->Collidable = false;
        Celeste::Platform::DisableStaticMovers();
    }
    this->UpdateVisualState();
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

bool CassetteBlock::BlockedCheck()
{
    System::SharedPtr<TheoCrystal> theoCrystal = Monocle::Entity::CollideFirst<System::SharedPtr<TheoCrystal> >();
    if (theoCrystal != nullptr && !this->TryActorWiggleUp(theoCrystal))
    {
        return true;
    }
    System::SharedPtr<Player> player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >();
    return player != nullptr && !this->TryActorWiggleUp(player);
}

void CassetteBlock::UpdateVisualState()
{
    if (!this->Collidable)
    {
        Celeste::Solid::set_Depth(8990);
    }
    else
    {
        System::SharedPtr<Player> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->get_Top() >= Celeste::Solid::get_Bottom() - 1.f)
        {
            Celeste::Solid::set_Depth(10);
        }
        else
        {
            Celeste::Solid::set_Depth(-10);
        }
    }
    
    {
        auto staticMover_enumerator = (this->staticMovers)->GetEnumerator();
        while (staticMover_enumerator->MoveNext())
        {
            auto&& staticMover = staticMover_enumerator->get_Current();
            
            staticMover->get_Entity()->set_Depth(Celeste::Solid::get_Depth() + 1);
        }
    }
    this->side->set_Depth(Celeste::Solid::get_Depth() + 5);
    this->side->Visible = (this->blockHeight > 0);
    this->occluder->Visible = this->Collidable;
    
    {
        auto image_enumerator = (this->solid)->GetEnumerator();
        while (image_enumerator->MoveNext())
        {
            auto&& image = image_enumerator->get_Current();
            
            image->Visible = this->Collidable;
        }
    }
    
    {
        auto image2_enumerator = (this->pressed)->GetEnumerator();
        while (image2_enumerator->MoveNext())
        {
            auto&& image2 = image2_enumerator->get_Current();
            
            image2->Visible = !this->Collidable;
        }
    }
    if (this->groupLeader)
    {
        Microsoft::Xna::Framework::Vector2 scale(1.f + this->wiggler->get_Value() * 0.05f * this->wigglerScaler.X, 1.f + this->wiggler->get_Value() * 0.15f * this->wigglerScaler.Y);
        
        {
            auto cassetteBlock_enumerator = (this->group)->GetEnumerator();
            while (cassetteBlock_enumerator->MoveNext())
            {
                auto&& cassetteBlock = cassetteBlock_enumerator->get_Current();
                
                
                {
                    auto image3_enumerator = (cassetteBlock->all)->GetEnumerator();
                    while (image3_enumerator->MoveNext())
                    {
                        auto&& image3 = image3_enumerator->get_Current();
                        
                        image3->Scale = scale;
                    }
                }
                
                {
                    auto staticMover2_enumerator = (cassetteBlock->staticMovers)->GetEnumerator();
                    while (staticMover2_enumerator->MoveNext())
                    {
                        auto&& staticMover2 = staticMover2_enumerator->get_Current();
                        
                        System::SharedPtr<Spikes> spikes = System::AsCast<Celeste::Spikes>(staticMover2->get_Entity());
                        if (spikes != nullptr)
                        {
                            auto component_enumerator = (spikes->get_Components())->GetEnumerator();
                            while (component_enumerator->MoveNext())
                            {
                                auto&& component = component_enumerator->get_Current();
                                
                                System::SharedPtr<Image> image4 = System::AsCast<Monocle::Image>(component);
                                if (image4 != nullptr)
                                {
                                    image4->Scale = scale;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void CassetteBlock::SetActivatedSilently(bool activated)
{
    this->Collidable = activated;
    this->Activated = activated;
    this->UpdateVisualState();
    if (activated)
    {
        Celeste::Platform::EnableStaticMovers();
        return;
    }
    this->ShiftSize(2);
    Celeste::Platform::DisableStaticMovers();
}

void CassetteBlock::Finish()
{
    this->Activated = false;
}

void CassetteBlock::WillToggle()
{
    this->ShiftSize(this->Collidable ? 1 : -1);
    this->UpdateVisualState();
}

void CassetteBlock::ShiftSize(int32_t amount)
{
    Celeste::Platform::MoveV((float)amount);
    this->blockHeight -= amount;
}

bool CassetteBlock::TryActorWiggleUp(System::SharedPtr<Monocle::Entity> actor)
{
    
    {
        auto cassetteBlock_enumerator = (this->group)->GetEnumerator();
        while (cassetteBlock_enumerator->MoveNext())
        {
            auto&& cassetteBlock = cassetteBlock_enumerator->get_Current();
            
            if (cassetteBlock != this && cassetteBlock->CollideCheck(actor, cassetteBlock->Position + Microsoft::Xna::Framework::Vector2::get_UnitY() * 4.f))
            {
                return false;
            }
        }
    }
    bool collidable = this->Collidable;
    this->Collidable = true;
    for (int32_t i = 1; i <= 4; i++)
    {
        if (!actor->CollideCheck<System::SharedPtr<Solid> >(actor->Position - Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)i))
        {
            actor->Position -= Microsoft::Xna::Framework::Vector2::get_UnitY() * (float)i;
            this->Collidable = collidable;
            return true;
        }
    }
    this->Collidable = collidable;
    return false;
}

CassetteBlock::~CassetteBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CassetteBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::CassetteBlock::Mode", this->Mode);
    result.Add("Celeste::CassetteBlock::ID", this->ID);
    result.Add("Celeste::CassetteBlock::group", this->group);
    result.Add("Celeste::CassetteBlock::groupOrigin", this->groupOrigin);
    result.Add("Celeste::CassetteBlock::color", this->color);
    result.Add("Celeste::CassetteBlock::pressed", this->pressed);
    result.Add("Celeste::CassetteBlock::solid", this->solid);
    result.Add("Celeste::CassetteBlock::all", this->all);
    result.Add("Celeste::CassetteBlock::occluder", this->occluder);
    result.Add("Celeste::CassetteBlock::wiggler", this->wiggler);
    result.Add("Celeste::CassetteBlock::wigglerScaler", this->wigglerScaler);
    result.Add("Celeste::CassetteBlock::side", this->side);
}
#endif

} // namespace Celeste
