#include "TestBreathingGame.h"

#include <system/scope_guard.h>
#include <system/object.h>

#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "BreathingRumbler.h"
#include "BreathingMinigame.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1681949881u, ::Celeste::TestBreathingGame, ThisTypeBaseTypesInfo);

TestBreathingGame::TestBreathingGame()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->game = System::MakeObject<BreathingMinigame>(true, nullptr);
    Monocle::Scene::Add(this->game);
}

void TestBreathingGame::BeforeRender()
{
    this->game->BeforeRender();
    Monocle::Scene::BeforeRender();
}

void TestBreathingGame::Render()
{
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr, nullptr, Engine::ScreenMatrix);
    this->game->Render();
    Draw::get_SpriteBatch()->End();
}

TestBreathingGame::~TestBreathingGame()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TestBreathingGame::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::TestBreathingGame::game", this->game);
}
#endif

} // namespace Celeste
