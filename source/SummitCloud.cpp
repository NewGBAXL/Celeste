#include "SummitCloud.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <functional>

#include "Monocle/SineWave.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2109764927u, ::Celeste::SummitCloud, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 SummitCloud::get_RenderPosition()
{
    Microsoft::Xna::Framework::Vector2 value = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position + Microsoft::Xna::Framework::Vector2(160.f, 90.f);
    Microsoft::Xna::Framework::Vector2 value2 = this->Position + Microsoft::Xna::Framework::Vector2(128.f, 64.f) / 2.f - value;
    return this->Position + value2 * (0.1f + this->diff);
}

void SummitCloud::_anonymous_method_0(System::SharedPtr<SummitCloud> self, float f)
{
    this->image->set_Y(f * 8.f);
}

SummitCloud::SummitCloud(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), diff(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-10550);
    this->diff = Calc::Range(Calc::Random, 0.1f, 0.2f);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(u"scenery/summitclouds/cloud");
    this->image = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures));
    this->image->CenterOrigin();
    this->image->Scale.X = (float)Calc::Choose(Calc::Random, -1, 1);
    Monocle::Entity::Add(this->image);
    System::SharedPtr<SineWave> sineWave = System::MakeObject<SineWave>(Calc::Range(Calc::Random, 0.05f, 0.15f), 0.f);
    sineWave->Randomize();
    sineWave->OnUpdate = std::bind(&SummitCloud::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1);
    Monocle::Entity::Add(sineWave);
}

void SummitCloud::Render()
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position = this->get_RenderPosition();
    Monocle::Entity::Render();
    this->Position = position;
}

SummitCloud::~SummitCloud()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SummitCloud::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SummitCloud::image", this->image);
}
#endif

} // namespace Celeste
