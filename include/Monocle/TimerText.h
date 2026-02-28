#pragma once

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

// Token: 0x020000F9 RID: 249
class TimerText : public GraphicsComponent
{
    typedef TimerText ThisType;
    typedef GraphicsComponent BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class CountModes
    {
        Down,
        Up
    };
    
    enum class TimerModes
    {
        SecondsMilliseconds
    };
    
    
public:

    System::String get_Text();
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> get_Font();
    void set_Font(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> value);
    int32_t get_Frames();
    void set_Frames(int32_t value);
    Microsoft::Xna::Framework::Vector2 get_Justify();
    void set_Justify(Microsoft::Xna::Framework::Vector2 value);
    float get_Width();
    float get_Height();
    
    System::Action<> OnComplete;
    TimerText::CountModes CountMode;
    
    TimerText(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, TimerText::TimerModes mode, TimerText::CountModes countMode, int32_t frames, Microsoft::Xna::Framework::Vector2 justify, System::Action<> onComplete = nullptr);
    
    void Update() override;
    void Render() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::String pr_Text;
    
    void set_Text(System::String value);
    
    static const float DELTA_TIME;
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font;
    int32_t frames;
    TimerText::TimerModes timerMode;
    Microsoft::Xna::Framework::Vector2 justify;
    
    void UpdateText();
    void CalculateOrigin();
    
};

} // namespace Monocle


