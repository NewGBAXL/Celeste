#include "GondolaDarkness.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>

#include "WindSnowFG.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "Gondola.h"
#include "GFX.h"
#include "Distort.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2883771628u, ::Celeste::GondolaDarkness::Blackness, ThisTypeBaseTypesInfo);

GondolaDarkness::Blackness::Blackness() : Fade(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(9001);
}

void GondolaDarkness::Blackness::Render()
{
    Monocle::Entity::Render();
    System::SharedPtr<Camera> camera = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera;
    Draw::Rect(camera->get_Left() - 1.f, camera->get_Top() - 1.f, 322.f, 182.f, Microsoft::Xna::Framework::Color::get_Black() * this->Fade);
}

GondolaDarkness::Blackness::~Blackness()
{
}


RTTI_INFO_IMPL_HASH(2355000650u, ::Celeste::GondolaDarkness, ThisTypeBaseTypesInfo);

GondolaDarkness::GondolaDarkness() : anxiety(0), anxietyStutter(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = GFX::SpriteBank->Create(u"gondolaDarkness"));
    this->sprite->Play(u"appear", false, false);
    Monocle::Entity::Add(this->hands = GFX::SpriteBank->Create(u"gondolaHands"));
    this->hands->Visible = false;
    this->Visible = false;
    Monocle::Entity::set_Depth(-999900);
}

System::SharedPtr<System::Collections::IEnumerator> GondolaDarkness::Appear(System::SharedPtr<WindSnowFG> windSnowFG /* = nullptr*/)
{
    this->windSnowFG = windSnowFG;
    this->Visible = true;
    Monocle::Entity::get_Scene()->Add(this->blackness = System::MakeObject<GondolaDarkness::Blackness>());
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() / 2.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->blackness->Fade = t;
        this->anxiety = t;
        if (windSnowFG != nullptr)
        {
            windSnowFG->Alpha = 1.f - t;
        }
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> GondolaDarkness::Expand()
{
    this->hands->Visible = true;
    this->hands->Play(u"appear", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> GondolaDarkness::Reach(System::SharedPtr<Gondola> gondola)
{
    this->hands->Play(u"grab", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.4f;
    
    this->hands->Play(u"pull", false, false);
    gondola->PullSides();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void GondolaDarkness::Update()
{
    Monocle::Entity::Update();
    if (Monocle::Entity::get_Scene()->OnInterval(0.05f))
    {
        this->anxietyStutter = Calc::NextFloat(Calc::Random, 0.1f);
    }
    Distort::set_AnxietyOrigin(Microsoft::Xna::Framework::Vector2(0.5f, 0.5f));
    Distort::set_Anxiety(this->anxiety * 0.2f + this->anxietyStutter * this->anxiety);
}

void GondolaDarkness::Render()
{
    this->Position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position + (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->ZoomFocusPoint;
    Monocle::Entity::Render();
}

void GondolaDarkness::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    this->anxiety = 0.f;
    Distort::set_Anxiety(0.f);
    if (this->blackness != nullptr)
    {
        this->blackness->RemoveSelf();
    }
    if (this->windSnowFG != nullptr)
    {
        this->windSnowFG->Alpha = 1.f;
    }
    Monocle::Entity::Removed(scene);
}

GondolaDarkness::~GondolaDarkness()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GondolaDarkness::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::GondolaDarkness::sprite", this->sprite);
    result.Add("Celeste::GondolaDarkness::hands", this->hands);
    result.Add("Celeste::GondolaDarkness::blackness", this->blackness);
    result.Add("Celeste::GondolaDarkness::windSnowFG", this->windSnowFG);
}
#endif

} // namespace Celeste
