#include "LevelUpEffect.h"

#include <system/scope_guard.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3819986023u, ::Celeste::LevelUpEffect, ThisTypeBaseTypesInfo);

void LevelUpEffect::_anonymous_method_0(System::SharedPtr<LevelUpEffect> self, System::String anim)
{
    Monocle::Entity::RemoveSelf();
}

void LevelUpEffect::_anonymous_method_1(System::SharedPtr<LevelUpEffect> self, System::String anim)
{
    if (this->sprite->get_CurrentAnimationFrame() == 20)
    {
        Audio::Play(u"event:/game/06_reflection/hug_levelup_text_out");
    }
}

LevelUpEffect::LevelUpEffect(Microsoft::Xna::Framework::Vector2 position) : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-1000000);
    Audio::Play(u"event:/game/06_reflection/hug_levelup_text_in", this->Position);
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"player_level_up"));
    this->sprite->OnLastFrame = std::bind(&LevelUpEffect::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    this->sprite->OnFrameChange = std::bind(&LevelUpEffect::_anonymous_method_1, this, System::MakeSharedPtr(this), std::placeholders::_1);
    this->sprite->Play(u"levelUp", false, false);
}

LevelUpEffect::~LevelUpEffect()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LevelUpEffect::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::LevelUpEffect::sprite", this->sprite);
}
#endif

} // namespace Celeste
