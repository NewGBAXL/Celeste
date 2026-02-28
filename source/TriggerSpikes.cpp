#include "TriggerSpikes.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "StaticMover.h"
#include "Solid.h"
#include "SafeGroundBlocker.h"
#include "PlayerDeadBody.h"
#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LedgeBlocker.h"
#include "JumpThru.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Facings.h"
#include "EntityData.h"
#include "DustStyles.h"
#include "DustEdge.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2076437048u, ::Celeste::TriggerSpikes::SpikeInfo, ThisTypeBaseTypesInfo);

void TriggerSpikes::SpikeInfo::Update()
{
    if ((*this).Triggered)
    {
        if ((*this).DelayTimer > 0.f)
        {
            (*this).DelayTimer -= Engine::get_DeltaTime();
            if ((*this).DelayTimer <= 0.f)
            {
                if ((*this).PlayerCheck())
                {
                    (*this).DelayTimer = 0.05f;
                }
                else
                {
                    Audio::Play(u"event:/game/03_resort/fluff_tendril_emerge", (*this).WorldPosition);
                }
            }
        }
        else
        {
            (*this).Lerp = Calc::Approach((*this).Lerp, 1.f, 8.f * Engine::get_DeltaTime());
        }
        (*this).TextureRotation += Engine::get_DeltaTime() * 1.2f;
        return;
    }
    (*this).Lerp = Calc::Approach((*this).Lerp, 0.f, 4.f * Engine::get_DeltaTime());
    (*this).TentacleFrame += Engine::get_DeltaTime() * 12.f;
    if ((*this).Lerp <= 0.f)
    {
        (*this).Triggered = false;
    }
}

bool TriggerSpikes::SpikeInfo::PlayerCheck()
{
    return (*this).Parent->PlayerCheck((*this).Index);
}

bool TriggerSpikes::SpikeInfo::OnPlayer(System::SharedPtr<Player> player, Microsoft::Xna::Framework::Vector2 outwards)
{
    if (!(*this).Triggered)
    {
        Audio::Play(u"event:/game/03_resort/fluff_tendril_touch", (*this).WorldPosition);
        (*this).Triggered = true;
        (*this).DelayTimer = 0.4f;
        (*this).RetractTimer = 6.f;
    }
    else if ((*this).Lerp >= 1.f)
    {
        player->Die(outwards, false, true);
        return true;
    }
    return false;
}

TriggerSpikes::SpikeInfo::SpikeInfo() : Index(0), Triggered(false), RetractTimer(0), DelayTimer(0), Lerp(0)
    , ParticleTimerOffset(0), TextureIndex(0), TextureRotation(0), DustOutDistance(0), TentacleColor(0)
    , TentacleFrame(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TriggerSpikes::SpikeInfo::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::TriggerSpikes::SpikeInfo::Parent", this->Parent);
    result.Add("Celeste::TriggerSpikes::SpikeInfo::WorldPosition", this->WorldPosition);
}
#endif


RTTI_INFO_IMPL_HASH(1231480636u, ::Celeste::TriggerSpikes, ThisTypeBaseTypesInfo);

const float TriggerSpikes::RetractTime = 6.f;
const float TriggerSpikes::DelayTime = 0.4f;

TriggerSpikes::TriggerSpikes(Microsoft::Xna::Framework::Vector2 position, int32_t size, TriggerSpikes::Directions direction)
    : Entity(position), direction(((Celeste::TriggerSpikes::Directions)0)), size(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->size = size;
    this->direction = direction;
    switch (direction)
    {
        case Celeste::TriggerSpikes::Directions::Up:
            this->tentacleTextures = GFX::Game->GetAtlasSubtextures(u"danger/triggertentacle/wiggle_v");
            this->outwards = Microsoft::Xna::Framework::Vector2(0.f, -1.f);
            this->offset = Microsoft::Xna::Framework::Vector2(0.f, -1.f);
            Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)size, 4.f, 0.f, -4.f));
            Monocle::Entity::Add(System::MakeObject<SafeGroundBlocker>(nullptr));
            Monocle::Entity::Add(System::MakeObject<LedgeBlocker>(static_cast<System::Func<System::SharedPtr<Player>, bool>>(System::Delegate<bool(System::SharedPtr<Player>)>(&TriggerSpikes::UpSafeBlockCheck, this))));
            break;
        
        case Celeste::TriggerSpikes::Directions::Down:
            this->tentacleTextures = GFX::Game->GetAtlasSubtextures(u"danger/triggertentacle/wiggle_v");
            this->outwards = Microsoft::Xna::Framework::Vector2(0.f, 1.f);
            Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)size, 4.f, 0.f, 0.f));
            break;
        
        case Celeste::TriggerSpikes::Directions::Left:
            this->tentacleTextures = GFX::Game->GetAtlasSubtextures(u"danger/triggertentacle/wiggle_h");
            this->outwards = Microsoft::Xna::Framework::Vector2(-1.f, 0.f);
            Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(4.f, (float)size, -4.f, 0.f));
            Monocle::Entity::Add(System::MakeObject<SafeGroundBlocker>(nullptr));
            Monocle::Entity::Add(System::MakeObject<LedgeBlocker>(static_cast<System::Func<System::SharedPtr<Player>, bool>>(System::Delegate<bool(System::SharedPtr<Player>)>(&TriggerSpikes::SideSafeBlockCheck, this))));
            break;
        
        case Celeste::TriggerSpikes::Directions::Right:
            this->tentacleTextures = GFX::Game->GetAtlasSubtextures(u"danger/triggertentacle/wiggle_h");
            this->outwards = Microsoft::Xna::Framework::Vector2(1.f, 0.f);
            this->offset = Microsoft::Xna::Framework::Vector2(1.f, 0.f);
            Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(4.f, (float)size, 0.f, 0.f));
            Monocle::Entity::Add(System::MakeObject<SafeGroundBlocker>(nullptr));
            Monocle::Entity::Add(System::MakeObject<LedgeBlocker>(static_cast<System::Func<System::SharedPtr<Player>, bool>>(System::Delegate<bool(System::SharedPtr<Player>)>(&TriggerSpikes::SideSafeBlockCheck, this))));
            break;
        
    }
    Monocle::Entity::Add(this->pc = System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&TriggerSpikes::OnCollide, this)), nullptr, nullptr));
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<StaticMover>(); tmp_0->OnShake = System::Delegate<void(Microsoft::Xna::Framework::Vector2)>(&TriggerSpikes::OnShake, this); tmp_0->SolidChecker = System::Delegate<bool(System::SharedPtr<Solid>)>(static_cast<bool(TriggerSpikes::*)(System::SharedPtr<Solid>)>(&TriggerSpikes::IsRiding), this); tmp_0->JumpThruChecker = System::Delegate<bool(System::SharedPtr<JumpThru>)>(static_cast<bool(TriggerSpikes::*)(System::SharedPtr<JumpThru>)>(&TriggerSpikes::IsRiding), this); return tmp_0; }());
    Monocle::Entity::Add(System::MakeObject<DustEdge>(static_cast<System::Action<>>(System::Delegate<void()>(&TriggerSpikes::RenderSpikes, this))));
    Monocle::Entity::set_Depth(-50);
}

TriggerSpikes::TriggerSpikes(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset, TriggerSpikes::Directions dir)
    : TriggerSpikes(data->Position + offset, TriggerSpikes::GetSize(data, dir), dir)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void TriggerSpikes::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::ArrayPtr<Microsoft::Xna::Framework::Vector3> edgeColors = DustStyles::Get(scene).EdgeColors;
    this->dustTextures = GFX::Game->GetAtlasSubtextures(u"danger/dustcreature/base");
    this->tentacleColors = System::MakeArray<Microsoft::Xna::Framework::Color>(edgeColors->get_Length());
    for (int32_t i = 0; i < this->tentacleColors->get_Length(); i++)
    {
        this->tentacleColors[i] = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color(edgeColors[i]), Microsoft::Xna::Framework::Color::get_DarkSlateBlue(), 0.4f);
    }
    Microsoft::Xna::Framework::Vector2 value(System::Math::Abs(this->outwards.Y), System::Math::Abs(this->outwards.X));
    this->spikes = System::MakeArray<Celeste::TriggerSpikes::SpikeInfo>(this->size / 4);
    for (int32_t j = 0; j < this->spikes->get_Length(); j++)
    {
        this->spikes[j].Parent = System::MakeSharedPtr(this);
        this->spikes[j].Index = j;
        this->spikes[j].WorldPosition = this->Position + value * (float)(2 + j * 4);
        this->spikes[j].ParticleTimerOffset = Calc::NextFloat(Calc::Random, 0.25f);
        this->spikes[j].TextureIndex = Calc::Random->Next(this->dustTextures->get_Count());
        this->spikes[j].DustOutDistance = Calc::Choose(Calc::Random, 3, 4, 6);
        this->spikes[j].TentacleColor = Calc::Random->Next(this->tentacleColors->get_Length());
        this->spikes[j].TentacleFrame = Calc::NextFloat(Calc::Random, (float)this->tentacleTextures->get_Count());
    }
}

void TriggerSpikes::OnShake(Microsoft::Xna::Framework::Vector2 amount)
{
    this->shakeOffset += amount;
}

bool TriggerSpikes::UpSafeBlockCheck(System::SharedPtr<Player> player)
{
    int32_t num = (int32_t)((Facings)8 * player->Facing);
    int32_t num2 = (int32_t)((player->get_Left() + (float)num - Monocle::Entity::get_Left()) / 4.f);
    int32_t num3 = (int32_t)((player->get_Right() + (float)num - Monocle::Entity::get_Left()) / 4.f);
    if (num3 < 0 || num2 >= this->spikes->get_Length())
    {
        return false;
    }
    num2 = System::Math::Max(num2, 0);
    num3 = System::Math::Min(num3, this->spikes->get_Length() - 1);
    for (int32_t i = num2; i <= num3; i++)
    {
        if (this->spikes[i].Lerp >= 1.f)
        {
            return true;
        }
    }
    return false;
}

bool TriggerSpikes::SideSafeBlockCheck(System::SharedPtr<Player> player)
{
    int32_t num = (int32_t)((player->get_Top() - Monocle::Entity::get_Top()) / 4.f);
    int32_t num2 = (int32_t)((player->get_Bottom() - Monocle::Entity::get_Top()) / 4.f);
    if (num2 < 0 || num >= this->spikes->get_Length())
    {
        return false;
    }
    num = System::Math::Max(num, 0);
    num2 = System::Math::Min(num2, this->spikes->get_Length() - 1);
    for (int32_t i = num; i <= num2; i++)
    {
        if (this->spikes[i].Lerp >= 1.f)
        {
            return true;
        }
    }
    return false;
}

void TriggerSpikes::OnCollide(System::SharedPtr<Player> player)
{
    int32_t num;
    int32_t num2;
    this->GetPlayerCollideIndex(player, num, num2);
    if (num2 < 0 || num >= this->spikes->get_Length())
    {
        return;
    }
    num = System::Math::Max(num, 0);
    num2 = System::Math::Min(num2, this->spikes->get_Length() - 1);
    int32_t num3 = num;
    while (num3 <= num2 && !this->spikes[num3].OnPlayer(player, this->outwards))
    {
        num3++;
    }
}

void TriggerSpikes::GetPlayerCollideIndex(System::SharedPtr<Player> player, int32_t& minIndex, int32_t& maxIndex)
{
    minIndex = (maxIndex = -1);
    switch (this->direction)
    {
        case Celeste::TriggerSpikes::Directions::Up:
            if (player->Speed.Y >= 0.f)
            {
                minIndex = (int32_t)((player->get_Left() - Monocle::Entity::get_Left()) / 4.f);
                maxIndex = (int32_t)((player->get_Right() - Monocle::Entity::get_Left()) / 4.f);
                return;
            }
            break;
        
        case Celeste::TriggerSpikes::Directions::Down:
            if (player->Speed.Y <= 0.f)
            {
                minIndex = (int32_t)((player->get_Left() - Monocle::Entity::get_Left()) / 4.f);
                maxIndex = (int32_t)((player->get_Right() - Monocle::Entity::get_Left()) / 4.f);
                return;
            }
            break;
        
        case Celeste::TriggerSpikes::Directions::Left:
            if (player->Speed.X >= 0.f)
            {
                minIndex = (int32_t)((player->get_Top() - Monocle::Entity::get_Top()) / 4.f);
                maxIndex = (int32_t)((player->get_Bottom() - Monocle::Entity::get_Top()) / 4.f);
                return;
            }
            break;
        
        case Celeste::TriggerSpikes::Directions::Right:
            if (player->Speed.X <= 0.f)
            {
                minIndex = (int32_t)((player->get_Top() - Monocle::Entity::get_Top()) / 4.f);
                maxIndex = (int32_t)((player->get_Bottom() - Monocle::Entity::get_Top()) / 4.f);
            }
            break;
        
        default: 
            return;
        
    }
}

bool TriggerSpikes::PlayerCheck(int32_t spikeIndex)
{
    System::SharedPtr<Player> player = Monocle::Entity::CollideFirst<System::SharedPtr<Player> >();
    if (player != nullptr)
    {
        int32_t num;
        int32_t num2;
        this->GetPlayerCollideIndex(player, num, num2);
        return num <= spikeIndex + 1 && num2 >= spikeIndex - 1;
    }
    return false;
}

int32_t TriggerSpikes::GetSize(System::SharedPtr<EntityData> data, TriggerSpikes::Directions dir)
{
    if (dir > Celeste::TriggerSpikes::Directions::Down)
    {
        int32_t num = dir - Celeste::TriggerSpikes::Directions::Left;
        return data->Height;
    }
    return data->Width;
}

void TriggerSpikes::Update()
{
    Monocle::Entity::Update();
    for (int32_t i = 0; i < this->spikes->get_Length(); i++)
    {
        this->spikes[i].Update();
    }
}

void TriggerSpikes::Render()
{
    Monocle::Entity::Render();
    Microsoft::Xna::Framework::Vector2 vector(System::Math::Abs(this->outwards.Y), System::Math::Abs(this->outwards.X));
    int32_t count = this->tentacleTextures->get_Count();
    Microsoft::Xna::Framework::Vector2 one = Microsoft::Xna::Framework::Vector2::get_One();
    Microsoft::Xna::Framework::Vector2 justify(0.f, 0.5f);
    if (this->direction == Celeste::TriggerSpikes::Directions::Left)
    {
        one.X = -1.f;
    }
    else if (this->direction == Celeste::TriggerSpikes::Directions::Up)
    {
        one.Y = -1.f;
    }
    if (this->direction == Celeste::TriggerSpikes::Directions::Up || this->direction == Celeste::TriggerSpikes::Directions::Down)
    {
        justify = Microsoft::Xna::Framework::Vector2(0.5f, 0.f);
    }
    for (int32_t i = 0; i < this->spikes->get_Length(); i++)
    {
        if (!this->spikes[i].Triggered)
        {
            System::SharedPtr<MTexture> mtexture = this->tentacleTextures->idx_get((int32_t)(System::Math::Modulus(this->spikes[i].TentacleFrame,(float)count)));
            Microsoft::Xna::Framework::Vector2 vector2 = this->Position + vector * (float)(2 + i * 4);
            mtexture->DrawJustified(vector2 + vector, justify, Microsoft::Xna::Framework::Color::get_Black(), one, 0.f);
            mtexture->DrawJustified(vector2, justify, this->tentacleColors[this->spikes[i].TentacleColor], one, 0.f);
        }
    }
    this->RenderSpikes();
}

void TriggerSpikes::RenderSpikes()
{
    Microsoft::Xna::Framework::Vector2 value(System::Math::Abs(this->outwards.Y), System::Math::Abs(this->outwards.X));
    for (int32_t i = 0; i < this->spikes->get_Length(); i++)
    {
        if (this->spikes[i].Triggered)
        {
            System::SharedPtr<MTexture> mtexture = this->dustTextures->idx_get(this->spikes[i].TextureIndex);
            Microsoft::Xna::Framework::Vector2 position = this->Position + this->outwards * (-4.f + this->spikes[i].Lerp * (float)this->spikes[i].DustOutDistance) + value * (float)(2 + i * 4);
            mtexture->DrawCentered(position, Microsoft::Xna::Framework::Color::get_White(), 0.5f * this->spikes[i].Lerp, this->spikes[i].TextureRotation);
        }
    }
}

bool TriggerSpikes::IsRiding(System::SharedPtr<Solid> solid)
{
    switch (this->direction)
    {
        case Celeste::TriggerSpikes::Directions::Up:
            return Monocle::Entity::CollideCheckOutside(solid, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
        
        case Celeste::TriggerSpikes::Directions::Down:
            return Monocle::Entity::CollideCheckOutside(solid, this->Position - Microsoft::Xna::Framework::Vector2::get_UnitY());
        
        case Celeste::TriggerSpikes::Directions::Left:
            return Monocle::Entity::CollideCheckOutside(solid, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX());
        
        case Celeste::TriggerSpikes::Directions::Right:
            return Monocle::Entity::CollideCheckOutside(solid, this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX());
        
        default: 
            return false;
        
    }
}

bool TriggerSpikes::IsRiding(System::SharedPtr<JumpThru> jumpThru)
{
    TriggerSpikes::Directions directions = this->direction;
    return directions == Celeste::TriggerSpikes::Directions::Up && Monocle::Entity::CollideCheck(jumpThru, this->Position + Microsoft::Xna::Framework::Vector2::get_UnitY());
}

TriggerSpikes::~TriggerSpikes()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TriggerSpikes::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::TriggerSpikes::direction", this->direction);
    result.Add("Celeste::TriggerSpikes::outwards", this->outwards);
    result.Add("Celeste::TriggerSpikes::offset", this->offset);
    result.Add("Celeste::TriggerSpikes::pc", this->pc);
    result.Add("Celeste::TriggerSpikes::shakeOffset", this->shakeOffset);
    result.Add("Celeste::TriggerSpikes::spikes", this->spikes);
    result.Add("Celeste::TriggerSpikes::dustTextures", this->dustTextures);
    result.Add("Celeste::TriggerSpikes::tentacleTextures", this->tentacleTextures);
    result.Add("Celeste::TriggerSpikes::tentacleColors", this->tentacleColors);
}
#endif

} // namespace Celeste
