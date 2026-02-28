#include "PowerSourceNumber.h"

#include <system/scope_guard.h>

#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2298216416u, ::Celeste::PowerSourceNumber, ThisTypeBaseTypesInfo);

PowerSourceNumber::PowerSourceNumber(Microsoft::Xna::Framework::Vector2 position, int32_t index, bool gotCollectables)
    : ease(0), timer(0), gotKey(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = position;
    Monocle::Entity::set_Depth(-10010);
    Monocle::Entity::Add(this->image = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/powersource_numbers/1")));
    Monocle::Entity::Add(this->glow = System::MakeObject<Image>(GFX::Game->idx_get(u"scenery/powersource_numbers/1_glow")));
    this->glow->Color = Microsoft::Xna::Framework::Color::get_Transparent();
    this->gotKey = gotCollectables;
}

void PowerSourceNumber::Update()
{
    Monocle::Entity::Update();
    if ((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session->GetFlag(u"disable_lightning") && !this->gotKey)
    {
        this->timer += Engine::get_DeltaTime();
        this->ease = Calc::Approach(this->ease, 1.f, Engine::get_DeltaTime() * 4.f);
        this->glow->Color = Microsoft::Xna::Framework::Color::get_White() * this->ease * Calc::SineMap(this->timer * 2.f, 0.5f, 0.9f);
    }
}

PowerSourceNumber::~PowerSourceNumber()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PowerSourceNumber::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::PowerSourceNumber::image", this->image);
    result.Add("Celeste::PowerSourceNumber::glow", this->glow);
}
#endif

} // namespace Celeste
