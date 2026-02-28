#include "FloatingDebris.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/array.h>
#include <system/action.h>
#include <cstdint>

#include "PlayerCollider.h"
#include "Player.h"
#include "Monocle/SineWave.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3516717578u, ::Celeste::FloatingDebris, ThisTypeBaseTypesInfo);

FloatingDebris::FloatingDebris(Microsoft::Xna::Framework::Vector2 position) : Entity(position), rotateSpeed(0)
    , accelMult(1.f)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->start = this->Position;
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>(12.f, 12.f, -6.f, -6.f));
    Monocle::Entity::set_Depth(-5);
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"scenery/debris");
    System::SharedPtr<MTexture> texture = System::MakeObject<MTexture>(mtexture, Calc::Random->Next(mtexture->get_Width() / 8) * 8, 0, 8, 8);
    this->image = System::MakeObject<Image>(texture);
    this->image->CenterOrigin();
    Monocle::Entity::Add(this->image);
    this->rotateSpeed = (float)(Calc::Choose(Calc::Random, System::MakeArray<int32_t>({-2, -1, 0, 0, 0, 0, 0, 0, 0, 1, 2})) * 40) * 0.017453292f;
    Monocle::Entity::Add(this->sine = System::MakeObject<SineWave>(0.4f, 0.f));
    this->sine->Randomize();
    this->image->set_Y(this->sine->get_Value() * 2.f);
    Monocle::Entity::Add(System::MakeObject<PlayerCollider>(static_cast<System::Action<System::SharedPtr<Player>>>(System::Delegate<void(System::SharedPtr<Player>)>(&FloatingDebris::OnPlayer, this)), nullptr, nullptr));
}

FloatingDebris::FloatingDebris(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : FloatingDebris(data->Position + offset)
{
}

void FloatingDebris::Update()
{
    Monocle::Entity::Update();
    if (this->pushOut != Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        this->Position += this->pushOut * Engine::get_DeltaTime();
        this->pushOut = Calc::Approach(this->pushOut, Microsoft::Xna::Framework::Vector2::get_Zero(), 64.f * this->accelMult * Engine::get_DeltaTime());
    }
    else
    {
        this->accelMult = 1.f;
        this->Position = Calc::Approach(this->Position, this->start, 6.f * Engine::get_DeltaTime());
    }
    this->image->Rotation += this->rotateSpeed * Engine::get_DeltaTime();
    this->image->set_Y(this->sine->get_Value() * 2.f);
}

void FloatingDebris::OnPlayer(System::SharedPtr<Player> player)
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::SafeNormalize((this->Position - player->get_Center()), player->Speed.Length() * 0.2f);
    if (vector.LengthSquared() > this->pushOut.LengthSquared())
    {
        this->pushOut = vector;
    }
    this->accelMult = 1.f;
}

void FloatingDebris::OnExplode(Microsoft::Xna::Framework::Vector2 from)
{
    this->pushOut = Calc::SafeNormalize((this->Position - from), 160.f);
    this->accelMult = 4.f;
}

FloatingDebris::~FloatingDebris()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FloatingDebris::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::FloatingDebris::start", this->start);
    result.Add("Celeste::FloatingDebris::image", this->image);
    result.Add("Celeste::FloatingDebris::sine", this->sine);
    result.Add("Celeste::FloatingDebris::pushOut", this->pushOut);
}
#endif

} // namespace Celeste
