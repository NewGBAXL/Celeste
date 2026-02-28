#pragma once

#include <system/string.h>
#include <cstdint>

#include "CutsceneEntity.h"

namespace Celeste
{
class BadelineDummy;
class Level;
class Player;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000174 RID: 372
class CS07_Ascend : public CutsceneEntity
{
    typedef CS07_Ascend ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    CS07_Ascend(int32_t index, System::String cutscene, bool dark);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS07_Ascend();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    int32_t index;
    System::String cutscene;
    System::SharedPtr<BadelineDummy> badeline;
    System::SharedPtr<Player> player;
    Microsoft::Xna::Framework::Vector2 origin;
    bool spinning;
    bool dark;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene();
    System::SharedPtr<System::Collections::IEnumerator> SpinCharacters();
    
};

} // namespace Celeste


