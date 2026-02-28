#include "TestWipes.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "WindWipe.h"
#include "ScreenWipe.h"
#include "MountainWipe.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "KeyDoorWipe.h"
#include "HeartWipe.h"
#include "FallWipe.h"
#include "DropWipe.h"
#include "DreamWipe.h"
#include "CurtainWipe.h"
#include "AngledWipe.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1854493585u, ::Celeste::TestWipes, ThisTypeBaseTypesInfo);

TestWipes::TestWipes() : lastColor(Microsoft::Xna::Framework::Color::get_White())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->coroutine = System::MakeObject<Coroutine>(this->routine(), true);
}

System::SharedPtr<System::Collections::IEnumerator> TestWipes::routine()
{
    float dur = 1.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    for (; ; )
    {
        ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_Black();
        System::MakeObject<CurtainWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(nullptr))->Duration = dur;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return dur;
        
        this->lastColor = ScreenWipe::WipeColor;
        ScreenWipe::WipeColor = Calc::HexToColor(u"ff0034");
        System::MakeObject<AngledWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(nullptr))->Duration = dur;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return dur;
        
        this->lastColor = ScreenWipe::WipeColor;
        ScreenWipe::WipeColor = Calc::HexToColor(u"0b0960");
        System::MakeObject<DreamWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(nullptr))->Duration = dur;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return dur;
        
        this->lastColor = ScreenWipe::WipeColor;
        ScreenWipe::WipeColor = Calc::HexToColor(u"39bf00");
        System::MakeObject<KeyDoorWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(nullptr))->Duration = dur;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return dur;
        
        this->lastColor = ScreenWipe::WipeColor;
        ScreenWipe::WipeColor = Calc::HexToColor(u"4376b3");
        System::MakeObject<WindWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(nullptr))->Duration = dur;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return dur;
        
        this->lastColor = ScreenWipe::WipeColor;
        ScreenWipe::WipeColor = Calc::HexToColor(u"ffae00");
        System::MakeObject<DropWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(nullptr))->Duration = dur;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return dur;
        
        this->lastColor = ScreenWipe::WipeColor;
        ScreenWipe::WipeColor = Calc::HexToColor(u"cc54ff");
        System::MakeObject<FallWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(nullptr))->Duration = dur;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return dur;
        
        this->lastColor = ScreenWipe::WipeColor;
        ScreenWipe::WipeColor = Calc::HexToColor(u"ff007a");
        System::MakeObject<MountainWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(nullptr))->Duration = dur;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return dur;
        
        this->lastColor = ScreenWipe::WipeColor;
        ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_White();
        System::MakeObject<HeartWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(nullptr))->Duration = dur;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return dur;
        
        this->lastColor = ScreenWipe::WipeColor;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void TestWipes::Update()
{
    Monocle::Scene::Update();
    this->coroutine->Update();
}

void TestWipes::Render()
{
    Draw::get_SpriteBatch()->Begin();
    Draw::Rect(-1.f, -1.f, 1920.f, 1080.f, this->lastColor);
    Draw::get_SpriteBatch()->End();
    Monocle::Scene::Render();
}

TestWipes::~TestWipes()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TestWipes::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::TestWipes::coroutine", this->coroutine);
    result.Add("Celeste::TestWipes::lastColor", this->lastColor);
}
#endif

} // namespace Celeste
