#include "LevelEnter.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>

#include "Tags.h"
#include "SummitVignette.h"
#include "Session.h"
#include "SaveData.h"
#include "Postcard.h"
#include "Overworld.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "LevelLoader.h"
#include "Language.h"
#include "IntroVignette.h"
#include "Input.h"
#include "HudRenderer.h"
#include "HiresSnow.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Credits.h"
#include "CoreVignette.h"
#include "Audio.h"
#include "AreaStats.h"
#include "AreaModeStats.h"
#include "AreaMode.h"
#include "AreaKey.h"
#include "AreaData.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3909844540u, ::Celeste::LevelEnter::BSideTitle, ThisTypeBaseTypesInfo);

LevelEnter::BSideTitle::BSideTitle(System::SharedPtr<Session> session) : musicByWidth(0), offset(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->fade = System::MakeArray<float>(3, 0.0f);
    this->offsets = System::MakeArray<float>(3, 0.0f);
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    int32_t id = session->Area.ID;
    if (id == 1)
    {
        this->artist = Credits::Remixers[0];
    }
    else if (id == 2)
    {
        this->artist = Credits::Remixers[1];
    }
    else if (id == 3)
    {
        this->artist = Credits::Remixers[2];
    }
    else if (id == 4)
    {
        this->artist = Credits::Remixers[3];
    }
    else if (id == 5)
    {
        this->artist = Credits::Remixers[4];
    }
    else if (id == 6)
    {
        this->artist = Credits::Remixers[5];
    }
    else if (id == 7)
    {
        this->artist = Credits::Remixers[6];
    }
    else if (id == 9)
    {
        this->artist = Credits::Remixers[7];
    }
    if (this->artist.StartsWith(u"image:"))
    {
        this->artistImage = GFX::Gui->idx_get(this->artist.Substring(6));
    }
    this->title = Dialog::Get(AreaData::Get(session)->Name, nullptr) + u" " + Dialog::Get(AreaData::Get(session)->Name + u"_remix", nullptr);
    this->musicBy = Dialog::Get(u"remix_by", nullptr) + u" ";
    this->musicByWidth = ActiveFont::Measure(this->musicBy).X;
    this->album = Dialog::Get(u"remix_album", nullptr);
}

System::SharedPtr<System::Collections::IEnumerator> LevelEnter::BSideTitle::EaseIn()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->FadeTo(0, 1.f, 1.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->FadeTo(1, 1.f, 1.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->FadeTo(2, 1.f, 1.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1.8f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> LevelEnter::BSideTitle::EaseOut()
{
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->FadeTo(0, 0.f, 1.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->FadeTo(1, 0.f, 1.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->FadeTo(2, 0.f, 1.f), true));
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 1f;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> LevelEnter::BSideTitle::FadeTo(int32_t index, float target, float duration)
{
    while ((this->fade[index] = Calc::Approach(this->fade[index], target, Engine::get_DeltaTime() / duration)) != target)
    {
        if (target == 0.f)
        {
            this->offsets[index] = Ease::CubeIn(1.f - this->fade[index]) * 32.f;
        }
        else
        {
            this->offsets[index] = -Ease::CubeIn(1.f - this->fade[index]) * 32.f;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void LevelEnter::BSideTitle::Update()
{
    Monocle::Entity::Update();
    this->offset += Engine::get_DeltaTime() * 32.f;
}

void LevelEnter::BSideTitle::Render()
{
    Microsoft::Xna::Framework::Vector2 value(60.f + this->offset, 800.f);
    ActiveFont::Draw(this->title, value + Microsoft::Xna::Framework::Vector2(this->offsets[0], 0.f), Microsoft::Xna::Framework::Color::get_White() * this->fade[0]);
    ActiveFont::Draw(this->musicBy, value + Microsoft::Xna::Framework::Vector2(this->offsets[1], 60.f), Microsoft::Xna::Framework::Color::get_White() * this->fade[1]);
    if (this->artistImage != nullptr)
    {
        this->artistImage->Draw(value + Microsoft::Xna::Framework::Vector2(this->musicByWidth + this->offsets[1], 68.f), Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White() * this->fade[1]);
    }
    else
    {
        ActiveFont::Draw(this->artist, value + Microsoft::Xna::Framework::Vector2(this->musicByWidth + this->offsets[1], 60.f), Microsoft::Xna::Framework::Color::get_White() * this->fade[1]);
    }
    ActiveFont::Draw(this->album, value + Microsoft::Xna::Framework::Vector2(this->offsets[2], 120.f), Microsoft::Xna::Framework::Color::get_White() * this->fade[2]);
}

LevelEnter::BSideTitle::~BSideTitle()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LevelEnter::BSideTitle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::LevelEnter::BSideTitle::artistImage", this->artistImage);
    result.Add("Celeste::LevelEnter::BSideTitle::fade", this->fade);
    result.Add("Celeste::LevelEnter::BSideTitle::offsets", this->offsets);
}
#endif


RTTI_INFO_IMPL_HASH(1208319101u, ::Celeste::LevelEnter, ThisTypeBaseTypesInfo);

void LevelEnter::Go(System::SharedPtr<Session> session, bool fromSaveData)
{
    System::SharedPtr<HiresSnow> snow;
    if (System::ObjectExt::Is<Overworld>(Engine::get_Scene()))
    {
        snow = (System::AsCast<Celeste::Overworld>(Engine::get_Scene()))->Snow;
    }
    bool flag = !fromSaveData && session->StartedFromBeginning;
    if (flag && session->Area.ID == 0)
    {
        Engine::set_Scene(System::MakeObject<IntroVignette>(session, snow));
        return;
    }
    if (flag && session->Area.ID == 7 && session->Area.Mode == Celeste::AreaMode::Normal)
    {
        Engine::set_Scene(System::MakeObject<SummitVignette>(session));
        return;
    }
    if (flag && session->Area.ID == 9 && session->Area.Mode == Celeste::AreaMode::Normal)
    {
        Engine::set_Scene(System::MakeObject<CoreVignette>(session, snow));
        return;
    }
    Engine::set_Scene(LevelEnter::MakeObject(session, fromSaveData));
}

LevelEnter::LevelEnter(System::SharedPtr<Session> session, bool fromSaveData) : fromSaveData(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->session = session;
    this->fromSaveData = fromSaveData;
    Monocle::Scene::Add(System::MakeObject<Entity>());
    Monocle::Scene::Add(System::MakeObject<HudRenderer>());
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(LevelEnter, CODEPORTING_ARGS(System::SharedPtr<Session> session, bool fromSaveData), CODEPORTING_ARGS(session,fromSaveData));

System::SharedPtr<System::Collections::IEnumerator> LevelEnter::Routine()
{
    int32_t area = -1;
    if (this->session->StartedFromBeginning && !this->fromSaveData && this->session->Area.Mode == Celeste::AreaMode::Normal && (!SaveData::Instance->Areas->idx_get(this->session->Area.ID)->Modes[0]->Completed || SaveData::Instance->DebugMode) && this->session->Area.ID >= 1 && this->session->Area.ID <= 6)
    {
        area = this->session->Area.ID;
    }
    if (area >= 0)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 1f;
        
        Monocle::Scene::Add(this->postcard = System::MakeObject<Postcard>(Dialog::Get(System::String(u"postcard_area_") + area, nullptr), area));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.postcard.DisplayRoutine ();
        
    }
    if (this->session->StartedFromBeginning && !this->fromSaveData && this->session->Area.Mode == Celeste::AreaMode::BSide)
    {
        System::SharedPtr<LevelEnter::BSideTitle> title = System::MakeObject<LevelEnter::BSideTitle>(this->session);
        Monocle::Scene::Add(title);
        Audio::Play(u"event:/ui/main/bside_intro_text");
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return title.EaseIn ();
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.25f;
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return title.EaseOut ();
        
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.25f;
        
        title.reset();
    }
    Input::SetLightbarColor(AreaData::Get(this->session->Area)->TitleBaseColor);
    Engine::set_Scene(System::MakeObject<LevelLoader>(this->session, nullptr));
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void LevelEnter::BeforeRender()
{
    Monocle::Scene::BeforeRender();
    if (this->postcard != nullptr)
    {
        this->postcard->BeforeRender();
    }
}

LevelEnter::~LevelEnter()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LevelEnter::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::LevelEnter::session", this->session);
    result.Add("Celeste::LevelEnter::postcard", this->postcard);
}
#endif

} // namespace Celeste
