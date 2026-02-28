#include "OverworldLoader.h"

#include <system/threading/thread.h>

#include "UserIO.h"
#include "Settings.h"
#include "Session.h"
#include "ScreenWipe.h"
#include "SaveLoadIcon.h"
#include "SaveData.h"
#include "RunThread.h"
#include "Postcard.h"
#include "MTN.h"
#include "Monocle/RendererList.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Language.h"
#include "HudRenderer.h"
#include "HiresSnow.h"
#include "FadeWipe.h"
#include "Dialog.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1834029992u, ::Celeste::OverworldLoader, ThisTypeBaseTypesInfo);

OverworldLoader::OverworldLoader(Celeste::Overworld::StartMode startMode, System::SharedPtr<HiresSnow> snow /* = nullptr*/)
    : StartMode(((Celeste::Overworld::StartMode)0)), loaded(false), fadeIn(false), showVariantPostcard(false)
    , showUnlockCSidePostcard(false)
{
    this->StartMode = startMode;
    this->Snow = ((snow == nullptr) ? System::MakeObject<HiresSnow>(0.45f) : snow);
    this->fadeIn = (snow == nullptr);
}

void OverworldLoader::Begin()
{
    Monocle::Scene::Add(System::MakeObject<HudRenderer>());
    Monocle::Scene::Add(this->Snow);
    if (this->fadeIn)
    {
        ScreenWipe::WipeColor = Microsoft::Xna::Framework::Color::get_Black();
        System::MakeObject<FadeWipe>(System::MakeSharedPtr(this), true, static_cast<System::Action<>>(nullptr));
    }
    Monocle::Scene::get_RendererList()->UpdateLists();
    System::SharedPtr<Session> session;
    if (SaveData::Instance != nullptr)
    {
        session = SaveData::Instance->CurrentSession;
    }
    Monocle::Scene::Add(System::MakeObject<Entity>());
    this->activeThread = System::Threading::Thread::get_CurrentThread();
    this->activeThread->set_Priority(System::Threading::ThreadPriority::Lowest);
    RunThread::Start(static_cast<System::Action<>>(System::Delegate<void()>(&OverworldLoader::LoadThread, this)), u"OVERWORLD_LOADER", true);
}

void OverworldLoader::LoadThread()
{
    if (!MTN::get_Loaded())
    {
        MTN::Load();
    }
    if (!MTN::get_DataLoaded())
    {
        MTN::LoadData();
    }
    this->CheckVariantsPostcardAtLaunch();
    this->overworld = System::MakeObject<Overworld>(System::MakeSharedPtr(this));
    this->overworld->get_Entities()->UpdateLists();
    this->loaded = true;
    this->activeThread->set_Priority(System::Threading::ThreadPriority::Normal);
}

System::SharedPtr<System::Collections::IEnumerator> OverworldLoader::Routine(System::SharedPtr<Session> session)
{
    if ((this->StartMode == Celeste::Overworld::StartMode::AreaComplete || this->StartMode == Celeste::Overworld::StartMode::AreaQuit) && session != nullptr)
    {
        if (session->UnlockedCSide)
        {
            this->showUnlockCSidePostcard = true;
        }
        if (!Settings::Instance->VariantsUnlocked && SaveData::Instance != nullptr && SaveData::Instance->get_TotalHeartGems() >= 24)
        {
            this->showVariantPostcard = true;
        }
    }
    if (this->showUnlockCSidePostcard)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 3f;
        
        Monocle::Scene::Add(this->postcard = System::MakeObject<Postcard>(Dialog::Get(u"POSTCARD_CSIDES", nullptr), u"event:/ui/main/postcard_csides_in", u"event:/ui/main/postcard_csides_out"));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.postcard.DisplayRoutine ();
        
    }
    while (!this->loaded)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    if (this->showVariantPostcard)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 3f;
        
        Settings::Instance->VariantsUnlocked = true;
        Monocle::Scene::Add(this->postcard = System::MakeObject<Postcard>(Dialog::Get(u"POSTCARD_VARIANTS", nullptr), u"event:/new_content/ui/postcard_variants_in", u"event:/new_content/ui/postcard_variants_out"));
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return this.postcard.DisplayRoutine ();
        
        UserIO::SaveHandler(false, true);
        while (UserIO::get_Saving())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        while (SaveLoadIcon::Instance != nullptr)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    }
    Engine::set_Scene(this->overworld);
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void OverworldLoader::BeforeRender()
{
    Monocle::Scene::BeforeRender();
    if (this->postcard != nullptr)
    {
        this->postcard->BeforeRender();
    }
}

void OverworldLoader::CheckVariantsPostcardAtLaunch()
{
    if (this->StartMode == Celeste::Overworld::StartMode::Titlescreen && !Settings::Instance->VariantsUnlocked && (Settings::LastVersion == nullptr || System::Version(Settings::LastVersion) <= System::Version(1, 2, 4, 2)) && UserIO::Open(Celeste::UserIO::Mode::Read))
    {
        for (int32_t i = 0; i < 3; i++)
        {
            if (UserIO::Exists(SaveData::GetFilename(i)))
            {
                System::SharedPtr<SaveData> saveData = UserIO::Load<System::SharedPtr<SaveData> >(SaveData::GetFilename(i), false);
                if (saveData != nullptr)
                {
                    saveData->AfterInitialize();
                    if (saveData->get_TotalHeartGems() >= 24)
                    {
                        this->showVariantPostcard = true;
                        break;
                    }
                }
            }
        }
        UserIO::Close();
        SaveData::Instance.reset();
    }
}

OverworldLoader::~OverworldLoader()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OverworldLoader::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::OverworldLoader::StartMode", this->StartMode);
    result.Add("Celeste::OverworldLoader::Snow", this->Snow);
    result.Add("Celeste::OverworldLoader::overworld", this->overworld);
    result.Add("Celeste::OverworldLoader::postcard", this->postcard);
    result.Add("Celeste::OverworldLoader::activeThread", this->activeThread);
}
#endif

} // namespace Celeste
