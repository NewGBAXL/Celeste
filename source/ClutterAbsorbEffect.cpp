#include "ClutterAbsorbEffect.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/default.h>
#include <system/comparison.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>

#include "Tags.h"
#include "Monocle/Tracker.h"
#include "Monocle/SimpleCurve.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "ClutterSwitch.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4180018894u, ::Celeste::ClutterAbsorbEffect, ThisTypeBaseTypesInfo);

ClutterAbsorbEffect::ClutterAbsorbEffect()
    : cabinets(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ClutterCabinet>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = Microsoft::Xna::Framework::Vector2::get_Zero();
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    Monocle::Entity::set_Depth(-10001);
}

void ClutterAbsorbEffect::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    
    {
        auto entity_enumerator = (this->level->get_Tracker()->GetEntities<System::SharedPtr<ClutterCabinet> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            this->cabinets->Add(System::AsCast<Celeste::ClutterCabinet>(entity));
        }
    }
}

void ClutterAbsorbEffect::FlyClutter(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::MTexture> texture, bool shake, float delay)
{
    System::SharedPtr<Image> image = System::MakeObject<Image>(texture);
    image->Position = position - this->Position;
    image->CenterOrigin();
    Monocle::Entity::Add(image);
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<Coroutine>(this->FlyClutterRoutine(image, shake, delay), true); tmp_0->RemoveOnComplete = true; return tmp_0; }());
}

System::SharedPtr<System::Collections::IEnumerator> ClutterAbsorbEffect::FlyClutterRoutine(System::SharedPtr<Monocle::Image> img, bool shake, float delay)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return delay;
    
    System::SharedPtr<ClutterCabinet> cabinet = Calc::Choose(Calc::Random, this->cabinets);
    Microsoft::Xna::Framework::Vector2 value = cabinet->Position + Microsoft::Xna::Framework::Vector2(8.f);
    Microsoft::Xna::Framework::Vector2 from = img->Position;
    Microsoft::Xna::Framework::Vector2 vector = value + Microsoft::Xna::Framework::Vector2((float)(Calc::Random->Next(16) - 8), (float)(Calc::Random->Next(4) - 2));
    Microsoft::Xna::Framework::Vector2 vector2 = Calc::SafeNormalize((vector - from));
    float num = (vector - from).Length();
    Microsoft::Xna::Framework::Vector2 value2 = Microsoft::Xna::Framework::Vector2(-vector2.Y, vector2.X) * (num / 4.f + Calc::NextFloat(Calc::Random, 40.f)) * (float)(Calc::Chance(Calc::Random, 0.5f) ? -1 : 1);
    SimpleCurve curve(from, vector, (vector + from) / 2.f + value2);
    if (shake)
    {
        for (float time = 0.25f; time > 0.f; time -= Engine::get_DeltaTime())
        {
            img->set_X(from.X + (float)Calc::Random->Next(3) - 1.f);
            img->set_Y(from.Y + (float)Calc::Random->Next(3) - 1.f);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    for (float time = 0.f; time < 1.f; time += Engine::get_DeltaTime())
    {
        img->Position = curve.GetPoint(Ease::CubeInOut(time));
        img->Scale = Microsoft::Xna::Framework::Vector2::get_One() * Ease::CubeInOut(1.f - time * 0.5f);
        if (time > 0.5f && !cabinet->get_Opened())
        {
            cabinet->Open();
        }
        if (this->level->OnInterval(0.25f))
        {
            this->level->ParticlesFG->Emit(ClutterSwitch::P_ClutterFly, img->Position);
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    Monocle::Entity::Remove(img);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void ClutterAbsorbEffect::CloseCabinets()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->CloseCabinetsRoutine(), true));
}

int32_t ClutterAbsorbEffect::_anonymous_method_0(System::SharedPtr<ClutterCabinet> a, System::SharedPtr<ClutterCabinet> b)
{
    if (System::Math::Abs(a->get_Y() - b->get_Y()) < 24.f)
    {
        return System::Math::Sign(a->get_X() - b->get_X());
    }
    return System::Math::Sign(a->get_Y() - b->get_Y());
}

System::SharedPtr<System::Collections::IEnumerator> ClutterAbsorbEffect::CloseCabinetsRoutine()
{
    this->cabinets->Sort(static_cast<System::Comparison<System::SharedPtr<ClutterCabinet>>>(&ClutterAbsorbEffect::_anonymous_method_0), true);
    int32_t i = 0;
    
    {
        auto clutterCabinet_enumerator = (this->cabinets)->GetEnumerator();
        while (clutterCabinet_enumerator->MoveNext())
        {
            auto&& clutterCabinet = clutterCabinet_enumerator->get_Current();
            
            clutterCabinet->Close();
            int32_t num = i;
            i = num + 1;
            if (num % 3 == 0)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return 0.1f;
                
            }
        }
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterCabinet>>::Enumerator> enumerator = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterCabinet>>::Enumerator>>();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

ClutterAbsorbEffect::~ClutterAbsorbEffect()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ClutterAbsorbEffect::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ClutterAbsorbEffect::level", this->level);
    result.Add("Celeste::ClutterAbsorbEffect::cabinets", this->cabinets);
}
#endif

} // namespace Celeste
