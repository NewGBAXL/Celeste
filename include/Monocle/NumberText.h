#pragma once

#include <system/string.h>

#include "Monocle/GraphicsComponent.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class SpriteFont;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft

namespace Monocle {

// Token: 0x020000F6 RID: 246
class NumberText : public GraphicsComponent
{
    typedef NumberText ThisType;
    typedef GraphicsComponent BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t get_Value();
    void set_Value(int32_t value);
    float get_Width();
    float get_Height();
    
    System::Action<int32_t> OnValueUpdate;
    
    NumberText(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String prefix, int32_t value, bool centered = false);
    
    void UpdateString();
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font;
    int32_t value;
    System::String prefix;
    System::String drawString;
    bool centered;
    
};

} // namespace Monocle


