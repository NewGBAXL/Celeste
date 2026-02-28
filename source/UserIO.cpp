#include "UserIO.h"

#include <system/setters_wrap.h>
#include <system/io/path.h>
#include <system/collections/ienumerator_ng.h>

#include "Settings.h"
#include "SaveLoadIcon.h"
#include "SaveData.h"
#include "RunThread.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "FileErrorOverlay.h"
#include "Celeste.h"


using namespace Monocle;
namespace Celeste {

bool UserIO::pr_Saving = false;
bool UserIO::pr_SavingResult = false;
const System::String UserIO::SaveDataTitle = u"Celeste Save Data";
const System::String UserIO::SavePath = u"Saves";
const System::String UserIO::BackupPath = u"Backups";
const System::String UserIO::Extension = u".celeste";
bool UserIO::savingInternal = false;
bool UserIO::savingFile = false;
bool UserIO::savingSettings = false;
System::ArrayPtr<uint8_t> UserIO::savingFileData;
System::ArrayPtr<uint8_t> UserIO::savingSettingsData;

bool UserIO::get_Saving()
{
    return pr_Saving;
}

void UserIO::set_Saving(bool value)
{
    pr_Saving = value;
}

bool UserIO::get_SavingResult()
{
    return pr_SavingResult;
}

void UserIO::set_SavingResult(bool value)
{
    pr_SavingResult = value;
}

System::String UserIO::GetHandle(System::String name)
{
    return System::IO::Path::Combine(u"Saves", name + u".celeste");
}

System::String UserIO::GetBackupHandle(System::String name)
{
    return System::IO::Path::Combine(u"Backups", name + u".celeste");
}

bool UserIO::Open(UserIO::Mode mode)
{
    return true;
}

bool UserIO::Exists(System::String path)
{
    return System::IO::File::Exists(UserIO::GetHandle(path));
}

bool UserIO::Delete(System::String path)
{
    System::String handle = UserIO::GetHandle(path);
    if (System::IO::File::Exists(handle))
    {
        System::IO::File::Delete(handle);
        return true;
    }
    return false;
}

void UserIO::Close()
{
}

void UserIO::SaveHandler(bool file, bool settings)
{
    if (!UserIO::get_Saving())
    {
        UserIO::set_Saving(true);
        Celeste::Celeste::SaveRoutine = System::MakeObject<Coroutine>(UserIO::SaveRoutine(file, settings), true);
    }
}

System::SharedPtr<System::Collections::IEnumerator> UserIO::SaveRoutine(bool file, bool settings)
{
    UserIO::savingFile = file;
    UserIO::savingSettings = settings;
    System::SharedPtr<FileErrorOverlay> menu;
    do
    {
        if (UserIO::savingFile)
        {
            SaveData::Instance->BeforeSave();
            UserIO::savingFileData = UserIO::Serialize<System::SharedPtr<SaveData> >(SaveData::Instance);
        }
        if (UserIO::savingSettings)
        {
            UserIO::savingSettingsData = UserIO::Serialize<System::SharedPtr<Settings> >(Settings::Instance);
        }
        UserIO::savingInternal = true;
        UserIO::set_SavingResult(false);
        RunThread::Start(static_cast<System::Action<>>(UserIO::SaveThread), u"USER_IO", false);
        SaveLoadIcon::Show(Engine::get_Scene());
        while (UserIO::savingInternal)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        SaveLoadIcon::Hide();
        if (UserIO::get_SavingResult())
        {
            goto IL_110;
        }
        menu = System::MakeObject<FileErrorOverlay>(Celeste::FileErrorOverlay::Error::Save);
        while (menu->get_Open())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
    } while (menu->get_TryAgain());
    menu.reset();
    IL_110:
    UserIO::set_Saving(false);
    Celeste::Celeste::SaveRoutine.reset();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void UserIO::SaveThread()
{
    UserIO::set_SavingResult(false);
    if (UserIO::Open(Celeste::UserIO::Mode::Write))
    {
        UserIO::set_SavingResult(true);
        if (UserIO::savingFile)
        {
            System::setter_and_wrap(&UserIO::get_SavingResult, &UserIO::set_SavingResult, UserIO::Save<System::SharedPtr<SaveData> >(SaveData::GetFilename(), UserIO::savingFileData));
        }
        if (UserIO::savingSettings)
        {
            System::setter_and_wrap(&UserIO::get_SavingResult, &UserIO::set_SavingResult, UserIO::Save<System::SharedPtr<Settings> >(u"settings", UserIO::savingSettingsData));
        }
        UserIO::Close();
    }
    UserIO::savingInternal = false;
}

} // namespace Celeste
