#pragma once

#include <system/array.h>
#include <cstdint>

namespace Celeste
{
namespace Editor
{
enum class LevelTemplateType;
} // namespace Editor
class LevelData;
} // namespace Celeste
namespace Monocle
{
class Camera;
class Grid;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

namespace Editor {

// Token: 0x02000393 RID: 915
class LevelTemplate : public System::Object
{
    typedef LevelTemplate ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Rectangle get_Rect();
    int32_t get_Left();
    void set_Left(int32_t value);
    int32_t get_Top();
    void set_Top(int32_t value);
    int32_t get_Right();
    void set_Right(int32_t value);
    int32_t get_Bottom();
    void set_Bottom(int32_t value);
    
    System::String Name;
    LevelTemplateType Type;
    int32_t X;
    int32_t Y;
    int32_t Width;
    int32_t Height;
    int32_t ActualWidth;
    int32_t ActualHeight;
    System::SharedPtr<Monocle::Grid> Grid;
    System::SharedPtr<Monocle::Grid> Back;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> Spawns;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> Strawberries;
    System::SharedPtr<System::Collections::Generic::List<System::String>> StrawberryMetadata;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> Checkpoints;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>> Jumpthrus;
    bool Dummy;
    int32_t EditorColorIndex;
    
    LevelTemplate(System::SharedPtr<LevelData> data);
    LevelTemplate(int32_t x, int32_t y, int32_t w, int32_t h);
    
    void RenderContents(System::SharedPtr<Monocle::Camera> camera, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LevelTemplate>>> allLevels);
    void RenderOutline(System::SharedPtr<Monocle::Camera> camera);
    void RenderHighlight(System::SharedPtr<Monocle::Camera> camera, bool hovered, bool selected);
    bool Check(Microsoft::Xna::Framework::Vector2 point);
    bool Check(Microsoft::Xna::Framework::Rectangle rect);
    void StartMoving();
    void Move(Microsoft::Xna::Framework::Vector2 relativeMove, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LevelTemplate>>> allLevels, bool snap);
    void StartResizing();
    void Resize(Microsoft::Xna::Framework::Vector2 relativeMove);
    bool ResizePosition(Microsoft::Xna::Framework::Vector2 mouse);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Vector2 get_resizeHoldSize();
    
    Microsoft::Xna::Framework::Vector2 moveAnchor;
    Microsoft::Xna::Framework::Vector2 resizeAnchor;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>> solids;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>> backs;
    static Microsoft::Xna::Framework::Color bgTilesColor;
    static System::ArrayPtr<Microsoft::Xna::Framework::Color> fgTilesColor;
    static Microsoft::Xna::Framework::Color inactiveBorderColor;
    static Microsoft::Xna::Framework::Color selectedBorderColor;
    static Microsoft::Xna::Framework::Color hoveredBorderColor;
    static Microsoft::Xna::Framework::Color dummyBgTilesColor;
    static Microsoft::Xna::Framework::Color dummyFgTilesColor;
    static Microsoft::Xna::Framework::Color dummyInactiveBorderColor;
    static Microsoft::Xna::Framework::Color firstBorderColor;
    
    void Outline(float x, float y, float w, float h, float t, Microsoft::Xna::Framework::Color color);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Editor
} // namespace Celeste


