#include "ClutterBlock.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>
#include <cstdint>

#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/StateMachine.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "ClutterAbsorbEffect.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(520148989u, ::Celeste::ClutterBlock, ThisTypeBaseTypesInfo);

float ClutterBlock::get_WaveTarget()
{
    return -(((float)System::Math::Sin((double)((float)((int32_t)this->Position.X / 16) * 0.25f + this->floatTimer * 2.f)) + 1.f) / 2.f) - 1.f;
}

ClutterBlock::ClutterBlock(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::MTexture> texture, ClutterBlock::Colors color)
    : Entity(position), BlockColor(((Celeste::ClutterBlock::Colors)0))
    , HasBelow(System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<ClutterBlock>>>())
    , Below(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ClutterBlock>>>())
    , Above(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ClutterBlock>>>())
    , OnTheGround(false), TopSideOpen(false), LeftSideOpen(false), RightSideOpen(false), floatTarget(0), floatDelay(0)
    , floatTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->BlockColor = color;
    Monocle::Entity::Add(this->Image = System::MakeObject<Monocle::Image>(texture));
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)texture->get_Width(), (float)texture->get_Height(), 0.f, 0.f));
    Monocle::Entity::set_Depth(-9998);
}

void ClutterBlock::WeightDown()
{
    
    {
        auto clutterBlock_enumerator = (this->Below)->GetEnumerator();
        while (clutterBlock_enumerator->MoveNext())
        {
            auto&& clutterBlock = clutterBlock_enumerator->get_Current();
            
            clutterBlock->WeightDown();
        }
    }
    this->floatTarget = 0.f;
    this->floatDelay = 0.1f;
}

void ClutterBlock::Update()
{
    Monocle::Entity::Update();
    if (!this->OnTheGround)
    {
        if (this->floatDelay <= 0.f)
        {
            System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
            if (entity != nullptr && ((this->TopSideOpen && (entity->get_Right() > Monocle::Entity::get_Left() && entity->get_Left() < Monocle::Entity::get_Right() && entity->get_Bottom() >= Monocle::Entity::get_Top() - 1.f) && entity->get_Bottom() <= Monocle::Entity::get_Top() + 4.f) | (entity->StateMachine->get_State() == 1 && this->LeftSideOpen && entity->get_Right() >= Monocle::Entity::get_Left() - 1.f && entity->get_Right() < Monocle::Entity::get_Left() + 4.f && entity->get_Bottom() > Monocle::Entity::get_Top() && entity->get_Top() < Monocle::Entity::get_Bottom()) | (entity->StateMachine->get_State() == 1 && this->RightSideOpen && entity->get_Left() <= Monocle::Entity::get_Right() + 1.f && entity->get_Left() > Monocle::Entity::get_Right() - 4.f && entity->get_Bottom() > Monocle::Entity::get_Top() && entity->get_Top() < Monocle::Entity::get_Bottom())))
            {
                this->WeightDown();
            }
        }
        this->floatTimer += Engine::get_DeltaTime();
        this->floatDelay -= Engine::get_DeltaTime();
        if (this->floatDelay <= 0.f)
        {
            this->floatTarget = Calc::Approach(this->floatTarget, this->get_WaveTarget(), Engine::get_DeltaTime() * 4.f);
        }
        this->Image->set_Y(this->floatTarget);
    }
}

void ClutterBlock::Absorb(System::SharedPtr<ClutterAbsorbEffect> effect)
{
    effect->FlyClutter(this->Position + Microsoft::Xna::Framework::Vector2(this->Image->get_Width() * 0.5f, this->Image->get_Height() * 0.5f + this->floatTarget), this->Image->Texture, true, Calc::NextFloat(Calc::Random, 0.5f));
    Monocle::Entity::get_Scene()->Remove(System::MakeSharedPtr(this));
}

ClutterBlock::~ClutterBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ClutterBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ClutterBlock::BlockColor", this->BlockColor);
    result.Add("Celeste::ClutterBlock::Image", this->Image);
    result.Add("Celeste::ClutterBlock::HasBelow", this->HasBelow);
    result.Add("Celeste::ClutterBlock::Below", this->Below);
    result.Add("Celeste::ClutterBlock::Above", this->Above);
}
#endif

} // namespace Celeste
