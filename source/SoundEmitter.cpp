#include "SoundEmitter.h"

#include <system/scope_guard.h>

#include "Tags.h"
#include "SoundSource.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/BitTag.h"
#include "LevelEndingHook.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2621731656u, ::Celeste::SoundEmitter, ThisTypeBaseTypesInfo);

System::SharedPtr<SoundSource> SoundEmitter::get_Source()
{
    return pr_Source;
}

void SoundEmitter::set_Source(System::SharedPtr<SoundSource> value)
{
    pr_Source = value;
}

System::SharedPtr<SoundEmitter> SoundEmitter::Play(System::String sfx)
{
    System::SharedPtr<SoundEmitter> soundEmitter = SoundEmitter::MakeObject(sfx);
    Engine::get_Scene()->Add(soundEmitter);
    return soundEmitter;
}

System::SharedPtr<SoundEmitter> SoundEmitter::Play(System::String sfx, System::SharedPtr<Monocle::Entity> follow, System::Nullable<Microsoft::Xna::Framework::Vector2> offset /* = nullptr*/)
{
    System::SharedPtr<SoundEmitter> soundEmitter = SoundEmitter::MakeObject(sfx, follow, (offset != nullptr) ? offset.get_Value() : Microsoft::Xna::Framework::Vector2::get_Zero());
    Engine::get_Scene()->Add(soundEmitter);
    return soundEmitter;
}

SoundEmitter::SoundEmitter(System::String sfx)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->set_Source(System::MakeObject<SoundSource>()));
    this->get_Source()->Play(sfx, nullptr, 0.f);
    this->get_Source()->DisposeOnTransition = false;
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::Persistent) | BitTag::to_Int32(Tags::TransitionUpdate)));
    Monocle::Entity::Add(System::MakeObject<LevelEndingHook>(static_cast<System::Action<>>(System::Delegate<void()>(&SoundEmitter::OnLevelEnding, this))));
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(SoundEmitter, CODEPORTING_ARGS(System::String sfx), CODEPORTING_ARGS(sfx));

SoundEmitter::SoundEmitter(System::String sfx, System::SharedPtr<Monocle::Entity> follow, Microsoft::Xna::Framework::Vector2 offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->set_Source(System::MakeObject<SoundSource>()));
    this->Position = follow->Position + offset;
    this->get_Source()->Play(sfx, nullptr, 0.f);
    this->get_Source()->DisposeOnTransition = false;
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::Persistent) | BitTag::to_Int32(Tags::TransitionUpdate)));
    Monocle::Entity::Add(System::MakeObject<LevelEndingHook>(static_cast<System::Action<>>(System::Delegate<void()>(&SoundEmitter::OnLevelEnding, this))));
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(SoundEmitter, CODEPORTING_ARGS(System::String sfx, System::SharedPtr<Monocle::Entity> follow, Microsoft::Xna::Framework::Vector2 offset), CODEPORTING_ARGS(sfx,follow,offset));

void SoundEmitter::Update()
{
    Monocle::Entity::Update();
    if (!this->get_Source()->get_Playing())
    {
        Monocle::Entity::RemoveSelf();
    }
}

void SoundEmitter::OnLevelEnding()
{
    this->get_Source()->Stop(true);
}

SoundEmitter::~SoundEmitter()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SoundEmitter::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SoundEmitter::pr_Source", this->pr_Source);
}
#endif

} // namespace Celeste
