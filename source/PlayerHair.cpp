#include "PlayerHair.h"

#include <system/scope_guard.h>

#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "Facings.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2448928108u, ::Celeste::PlayerHair, ThisTypeBaseTypesInfo);

const System::String PlayerHair::Hair = u"characters/player/hair00";

PlayerHair::PlayerHair(System::SharedPtr<PlayerSprite> sprite) : Component(true, true), Color(Player::NormalHairColor)
    , Border(Microsoft::Xna::Framework::Color::get_Black()), Alpha(1.f), Facing(((Celeste::Facings)0))
    , DrawPlayerSpriteOutline(false), SimulateMotion(true)
    , StepPerSegment(Microsoft::Xna::Framework::Vector2(0.f, 2.f)), StepInFacingPerSegment(0.5f), StepApproach(64.f)
    , StepYSinePerSegment(0)
    , Nodes(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>()), wave(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->bangs = GFX::Game->GetAtlasSubtextures(u"characters/player/bangs");
    
    this->Sprite = sprite;
    for (int32_t i = 0; i < sprite->HairCount; i++)
    {
        this->Nodes->Add(Microsoft::Xna::Framework::Vector2::get_Zero());
    }
}

void PlayerHair::Start()
{
    Microsoft::Xna::Framework::Vector2 value = Monocle::Component::get_Entity()->Position + Microsoft::Xna::Framework::Vector2((float)(-this->Facing * (Facings)200), 200.f);
    for (int32_t i = 0; i < this->Nodes->get_Count(); i++)
    {
        this->Nodes->idx_set(i, value);
    }
}

void PlayerHair::AfterUpdate()
{
    Microsoft::Xna::Framework::Vector2 value = this->Sprite->get_HairOffset() * Microsoft::Xna::Framework::Vector2((float)this->Facing, 1.f);
    this->Nodes->idx_set(0, this->Sprite->get_RenderPosition() + Microsoft::Xna::Framework::Vector2(0.f, -9.f * this->Sprite->Scale.Y) + value);
    Microsoft::Xna::Framework::Vector2 target = this->Nodes->idx_get(0) + Microsoft::Xna::Framework::Vector2((float)(-(float)this->Facing) * this->StepInFacingPerSegment * 2.f, (float)System::Math::Sin((double)this->wave) * this->StepYSinePerSegment) + this->StepPerSegment;
    Microsoft::Xna::Framework::Vector2 vector = this->Nodes->idx_get(0);
    float num = 3.f;
    for (int32_t i = 1; i < this->Sprite->HairCount; i++)
    {
        if (i >= this->Nodes->get_Count())
        {
            this->Nodes->Add(this->Nodes->idx_get(i - 1));
        }
        if (this->SimulateMotion)
        {
            float num2 = (1.f - (float)i / (float)this->Sprite->HairCount * 0.5f) * this->StepApproach;
            this->Nodes->idx_set(i, Calc::Approach(this->Nodes->idx_get(i), target, num2 * Engine::get_DeltaTime()));
        }
        if ((this->Nodes->idx_get(i) - vector).Length() > num)
        {
            this->Nodes->idx_set(i, vector + Calc::SafeNormalize((this->Nodes->idx_get(i) - vector)) * num);
        }
        target = this->Nodes->idx_get(i) + Microsoft::Xna::Framework::Vector2((float)(-(float)this->Facing) * this->StepInFacingPerSegment, (float)System::Math::Sin((double)(this->wave + (float)i * 0.8f)) * this->StepYSinePerSegment) + this->StepPerSegment;
        vector = this->Nodes->idx_get(i);
    }
}

void PlayerHair::Update()
{
    this->wave += Engine::get_DeltaTime() * 4.f;
    Monocle::Component::Update();
}

void PlayerHair::MoveHairBy(Microsoft::Xna::Framework::Vector2 amount)
{
    for (int32_t i = 0; i < this->Nodes->get_Count(); i++)
    {
        System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> nodes = this->Nodes;
        int32_t index = i;
        nodes->idx_set(index, nodes->idx_get(index) + amount);
    }
}

void PlayerHair::Render()
{
    if (!this->Sprite->get_HasHair())
    {
        return;
    }
    Microsoft::Xna::Framework::Vector2 origin(5.f, 5.f);
    Microsoft::Xna::Framework::Color color = this->Border * this->Alpha;
    Microsoft::Xna::Framework::Color color2 = this->Color * this->Alpha;
    if (this->DrawPlayerSpriteOutline)
    {
        Microsoft::Xna::Framework::Color color3 = this->Sprite->Color;
        Microsoft::Xna::Framework::Vector2 position = this->Sprite->Position;
        this->Sprite->Color = color;
        this->Sprite->Position = position + Microsoft::Xna::Framework::Vector2(0.f, -1.f);
        this->Sprite->Render();
        this->Sprite->Position = position + Microsoft::Xna::Framework::Vector2(0.f, 1.f);
        this->Sprite->Render();
        this->Sprite->Position = position + Microsoft::Xna::Framework::Vector2(-1.f, 0.f);
        this->Sprite->Render();
        this->Sprite->Position = position + Microsoft::Xna::Framework::Vector2(1.f, 0.f);
        this->Sprite->Render();
        this->Sprite->Color = color3;
        this->Sprite->Position = position;
    }
    this->Nodes->idx_set(0, Calc::Floor(this->Nodes->idx_get(0)));
    if (color.get_A() > 0)
    {
        for (int32_t i = 0; i < this->Sprite->HairCount; i++)
        {
            int32_t hairFrame = this->Sprite->get_HairFrame();
            System::SharedPtr<System::Object> obj = (i == 0) ? this->bangs->idx_get(hairFrame) : GFX::Game->idx_get(u"characters/player/hair00");
            Microsoft::Xna::Framework::Vector2 hairScale = this->GetHairScale(i);
            System::SharedPtr<System::Object> obj2 = obj;
            obj2->Draw(this->Nodes->idx_get(i) + Microsoft::Xna::Framework::Vector2(-1.f, 0.f), origin, color, hairScale);
            obj2->Draw(this->Nodes->idx_get(i) + Microsoft::Xna::Framework::Vector2(1.f, 0.f), origin, color, hairScale);
            obj2->Draw(this->Nodes->idx_get(i) + Microsoft::Xna::Framework::Vector2(0.f, -1.f), origin, color, hairScale);
            obj2->Draw(this->Nodes->idx_get(i) + Microsoft::Xna::Framework::Vector2(0.f, 1.f), origin, color, hairScale);
        }
    }
    for (int32_t j = this->Sprite->HairCount - 1; j >= 0; j--)
    {
        int32_t hairFrame2 = this->Sprite->get_HairFrame();
        ((j == 0) ? this->bangs->idx_get(hairFrame2) : GFX::Game->idx_get(u"characters/player/hair00"))->Draw(this->Nodes->idx_get(j), origin, color2, this->GetHairScale(j));
    }
}

Microsoft::Xna::Framework::Vector2 PlayerHair::GetHairScale(int32_t index)
{
    float num = 0.25f + (1.f - (float)index / (float)this->Sprite->HairCount) * 0.75f;
    return Microsoft::Xna::Framework::Vector2(((index == 0) ? ((float)this->Facing) : num) * System::Math::Abs(this->Sprite->Scale.X), num);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PlayerHair::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::PlayerHair::Color", this->Color);
    result.Add("Celeste::PlayerHair::Border", this->Border);
    result.Add("Celeste::PlayerHair::Facing", this->Facing);
    result.Add("Celeste::PlayerHair::StepPerSegment", this->StepPerSegment);
    result.Add("Celeste::PlayerHair::Sprite", this->Sprite);
    result.Add("Celeste::PlayerHair::Nodes", this->Nodes);
    result.Add("Celeste::PlayerHair::bangs", this->bangs);
}
#endif

} // namespace Celeste
