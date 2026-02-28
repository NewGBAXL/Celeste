#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class MTexture;
class Wiggler;
} // namespace Monocle
namespace System
{
class String;
} // namespace System

namespace Celeste {

// Token: 0x020002EF RID: 751
class SpeedrunTimerDisplay : public Monocle::Entity
{
    typedef SpeedrunTimerDisplay ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float CompleteTimer;
    static const int32_t GuiChapterHeight;
    static const int32_t GuiFileHeight;
    float DrawLerp;
    
    SpeedrunTimerDisplay();
    
    static void CalculateBaseSizes();
    void Update() override;
    void Render() override;
    static void DrawTime(Microsoft::Xna::Framework::Vector2 position, System::String timeString, float scale = 1.f, bool valid = true, bool finished = false, bool bestTime = false, float alpha = 1.f);
    static float GetTimeWidth(System::String timeString, float scale = 1.f);
    
protected:

    virtual ~SpeedrunTimerDisplay();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static float numberWidth;
    static float spacerWidth;
    System::SharedPtr<Monocle::MTexture> bg;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    
};

} // namespace Celeste


