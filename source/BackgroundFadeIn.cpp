#include "BackgroundFadeIn.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <cstdint>

#include "Tags.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/BitTag.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1267667512u, ::Celeste::BackgroundFadeIn, ThisTypeBaseTypesInfo);

BackgroundFadeIn::BackgroundFadeIn(Microsoft::Xna::Framework::Color color, float delay, float duration) : Duration(0)
    , Delay(0), Percent(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::Persistent) | BitTag::to_Int32(Tags::TransitionUpdate)));
    Monocle::Entity::set_Depth(10100);
    this->Color = color;
    this->Delay = delay;
    this->Duration = duration;
    this->Percent = 0.f;
}

void BackgroundFadeIn::Update()
{
    if (this->Delay <= 0.f)
    {
        if (this->Percent >= 1.f)
        {
            Monocle::Entity::RemoveSelf();
        }
        this->Percent += Engine::get_DeltaTime() / this->Duration;
    }
    else
    {
        this->Delay -= Engine::get_DeltaTime();
    }
    Monocle::Entity::Update();
}

void BackgroundFadeIn::Render()
{
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
    Draw::Rect(position.X - 10.f, position.Y - 10.f, 340.f, 200.f, this->Color * (1.f - this->Percent));
}

BackgroundFadeIn::~BackgroundFadeIn()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void BackgroundFadeIn::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::BackgroundFadeIn::Color", this->Color);
}
#endif

} // namespace Celeste
