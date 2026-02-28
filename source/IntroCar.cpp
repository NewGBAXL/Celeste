#include "IntroCar.h"

#include <system/scope_guard.h>

#include "Platform.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/ColliderList.h"
#include "Monocle/Collider.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "IntroPavement.h"
#include "IntroCarBarrier.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1263249681u, ::Celeste::IntroCar, ThisTypeBaseTypesInfo);

IntroCar::IntroCar(Microsoft::Xna::Framework::Vector2 position) : JumpThru(position, 25, true), startY(0)
    , didHaveRider(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->startY = position.Y;
    Celeste::JumpThru::set_Depth(1);
    Monocle::Entity::Add(this->bodySprite = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/car/body")));
    this->bodySprite->Origin = Microsoft::Xna::Framework::Vector2(this->bodySprite->get_Width() / 2.f, this->bodySprite->get_Height());
    System::SharedPtr<Monocle::Hitbox> hitbox = System::MakeObject<Monocle::Hitbox>(25.f, 4.f, -15.f, -17.f);
    System::SharedPtr<Monocle::Hitbox> hitbox2 = System::MakeObject<Monocle::Hitbox>(19.f, 4.f, 8.f, -11.f);
    Celeste::JumpThru::set_Collider(System::MakeObject<ColliderList>(System::MakeArray<System::SharedPtr<Monocle::Collider>>({hitbox, hitbox2})));
    this->SurfaceSoundIndex = 2;
}

IntroCar::IntroCar(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : IntroCar(data->Position + offset)
{
}

void IntroCar::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<Image> image = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/car/wheels"));
    image->Origin = Microsoft::Xna::Framework::Vector2(image->get_Width() / 2.f, image->get_Height());
    this->wheels = System::MakeObject<Entity>(this->Position);
    this->wheels->Add(image);
    this->wheels->set_Depth(3);
    scene->Add(this->wheels);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
    if (level->Session->Area->ID == 0)
    {
        level->Add([&]{ auto tmp_0 = System::MakeObject<IntroPavement>(Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Left(), Celeste::JumpThru::get_Y()), (int32_t)(Celeste::JumpThru::get_X() - (float)level->get_Bounds().get_Left() - 48.f)); tmp_0->set_Depth(-10001); return tmp_0; }());
        level->Add(System::MakeObject<IntroCarBarrier>(this->Position + Microsoft::Xna::Framework::Vector2(32.f, 0.f), -10, Microsoft::Xna::Framework::Color::get_White()));
        level->Add(System::MakeObject<IntroCarBarrier>(this->Position + Microsoft::Xna::Framework::Vector2(41.f, 0.f), 5, Microsoft::Xna::Framework::Color::get_DarkGray()));
    }
}

void IntroCar::Update()
{
    bool flag = Celeste::JumpThru::HasRider();
    if (Celeste::JumpThru::get_Y() > this->startY && (!flag || Celeste::JumpThru::get_Y() > this->startY + 1.f))
    {
        float moveV = -10.f * Engine::get_DeltaTime();
        Celeste::Platform::MoveV(moveV);
    }
    if (Celeste::JumpThru::get_Y() <= this->startY && !this->didHaveRider && flag)
    {
        Celeste::Platform::MoveV(2.f);
    }
    if (this->didHaveRider && !flag)
    {
        Audio::Play(u"event:/game/00_prologue/car_up", this->Position);
    }
    this->didHaveRider = flag;
    Celeste::Platform::Update();
}

int32_t IntroCar::GetLandSoundIndex(System::SharedPtr<Monocle::Entity> entity)
{
    Audio::Play(u"event:/game/00_prologue/car_down", this->Position);
    return -1;
}

IntroCar::~IntroCar()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void IntroCar::GetSharedMembers(System::Object::shared_members_type& result) const
{
    JumpThru::GetSharedMembers(result);
    
    result.Add("Celeste::IntroCar::bodySprite", this->bodySprite);
    result.Add("Celeste::IntroCar::wheels", this->wheels);
}
#endif

} // namespace Celeste
