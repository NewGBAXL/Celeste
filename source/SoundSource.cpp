#include "SoundSource.h"

#include <system/scope_guard.h>

#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Draw.h"
#include "FMOD/Studio/PLAYBACK_STATE.h"
#include "FMOD/Studio/EventInstance.h"
#include "FMOD/Studio/EventDescription.h"
#include "FMOD/RESULT.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3620613345u, ::Celeste::SoundSource, ThisTypeBaseTypesInfo);

bool SoundSource::get_Playing()
{
    return pr_Playing;
}

void SoundSource::set_Playing(bool value)
{
    pr_Playing = value;
}

bool SoundSource::get_Is3D()
{
    return this->is3D;
}

bool SoundSource::get_IsOneshot()
{
    return this->isOneshot;
}

bool SoundSource::get_InstancePlaying()
{
    if (this->instance != nullptr)
    {
        PLAYBACK_STATE playback_STATE;
        this->instance->getPlaybackState(playback_STATE);
        if (playback_STATE == FMOD::Studio::PLAYBACK_STATE::PLAYING || playback_STATE == FMOD::Studio::PLAYBACK_STATE::STARTING || playback_STATE == FMOD::Studio::PLAYBACK_STATE::SUSTAINING)
        {
            return true;
        }
    }
    return false;
}

SoundSource::SoundSource() : Component(true, false), pr_Playing(false)
    , Position(Microsoft::Xna::Framework::Vector2::get_Zero()), DisposeOnTransition(true), RemoveOnOneshotEnd(false)
    , is3D(false), isOneshot(false)
{
}

SoundSource::SoundSource(System::String path) : SoundSource()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Play(path, nullptr, 0.f);
}

SoundSource::SoundSource(Microsoft::Xna::Framework::Vector2 offset, System::String path) : SoundSource()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = offset;
    this->Play(path, nullptr, 0.f);
}

void SoundSource::Added(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Added(entity);
    this->UpdateSfxPosition();
}

System::SharedPtr<SoundSource> SoundSource::Play(System::String path, System::String param /* = nullptr*/, float value /* = 0.f*/)
{
    this->Stop(true);
    this->EventName = path;
    System::SharedPtr<EventDescription> eventDescription = Audio::GetEventDescription(path);
    if (eventDescription != nullptr)
    {
        eventDescription->createInstance(this->instance);
        eventDescription->is3D(this->is3D);
        eventDescription->isOneshot(this->isOneshot);
    }
    if (this->instance != nullptr)
    {
        if (this->is3D)
        {
            Microsoft::Xna::Framework::Vector2 vector = this->Position;
            if (Monocle::Component::get_Entity() != nullptr)
            {
                vector += Monocle::Component::get_Entity()->Position;
            }
            Audio::Position(this->instance, vector);
        }
        if (param != nullptr)
        {
            this->instance->setParameterValue(param, value);
        }
        this->instance->start();
        this->set_Playing(true);
    }
    return System::MakeSharedPtr(this);
}

System::SharedPtr<SoundSource> SoundSource::Param(System::String param, float value)
{
    if (this->instance != nullptr)
    {
        this->instance->setParameterValue(param, value);
    }
    return System::MakeSharedPtr(this);
}

System::SharedPtr<SoundSource> SoundSource::Pause()
{
    if (this->instance != nullptr)
    {
        this->instance->setPaused(true);
    }
    this->set_Playing(false);
    return System::MakeSharedPtr(this);
}

System::SharedPtr<SoundSource> SoundSource::Resume()
{
    if (this->instance != nullptr)
    {
        bool flag;
        this->instance->getPaused(flag);
        if (flag)
        {
            this->instance->setPaused(false);
            this->set_Playing(true);
        }
    }
    return System::MakeSharedPtr(this);
}

System::SharedPtr<SoundSource> SoundSource::Stop(bool allowFadeout /* = true*/)
{
    Audio::Stop(this->instance, allowFadeout);
    this->instance.reset();
    this->set_Playing(false);
    return System::MakeSharedPtr(this);
}

void SoundSource::UpdateSfxPosition()
{
    if (this->is3D && this->instance != nullptr)
    {
        Microsoft::Xna::Framework::Vector2 vector = this->Position;
        if (Monocle::Component::get_Entity() != nullptr)
        {
            vector += Monocle::Component::get_Entity()->Position;
        }
        Audio::Position(this->instance, vector);
    }
}

void SoundSource::Update()
{
    this->UpdateSfxPosition();
    if (this->isOneshot && this->instance != nullptr)
    {
        PLAYBACK_STATE playback_STATE;
        this->instance->getPlaybackState(playback_STATE);
        if (playback_STATE == FMOD::Studio::PLAYBACK_STATE::STOPPED)
        {
            this->instance->release();
            this->instance.reset();
            this->set_Playing(false);
            if (this->RemoveOnOneshotEnd)
            {
                Monocle::Component::RemoveSelf();
            }
        }
    }
}

void SoundSource::EntityRemoved(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Component::EntityRemoved(scene);
    this->Stop(true);
}

void SoundSource::Removed(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Removed(entity);
    this->Stop(true);
}

void SoundSource::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Component::SceneEnd(scene);
    this->Stop(false);
}

void SoundSource::DebugRender(System::SharedPtr<Monocle::Camera> camera)
{
    Microsoft::Xna::Framework::Vector2 vector = this->Position;
    if (Monocle::Component::get_Entity() != nullptr)
    {
        vector += Monocle::Component::get_Entity()->Position;
    }
    if (this->instance != nullptr && this->get_Playing())
    {
        Draw::Circle(vector, 4.f + System::Math::Modulus(Monocle::Component::get_Scene()->RawTimeActive * 2.f,1.f) * 16.f, Microsoft::Xna::Framework::Color::get_BlueViolet(), 16);
    }
    Draw::HollowRect(vector.X - 2.f, vector.Y - 2.f, 4.f, 4.f, Microsoft::Xna::Framework::Color::get_BlueViolet());
}

SoundSource::~SoundSource()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SoundSource::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::SoundSource::Position", this->Position);
    result.Add("Celeste::SoundSource::instance", this->instance);
}
#endif

} // namespace Celeste
