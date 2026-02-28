#pragma once

#include <system/string.h>

#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
class NPC06_Badeline_Crying;
class Player;
} // namespace Celeste
namespace FMOD
{
namespace Studio
{
class EventInstance;
} // namespace Studio
} // namespace FMOD
namespace Monocle
{
class MTexture;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000196 RID: 406
class CS06_BossEnd : public CutsceneEntity
{
    typedef CS06_BossEnd ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS06_BossEnd(System::SharedPtr<Player> player, System::SharedPtr<NPC06_Badeline_Crying> badeline);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~CS06_BossEnd();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Player> player;
    System::SharedPtr<NPC06_Badeline_Crying> badeline;
    float fade;
    float pictureFade;
    float pictureGlow;
    System::SharedPtr<Monocle::MTexture> picture;
    bool waitForKeyPress;
    float timer;
    System::SharedPtr<FMOD::Studio::EventInstance> sfx;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> StartMusic();
    System::SharedPtr<System::Collections::IEnumerator> PlayerHug();
    System::SharedPtr<System::Collections::IEnumerator> BadelineCalmDown();
    System::SharedPtr<System::Collections::IEnumerator> CenterCameraOnPlayer();
    System::SharedPtr<System::Collections::IEnumerator> PictureFade(float to, float duration = 1.f);
    System::SharedPtr<System::Collections::IEnumerator> WaitForPress();
    
};

} // namespace Celeste


