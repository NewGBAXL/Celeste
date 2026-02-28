#include "MusicFadeTrigger.h"

#include <system/scope_guard.h>

#include "Player.h"
#include "Monocle/Calc.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(258458624u, ::Celeste::MusicFadeTrigger, ThisTypeBaseTypesInfo);

MusicFadeTrigger::MusicFadeTrigger(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Trigger(data, offset), LeftToRight(false), FadeA(0), FadeB(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->LeftToRight = (data->Attr(u"direction", u"leftToRight") == u"leftToRight");
    this->FadeA = data->Float(u"fadeA", 0.f);
    this->FadeB = data->Float(u"fadeB", 1.f);
    this->Parameter = data->Attr(u"parameter", u"");
}

void MusicFadeTrigger::OnStay(System::SharedPtr<Player> player)
{
    float value;
    if (this->LeftToRight)
    {
        value = Calc::ClampedMap(player->get_Center().X, Celeste::Trigger::get_Left(), Celeste::Trigger::get_Right(), this->FadeA, this->FadeB);
    }
    else
    {
        value = Calc::ClampedMap(player->get_Center().Y, Celeste::Trigger::get_Top(), Celeste::Trigger::get_Bottom(), this->FadeA, this->FadeB);
    }
    if (System::String::IsNullOrEmpty(this->Parameter))
    {
        Audio::SetMusicParam(u"fade", value);
        return;
    }
    Audio::SetMusicParam(this->Parameter, value);
}

MusicFadeTrigger::~MusicFadeTrigger()
{
}

} // namespace Celeste
