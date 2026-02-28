#pragma once

#include <system/shared_ptr.h>
#include <system/nullable.h>

#include "Player.h"
#include "Monocle/Scene.h"

namespace Celeste
{
class Level;
class Player;
class Session;
} // namespace Celeste
namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002A4 RID: 676
class LevelLoader : public Monocle::Scene
{
    typedef LevelLoader ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Celeste::Level> get_Level();
    bool get_Loaded();
    
    System::Nullable<Player::IntroTypes> PlayerIntroTypeOverride;
    
    LevelLoader(System::SharedPtr<Session> session, System::Nullable<Microsoft::Xna::Framework::Vector2> startPosition = nullptr);
    
    void Update() override;
    
protected:

    virtual ~LevelLoader();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Celeste::Level> pr_Level;
    
    void set_Level(System::SharedPtr<Celeste::Level> value);
    
    bool pr_Loaded;
    
    void set_Loaded(bool value);
    
    System::SharedPtr<Session> session;
    System::Nullable<Microsoft::Xna::Framework::Vector2> startPosition;
    bool started;
    
    void LoadingThread();
    void StartLevel();
    
};

} // namespace Celeste


