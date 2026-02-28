#include "LightningStrike.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>

#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3214177845u, ::Celeste::LightningStrike::Node, ThisTypeBaseTypesInfo);

LightningStrike::Node::Node(float x, float y, float size) : Node(Microsoft::Xna::Framework::Vector2(x, y), size)
{
}

LightningStrike::Node::Node(Microsoft::Xna::Framework::Vector2 position, float size) : Size(0)
{
    this->Position = position;
    this->Children = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<LightningStrike::Node>>>();
    this->Size = size;
}

void LightningStrike::Node::Wiggle(System::SharedPtr<System::Random> rand)
{
    this->Position.X = this->Position.X + (float)Calc::Range(rand, -2, 2);
    if (this->Position.Y != 0.f)
    {
        this->Position.Y = this->Position.Y + (float)Calc::Range(rand, -1, 1);
    }
    
    {
        auto node_enumerator = (this->Children)->GetEnumerator();
        while (node_enumerator->MoveNext())
        {
            auto&& node = node_enumerator->get_Current();
            
            node->Wiggle(rand);
        }
    }
}

void LightningStrike::Node::Render(Microsoft::Xna::Framework::Vector2 offset, float scale)
{
    float num = this->Size * scale;
    
    {
        auto node_enumerator = (this->Children)->GetEnumerator();
        while (node_enumerator->MoveNext())
        {
            auto&& node = node_enumerator->get_Current();
            
            Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize((node->Position - this->Position));
            Draw::Line(offset + this->Position, offset + node->Position + value * num * 0.5f, Microsoft::Xna::Framework::Color::get_White(), num);
            node->Render(offset, scale);
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LightningStrike::Node::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::LightningStrike::Node::Position", this->Position);
    result.Add("Celeste::LightningStrike::Node::Children", this->Children);
}
#endif


RTTI_INFO_IMPL_HASH(1079298067u, ::Celeste::LightningStrike, ThisTypeBaseTypesInfo);

LightningStrike::LightningStrike(Microsoft::Xna::Framework::Vector2 position, int32_t seed, float height, float delay /* = 0.f*/)
    : on(false), scale(0), strikeHeight(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    Monocle::Entity::set_Depth(10010);
    this->rand = System::MakeObject<System::Random>(seed);
    this->strikeHeight = height;
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(delay), true));
}

System::SharedPtr<System::Collections::IEnumerator> LightningStrike::Routine(float delay)
{
    if (delay > 0.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return delay;
        
    }
    this->scale = 1.f;
    this->GenerateStikeNodes(-1, 10.f, nullptr);
    int32_t num;
    for (int32_t i = 0; i < 5; i = num + 1)
    {
        this->on = true;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return (1f - (float)i / 5f) * 0.1f;
        
        this->scale -= 0.2f;
        this->on = false;
        this->strike->Wiggle(this->rand);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.01f;
        
        num = i;
    }
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void LightningStrike::GenerateStikeNodes(int32_t direction, float size, System::SharedPtr<LightningStrike::Node> parent /* = nullptr*/)
{
    if (parent == nullptr)
    {
        parent = (this->strike = System::MakeObject<LightningStrike::Node>(0.f, 0.f, size));
    }
    if (parent->Position.Y >= this->strikeHeight)
    {
        return;
    }
    float num = (float)(direction * Calc::Range(this->rand, -8, 20));
    float num2 = (float)Calc::Range(this->rand, 8, 16);
    float size2 = (0.25f + (1.f - (parent->Position.Y + num2) / this->strikeHeight) * 0.75f) * size;
    System::SharedPtr<LightningStrike::Node> node = System::MakeObject<LightningStrike::Node>(parent->Position + Microsoft::Xna::Framework::Vector2(num, num2), size2);
    parent->Children->Add(node);
    this->GenerateStikeNodes(direction, size, node);
    if (Calc::Chance(this->rand, 0.1f))
    {
        System::SharedPtr<LightningStrike::Node> node2 = System::MakeObject<LightningStrike::Node>(parent->Position + Microsoft::Xna::Framework::Vector2(-num, num2 * 1.5f), size2);
        parent->Children->Add(node2);
        this->GenerateStikeNodes(-direction, size, node2);
    }
}

void LightningStrike::Render()
{
    if (!this->on)
    {
        return;
    }
    this->strike->Render(this->Position, this->scale);
}

LightningStrike::~LightningStrike()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LightningStrike::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::LightningStrike::rand", this->rand);
    result.Add("Celeste::LightningStrike::strike", this->strike);
}
#endif

} // namespace Celeste
