#pragma once

#include <system/string.h>
#include <cstdint>

#include "CutsceneEntity.h"

namespace Celeste
{
class Level;
class Player;
class TheoCrystal;
} // namespace Celeste
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000220 RID: 544
class CS05_SeeTheo : public CutsceneEntity
{
    typedef CS05_SeeTheo ThisType;
    typedef CutsceneEntity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String Flag;
    
    CS05_SeeTheo(System::SharedPtr<Player> player, int32_t index);
    
    void OnBegin(System::SharedPtr<Celeste::Level> level) override;
    void OnEnd(System::SharedPtr<Celeste::Level> level) override;
    
protected:

    virtual ~CS05_SeeTheo();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float NewDarknessAlpha;
    int32_t index;
    System::SharedPtr<Player> player;
    System::SharedPtr<TheoCrystal> theo;
    
    System::SharedPtr<System::Collections::IEnumerator> Cutscene(System::SharedPtr<Celeste::Level> level);
    System::SharedPtr<System::Collections::IEnumerator> ZoomIn();
    System::SharedPtr<System::Collections::IEnumerator> MadelineTurnsAround();
    System::SharedPtr<System::Collections::IEnumerator> WaitABit();
    System::SharedPtr<System::Collections::IEnumerator> MadelineTurnsBackAndBrighten();
    System::SharedPtr<System::Collections::IEnumerator> Brighten();
    
};

} // namespace Celeste


