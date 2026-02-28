#include "AnimatedTilesBank.h"

#include <system/collections/list.h>
#include <system/collections/dictionary.h>

#include "Monocle/MTexture.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1243167087u, ::Celeste::AnimatedTilesBank::Animation, ThisTypeBaseTypesInfo);

AnimatedTilesBank::Animation::Animation() : ID(0), Delay(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AnimatedTilesBank::Animation::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AnimatedTilesBank::Animation::Offset", this->Offset);
    result.Add("Celeste::AnimatedTilesBank::Animation::Origin", this->Origin);
    result.Add("Celeste::AnimatedTilesBank::Animation::Frames", this->Frames);
}
#endif


RTTI_INFO_IMPL_HASH(1754419317u, ::Celeste::AnimatedTilesBank, ThisTypeBaseTypesInfo);

void AnimatedTilesBank::Add(System::String name, float delay, Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Vector2 origin, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> textures)
{
    AnimatedTilesBank::Animation animation = [&]{ Celeste::AnimatedTilesBank::Animation tmp_0; tmp_0.Name = name; tmp_0.Delay = delay; tmp_0.Offset = offset; tmp_0.Origin = origin; tmp_0.Frames = textures->ToArray(); return tmp_0; }();
    animation.ID = this->Animations->get_Count();
    this->Animations->Add(animation);
    this->AnimationsByName->Add(name, animation);
}

AnimatedTilesBank::AnimatedTilesBank()
    : AnimationsByName(System::MakeObject<System::Collections::Generic::Dictionary<System::String, AnimatedTilesBank::Animation>>())
    , Animations(System::MakeObject<System::Collections::Generic::List<AnimatedTilesBank::Animation>>())
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AnimatedTilesBank::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AnimatedTilesBank::AnimationsByName", this->AnimationsByName);
    result.Add("Celeste::AnimatedTilesBank::Animations", this->Animations);
}
#endif

} // namespace Celeste
