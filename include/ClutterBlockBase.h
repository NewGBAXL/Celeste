#pragma once

#include <cstdint>

#include "Solid.h"
#include "ClutterBlock.h"

namespace Celeste
{
class LightOcclude;
} // namespace Celeste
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

namespace Celeste {

// Token: 0x020002B3 RID: 691
class ClutterBlockBase : public Solid
{
    typedef ClutterBlockBase ThisType;
    typedef Solid BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    ClutterBlock::Colors BlockColor;
    
    ClutterBlockBase(Microsoft::Xna::Framework::Vector2 position, int32_t width, int32_t height, bool enabled, ClutterBlock::Colors blockColor);
    
    void Deactivate();
    void Render() override;
    
protected:

    virtual ~ClutterBlockBase();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static Microsoft::Xna::Framework::Color enabledColor;
    static Microsoft::Xna::Framework::Color disabledColor;
    Microsoft::Xna::Framework::Color color;
    bool enabled;
    System::SharedPtr<LightOcclude> occluder;
    
};

} // namespace Celeste


