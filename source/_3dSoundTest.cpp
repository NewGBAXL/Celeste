#include "_3dSoundTest.h"

#include <system/scope_guard.h>

#include "SoundSource.h"
#include "Monocle/Scene.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Level.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(930356826u, ::Celeste::_3dSoundTest, ThisTypeBaseTypesInfo);

_3dSoundTest::_3dSoundTest(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sfx = System::MakeObject<SoundSource>());
    this->sfx->Play(u"event:/3d_testing", nullptr, 0.f);
}

void _3dSoundTest::Render()
{
    Draw::Rect(Monocle::Entity::get_X() - 8.f, Monocle::Entity::get_Y() - 8.f, 16.f, 16.f, Microsoft::Xna::Framework::Color::get_Yellow());
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    Draw::HollowRect(Monocle::Entity::get_X() - 320.f, camera->get_Y(), 640.f, 180.f, Microsoft::Xna::Framework::Color::get_Red());
    Draw::HollowRect(Monocle::Entity::get_X() - 160.f, camera->get_Y(), 320.f, 180.f, Microsoft::Xna::Framework::Color::get_Yellow());
    Draw::HollowRect(Monocle::Entity::get_X() - 160.f - 320.f, camera->get_Y(), 960.f, 180.f, Microsoft::Xna::Framework::Color::get_Yellow());
}

_3dSoundTest::~_3dSoundTest()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void _3dSoundTest::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::_3dSoundTest::sfx", this->sfx);
}
#endif

} // namespace Celeste
