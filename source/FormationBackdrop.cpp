#include "FormationBackdrop.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <cstdint>

#include "WindSnowFG.h"
#include "Tags.h"
#include "Snow.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3792555678u, ::Celeste::FormationBackdrop, ThisTypeBaseTypesInfo);

FormationBackdrop::FormationBackdrop() : Display(false), Alpha(1.f), wasDisplayed(false), fade(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::FrozenUpdate) | BitTag::to_Int32(Tags::Global)));
    Monocle::Entity::set_Depth(-1999900);
}

void FormationBackdrop::Update()
{
    this->fade = Calc::Approach(this->fade, (float)(this->Display ? 1 : 0), Engine::get_RawDeltaTime() * 3.f);
    if (this->Display)
    {
        this->wasDisplayed = true;
    }
    if (this->wasDisplayed)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
        System::SharedPtr<Snow> snow = level->Foreground->Get<System::SharedPtr<Snow> >();
        if (snow != nullptr)
        {
            snow->Alpha = 1.f - this->fade;
        }
        System::SharedPtr<WindSnowFG> windSnowFG = level->Foreground->Get<System::SharedPtr<WindSnowFG> >();
        if (windSnowFG != nullptr)
        {
            windSnowFG->Alpha = 1.f - this->fade;
        }
        if (this->fade <= 0.f)
        {
            this->wasDisplayed = false;
        }
    }
    Monocle::Entity::Update();
}

void FormationBackdrop::Render()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (this->fade > 0.f)
    {
        Draw::Rect(level->Camera->Left - 1.f, level->Camera->Top - 1.f, 322.f, 182.f, Microsoft::Xna::Framework::Color::get_Black() * this->fade * this->Alpha * 0.85f);
    }
}

FormationBackdrop::~FormationBackdrop()
{
}

} // namespace Celeste
