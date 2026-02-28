#include "FloatySpaceBlock.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/multicast_delegate.h>
#include <system/math.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>
#include <cstdint>

#include "SurfaceIndex.h"
#include "StaticMover.h"
#include "Spring.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/VirtualMap.h"
#include "Monocle/Tracker.h"
#include "Monocle/TileGrid.h"
#include "Monocle/Scene.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/ComponentList.h"
#include "Monocle/Component.h"
#include "Monocle/Calc.h"
#include "LightOcclude.h"
#include "JumpThru.h"
#include "GFX.h"
#include "EntityData.h"
#include "DashCollisionResults.h"
#include "Autotiler.h"

namespace Celeste
{
using DashCollision = System::MulticastDelegate<Celeste::DashCollisionResults(System::SharedPtr<Celeste::Player>, Microsoft::Xna::Framework::Vector2)>;
} // namespace Celeste


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(535323821u, ::Celeste::FloatySpaceBlock, ThisTypeBaseTypesInfo);

bool FloatySpaceBlock::get_HasGroup()
{
    return pr_HasGroup;
}

void FloatySpaceBlock::set_HasGroup(bool value)
{
    pr_HasGroup = value;
}

bool FloatySpaceBlock::get_MasterOfGroup()
{
    return pr_MasterOfGroup;
}

void FloatySpaceBlock::set_MasterOfGroup(bool value)
{
    pr_MasterOfGroup = value;
}

FloatySpaceBlock::FloatySpaceBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, char16_t tileType, bool disableSpawnOffset)
    : Solid(position, width, height, true), pr_HasGroup(false), pr_MasterOfGroup(false), tileType(0), yLerp(0)
    , sinkTimer(0), sineWave(0), dashEase(0), awake(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->tileType = tileType;
    Celeste::Solid::set_Depth(-9000);
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(1.f));
    this->SurfaceSoundIndex = SurfaceIndex::TileToIndex->idx_get(tileType);
    if (!disableSpawnOffset)
    {
        this->sineWave = Calc::NextFloat(Calc::Random, 6.2831855f);
        return;
    }
    this->sineWave = 0.f;
}

FloatySpaceBlock::FloatySpaceBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : FloatySpaceBlock(data->Position + offset, (float)data->Width, (float)data->Height, data->Char(u"tiletype", u'3'), data->Bool(u"disableSpawnOffset", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void FloatySpaceBlock::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    this->awake = true;
    if (!this->get_HasGroup())
    {
        this->set_MasterOfGroup(true);
        this->Moves = System::MakeObject<System::Collections::Generic::Dictionary<System::SharedPtr<Platform>, Microsoft::Xna::Framework::Vector2>>();
        this->Group = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<FloatySpaceBlock>>>();
        this->Jumpthrus = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<JumpThru>>>();
        this->GroupBoundsMin = Microsoft::Xna::Framework::Point((int32_t)Celeste::Solid::get_X(), (int32_t)Celeste::Solid::get_Y());
        this->GroupBoundsMax = Microsoft::Xna::Framework::Point((int32_t)Celeste::Solid::get_Right(), (int32_t)Celeste::Solid::get_Bottom());
        this->AddToGroupAndFindChildren(System::MakeSharedPtr(this));
        System::SharedPtr<Monocle::Scene> scene2 = Celeste::Solid::get_Scene();
        Microsoft::Xna::Framework::Rectangle rectangle(this->GroupBoundsMin.X / 8, this->GroupBoundsMin.Y / 8, (this->GroupBoundsMax.X - this->GroupBoundsMin.X) / 8 + 1, (this->GroupBoundsMax.Y - this->GroupBoundsMin.Y) / 8 + 1);
        System::SharedPtr<VirtualMap<char16_t>> virtualMap = System::MakeObject<VirtualMap<char16_t>>(rectangle.Width, rectangle.Height, u'0');
        
        {
            auto floatySpaceBlock_enumerator = (this->Group)->GetEnumerator();
            while (floatySpaceBlock_enumerator->MoveNext())
            {
                auto&& floatySpaceBlock = floatySpaceBlock_enumerator->get_Current();
                
                int32_t num = (int32_t)(floatySpaceBlock->get_X() / 8.f) - rectangle.X;
                int32_t num2 = (int32_t)(floatySpaceBlock->get_Y() / 8.f) - rectangle.Y;
                int32_t num3 = (int32_t)(floatySpaceBlock->get_Width() / 8.f);
                int32_t num4 = (int32_t)(floatySpaceBlock->get_Height() / 8.f);
                for (int32_t i = num; i < num + num3; i++)
                {
                    for (int32_t j = num2; j < num2 + num4; j++)
                    {
                        virtualMap->idx_set(i, j, this->tileType);
                    }
                }
            }
        }
        this->tiles = GFX::FGAutotiler->GenerateMap(virtualMap, [&]{ auto tmp_0 = Autotiler::Behaviour(); tmp_0.EdgesExtend = false; tmp_0.EdgesIgnoreOutOfLevel = false; tmp_0.PaddingIgnoreOutOfLevel = false; return tmp_0; }()).TileGrid;
        this->tiles->Position = Microsoft::Xna::Framework::Vector2((float)this->GroupBoundsMin.X - Celeste::Solid::get_X(), (float)this->GroupBoundsMin.Y - Celeste::Solid::get_Y());
        Monocle::Entity::Add(this->tiles);
    }
    this->TryToInitPosition();
}

void FloatySpaceBlock::OnStaticMoverTrigger(System::SharedPtr<StaticMover> sm)
{
    if (System::ObjectExt::Is<Spring>(sm->get_Entity()))
    {
        switch ((System::AsCast<Celeste::Spring>(sm->get_Entity()))->Orientation)
        {
            case Celeste::Spring::Orientations::Floor:
                this->sinkTimer = 0.5f;
                return;
            
            case Celeste::Spring::Orientations::WallLeft:
                this->dashEase = 1.f;
                this->dashDirection = -Microsoft::Xna::Framework::Vector2::get_UnitX();
                return;
            
            case Celeste::Spring::Orientations::WallRight:
                this->dashEase = 1.f;
                this->dashDirection = Microsoft::Xna::Framework::Vector2::get_UnitX();
                break;
            
            default: 
                return;
            
        }
    }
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
void FloatySpaceBlock::TryToInitPosition()
{
    if (this->get_MasterOfGroup())
    {
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<FloatySpaceBlock>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<FloatySpaceBlock>>::Enumerator>(this->Group->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    if (!enumerator->get_Current()->awake)
                    {
                        return;
                    }
                }
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
        this->MoveToTarget();
        return;
    }
    this->master->TryToInitPosition();
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void FloatySpaceBlock::AddToGroupAndFindChildren(System::SharedPtr<FloatySpaceBlock> from)
{
    if (from->get_X() < (float)this->GroupBoundsMin.X)
    {
        this->GroupBoundsMin.X = (int32_t)from->get_X();
    }
    if (from->get_Y() < (float)this->GroupBoundsMin.Y)
    {
        this->GroupBoundsMin.Y = (int32_t)from->get_Y();
    }
    if (from->get_Right() > (float)this->GroupBoundsMax.X)
    {
        this->GroupBoundsMax.X = (int32_t)from->get_Right();
    }
    if (from->get_Bottom() > (float)this->GroupBoundsMax.Y)
    {
        this->GroupBoundsMax.Y = (int32_t)from->get_Bottom();
    }
    from->set_HasGroup(true);
    from->OnDashCollide = System::Delegate<DashCollisionResults(System::SharedPtr<Player>, Microsoft::Xna::Framework::Vector2)>(&FloatySpaceBlock::OnDash, this);
    this->Group->Add(from);
    this->Moves->Add(from, from->Position);
    if (from != this)
    {
        from->master = System::MakeSharedPtr(this);
    }
    
    {
        auto jumpThru_enumerator = (Celeste::Solid::get_Scene()->CollideAll<System::SharedPtr<JumpThru> >(Microsoft::Xna::Framework::Rectangle((int32_t)from->get_X() - 1, (int32_t)from->get_Y(), (int32_t)from->get_Width() + 2, (int32_t)from->get_Height())))->GetEnumerator();
        while (jumpThru_enumerator->MoveNext())
        {
            auto&& jumpThru = jumpThru_enumerator->get_Current();
            
            if (!this->Jumpthrus->Contains(jumpThru))
            {
                this->AddJumpThru(jumpThru);
            }
        }
    }
    
    {
        auto jumpThru2_enumerator = (Celeste::Solid::get_Scene()->CollideAll<System::SharedPtr<JumpThru> >(Microsoft::Xna::Framework::Rectangle((int32_t)from->get_X(), (int32_t)from->get_Y() - 1, (int32_t)from->get_Width(), (int32_t)from->get_Height() + 2)))->GetEnumerator();
        while (jumpThru2_enumerator->MoveNext())
        {
            auto&& jumpThru2 = jumpThru2_enumerator->get_Current();
            
            if (!this->Jumpthrus->Contains(jumpThru2))
            {
                this->AddJumpThru(jumpThru2);
            }
        }
    }
    
    {
        auto entity_enumerator = (Celeste::Solid::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<FloatySpaceBlock> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<FloatySpaceBlock> floatySpaceBlock = System::ExplicitCast<Celeste::FloatySpaceBlock>(entity);
            if (!floatySpaceBlock->get_HasGroup() && floatySpaceBlock->tileType == this->tileType && (Celeste::Solid::get_Scene()->CollideCheck(Microsoft::Xna::Framework::Rectangle((int32_t)from->get_X() - 1, (int32_t)from->get_Y(), (int32_t)from->get_Width() + 2, (int32_t)from->get_Height()), floatySpaceBlock) || Celeste::Solid::get_Scene()->CollideCheck(Microsoft::Xna::Framework::Rectangle((int32_t)from->get_X(), (int32_t)from->get_Y() - 1, (int32_t)from->get_Width(), (int32_t)from->get_Height() + 2), floatySpaceBlock)))
            {
                this->AddToGroupAndFindChildren(floatySpaceBlock);
            }
        }
    }
}

void FloatySpaceBlock::AddJumpThru(System::SharedPtr<JumpThru> jp)
{
    jp->OnDashCollide = System::Delegate<DashCollisionResults(System::SharedPtr<Player>, Microsoft::Xna::Framework::Vector2)>(&FloatySpaceBlock::OnDash, this);
    this->Jumpthrus->Add(jp);
    this->Moves->Add(jp, jp->Position);
    
    {
        auto entity_enumerator = (Celeste::Solid::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<FloatySpaceBlock> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<FloatySpaceBlock> floatySpaceBlock = System::ExplicitCast<Celeste::FloatySpaceBlock>(entity);
            if (!floatySpaceBlock->get_HasGroup() && floatySpaceBlock->tileType == this->tileType && Celeste::Solid::get_Scene()->CollideCheck(Microsoft::Xna::Framework::Rectangle((int32_t)jp->get_X() - 1, (int32_t)jp->get_Y(), (int32_t)jp->get_Width() + 2, (int32_t)jp->get_Height()), floatySpaceBlock))
            {
                this->AddToGroupAndFindChildren(floatySpaceBlock);
            }
        }
    }
}

DashCollisionResults FloatySpaceBlock::OnDash(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 direction)
{
    if (this->get_MasterOfGroup() && this->dashEase <= 0.2f)
    {
        this->dashEase = 1.f;
        this->dashDirection = direction;
    }
    return Celeste::DashCollisionResults::NormalOverride;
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
void FloatySpaceBlock::Update()
{
    Celeste::Solid::Update();
    if (this->get_MasterOfGroup())
    {
        bool flag = false;
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<FloatySpaceBlock>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<FloatySpaceBlock>>::Enumerator>(this->Group->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    if (enumerator->get_Current()->HasPlayerRider())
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
                System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<JumpThru>>::Enumerator> enumerator2 = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<JumpThru>>::Enumerator>(this->Jumpthrus->GetEnumerator());
                // Clearing resources under 'using' statement
                System::Details::DisposeGuard<1> __dispose_guard_1({ enumerator2});
                // ------------------------------------------
                
                try
                {
                    while (enumerator2->MoveNext())
                    {
                        if (enumerator2->get_Current()->HasPlayerRider())
                        {
                            flag = true;
                            break;
                        }
                    }
                }
                catch(...)
                {
                    __dispose_guard_1.SetCurrentException(std::current_exception());
                }
            }
        }
        if (flag)
        {
            this->sinkTimer = 0.3f;
        }
        else if (this->sinkTimer > 0.f)
        {
            this->sinkTimer -= Engine::get_DeltaTime();
        }
        if (this->sinkTimer > 0.f)
        {
            this->yLerp = Calc::Approach(this->yLerp, 1.f, 1.f * Engine::get_DeltaTime());
        }
        else
        {
            this->yLerp = Calc::Approach(this->yLerp, 0.f, 1.f * Engine::get_DeltaTime());
        }
        this->sineWave += Engine::get_DeltaTime();
        this->dashEase = Calc::Approach(this->dashEase, 0.f, Engine::get_DeltaTime() * 1.5f);
        this->MoveToTarget();
    }
    this->LiftSpeed = Microsoft::Xna::Framework::Vector2::get_Zero();
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void FloatySpaceBlock::MoveToTarget()
{
    float num = (float)System::Math::Sin((double)this->sineWave) * 4.f;
    Microsoft::Xna::Framework::Vector2 vector = Calc::YoYo(Ease::QuadIn(this->dashEase)) * this->dashDirection * 8.f;
    for (int32_t i = 0; i < 2; i++)
    {
        auto keyValuePair_enumerator = (this->Moves)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            System::SharedPtr<Platform> key = keyValuePair.get_Key();
            bool flag = false;
            System::SharedPtr<JumpThru> jumpThru = System::AsCast<Celeste::JumpThru>(key);
            System::SharedPtr<Solid> solid = System::AsCast<Celeste::Solid>(key);
            if ((jumpThru != nullptr && jumpThru->HasRider()) || (solid != nullptr && solid->HasRider()))
            {
                flag = true;
            }
            if ((flag || i != 0) && (!flag || i != 1))
            {
                Microsoft::Xna::Framework::Vector2 value = keyValuePair.get_Value();
                float num2 = Microsoft::Xna::Framework::MathHelper::Lerp(value.Y, value.Y + 12.f, Ease::SineInOut(this->yLerp)) + num;
                key->MoveToY(num2 + vector.Y);
                key->MoveToX(value.X + vector.X);
            }
        }
    }
}

void FloatySpaceBlock::OnShake(Microsoft::Xna::Framework::Vector2 amount)
{
    if (this->get_MasterOfGroup())
    {
        Celeste::Platform::OnShake(amount);
        this->tiles->Position += amount;
        
        {
            auto jumpThru_enumerator = (this->Jumpthrus)->GetEnumerator();
            while (jumpThru_enumerator->MoveNext())
            {
                auto&& jumpThru = jumpThru_enumerator->get_Current();
                
                auto component_enumerator = (jumpThru->get_Components())->GetEnumerator();
                while (component_enumerator->MoveNext())
                {
                    auto&& component = component_enumerator->get_Current();
                    
                    System::SharedPtr<Image> image = System::AsCast<Monocle::Image>(component);
                    if (image != nullptr)
                    {
                        image->Position += amount;
                    }
                }
            }
        }
    }
}

FloatySpaceBlock::~FloatySpaceBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FloatySpaceBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::FloatySpaceBlock::Group", this->Group);
    result.Add("Celeste::FloatySpaceBlock::Jumpthrus", this->Jumpthrus);
    result.Add("Celeste::FloatySpaceBlock::Moves", this->Moves);
    result.Add("Celeste::FloatySpaceBlock::GroupBoundsMin", this->GroupBoundsMin);
    result.Add("Celeste::FloatySpaceBlock::GroupBoundsMax", this->GroupBoundsMax);
    result.Add("Celeste::FloatySpaceBlock::tiles", this->tiles);
    result.Add("Celeste::FloatySpaceBlock::dashDirection", this->dashDirection);
    result.Add("Celeste::FloatySpaceBlock::master", this->master);
}
#endif

} // namespace Celeste
