#include "OverworldReflectionsFall.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "Snow3D.h"
#include "MountainRenderer.h"
#include "MountainModel.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Maddy3D.h"
#include "Level.h"
#include "HiresSnow.h"
#include "FadeWipe.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3812394382u, ::Celeste::OverworldReflectionsFall, ThisTypeBaseTypesInfo);

OverworldReflectionsFall::OverworldReflectionsFall(System::SharedPtr<Level> returnTo, System::Action<> returnCallback)
    : startCamera(MountainCamera(Microsoft::Xna::Framework::Vector3(-8.f, 12.f, -0.4f), Microsoft::Xna::Framework::Vector3(-2.f, 9.f, -0.5f)))
    , fallCamera(MountainCamera(Microsoft::Xna::Framework::Vector3(-10.f, 6.f, -0.4f), Microsoft::Xna::Framework::Vector3(-4.25f, 1.5f, -1.25f)))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->returnTo = returnTo;
    this->returnCallback = returnCallback;
    Monocle::Scene::Add(this->mountain = System::MakeObject<MountainRenderer>());
    this->mountain->SnapCamera(-1, MountainCamera(this->startCamera.Position + Calc::SafeNormalize((this->startCamera.Target - this->startCamera.Position)) * 2.f, this->startCamera.Target), false);
    Monocle::Scene::Add([&]{ auto tmp_0 = System::MakeObject<HiresSnow>(0.45f); tmp_0->ParticleAlpha = 0.f; return tmp_0; }());
    Monocle::Scene::Add(System::MakeObject<Snow3D>(this->mountain->Model));
    Monocle::Scene::Add(this->maddy = System::MakeObject<Maddy3D>(this->mountain));
    this->maddy->Falling();
    Monocle::Scene::Add(System::MakeObject<Entity>());
}

System::SharedPtr<System::Collections::IEnumerator> OverworldReflectionsFall::Routine()
{
    this->mountain->EaseCamera(-1, this->startCamera, System::Nullable<float>(0.4f), true, false);
    float duration = 4.f;
    this->maddy->Position = this->startCamera.Target;
    int32_t num;
    for (int32_t i = 0; i < 30; i = num + 1)
    {
        this->maddy->Position = this->startCamera.Target + Microsoft::Xna::Framework::Vector3(Calc::Range(Calc::Random, -0.05f, 0.05f), Calc::Range(Calc::Random, -0.05f, 0.05f), Calc::Range(Calc::Random, -0.05f, 0.05f));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.01f;
        
        num = i;
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->maddy->Add(System::MakeObject<Coroutine>(this->MaddyFall(duration + 0.1f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.1f;
    
    this->mountain->EaseCamera(-1, this->fallCamera, System::Nullable<float>(duration), true, false);
    this->mountain->ForceNearFog = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return duration;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    MountainCamera transform(this->fallCamera.Position + this->mountain->Model->Forward * 3.f, this->fallCamera.Target);
    this->mountain->EaseCamera(-1, transform, System::Nullable<float>(0.5f), true, false);
    this->Return();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> OverworldReflectionsFall::MaddyFall(float duration)
{
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / duration)
    {
        this->maddy->Position = Microsoft::Xna::Framework::Vector3::Lerp(this->startCamera.Target, this->fallCamera.Target, p);
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OverworldReflectionsFall::_anonymous_method_0(System::SharedPtr<OverworldReflectionsFall> self)
{
    this->mountain->Dispose();
    if (this->returnTo != nullptr)
    {
        Engine::set_Scene(this->returnTo);
    }
    this->returnCallback();
}

void OverworldReflectionsFall::Return()
{
    System::MakeObject<FadeWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(std::bind(&OverworldReflectionsFall::_anonymous_method_0, this, System::MakeSharedPtr(this))));
}

OverworldReflectionsFall::~OverworldReflectionsFall()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OverworldReflectionsFall::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::OverworldReflectionsFall::returnTo", this->returnTo);
    result.Add("Celeste::OverworldReflectionsFall::returnCallback", this->returnCallback);
    result.Add("Celeste::OverworldReflectionsFall::maddy", this->maddy);
    result.Add("Celeste::OverworldReflectionsFall::mountain", this->mountain);
    result.Add("Celeste::OverworldReflectionsFall::startCamera", this->startCamera);
    result.Add("Celeste::OverworldReflectionsFall::fallCamera", this->fallCamera);
}
#endif

} // namespace Celeste
