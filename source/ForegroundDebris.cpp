#include "ForegroundDebris.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/details/lambda_capture_holder.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/action.h>
#include <functional>
#include <cstdint>

#include "Monocle/SineWave.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1680841831u, ::Celeste::ForegroundDebris, ThisTypeBaseTypesInfo);

ForegroundDebris::ForegroundDebris(Microsoft::Xna::Framework::Vector2 position) : Entity(position), parallax(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->start = this->Position;
    Monocle::Entity::set_Depth(-999900);
    System::String key = System::String(u"scenery/fgdebris/") + Calc::Choose(Calc::Random, u"rock_a", u"rock_b");
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(key);
    atlasSubtextures->Reverse();
    
    {
        auto texture_enumerator = (atlasSubtextures)->GetEnumerator();
        while (texture_enumerator->MoveNext())
        {
            auto&& texture = texture_enumerator->get_Current();
            
            System::Details::LambdaCaptureHolder<System::SharedPtr<Image>> _lch_img = System::MakeObject<Image>(texture);
            System::SharedPtr<Image> &img = _lch_img.GetCapture();
            img->CenterOrigin();
            Monocle::Entity::Add(img);
            System::Details::LambdaCaptureHolder<System::SharedPtr<SineWave>> _lch_sine = System::MakeObject<SineWave>(0.4f, 0.f);
            System::SharedPtr<SineWave> &sine = _lch_sine.GetCapture();
            sine->Randomize();
            sine->OnUpdate = System::Action<float>(static_cast<std::function<void(float f)>>([_lch_img, &img, _lch_sine, &sine](float f) -> void
            {
                img->set_Y(sine->get_Value() * 2.f);
            })).template AddHeldVariable<System::Action<float>>("img", img).template AddHeldVariable<System::Action<float>>("sine", sine);
            Monocle::Entity::Add(sine);
        }
    }
    this->parallax = 0.05f + Calc::NextFloat(Calc::Random, 0.08f);
}

ForegroundDebris::ForegroundDebris(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : ForegroundDebris(data->Position + offset)
{
}

void ForegroundDebris::Render()
{
    Microsoft::Xna::Framework::Vector2 value = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Camera->Position + Microsoft::Xna::Framework::Vector2(320.f, 180.f) / 2.f - this->start;
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position -= value * this->parallax;
    Monocle::Entity::Render();
    this->Position = position;
}

ForegroundDebris::~ForegroundDebris()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ForegroundDebris::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ForegroundDebris::start", this->start);
}
#endif

} // namespace Celeste
