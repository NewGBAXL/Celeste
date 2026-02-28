#pragma once

#include <system/array.h>

#include "Monocle/Scene.h"
#include "AreaKey.h"

namespace Celeste
{
namespace Editor
{
class LevelTemplate;
} // namespace Editor
class MapData;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Rectangle;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Camera;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

namespace Editor {

// Token: 0x02000394 RID: 916
class MapEditor : public Monocle::Scene
{
    typedef MapEditor ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    enum class MouseModes
    {
        Hover,
        Pan,
        Select,
        Move,
        Resize
    };
    
    
public:

    MapEditor(AreaKey area, bool reloadMapData = true);
    
    void GainFocus() override;
    void Rename(System::String oldName, System::String newName);
    void Update() override;
    void Render() override;
    
protected:

    virtual ~MapEditor();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static Microsoft::Xna::Framework::Color gridColor;
    static System::SharedPtr<Monocle::Camera> Camera;
    static AreaKey area;
    static float saveFlash;
    System::SharedPtr<MapData> mapData;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LevelTemplate>>> levels;
    Microsoft::Xna::Framework::Vector2 mousePosition;
    MapEditor::MouseModes mouseMode;
    Microsoft::Xna::Framework::Vector2 lastMouseScreenPosition;
    Microsoft::Xna::Framework::Vector2 mouseDragStart;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<LevelTemplate>>> selection;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<LevelTemplate>>> hovered;
    float fade;
    System::SharedPtr<System::Collections::Generic::List<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>>> undoStack;
    System::SharedPtr<System::Collections::Generic::List<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>>> redoStack;
    
    void SelectAll();
    void Save();
    void SaveAndReload();
    void UpdateMouse();
    void SetEditorColor(int32_t index);
    void LoadLevel(System::SharedPtr<LevelTemplate> level, Microsoft::Xna::Framework::Vector2 at);
    void StoreUndo();
    void Undo();
    void Redo();
    Microsoft::Xna::Framework::Rectangle GetMouseRect(Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b);
    System::SharedPtr<LevelTemplate> TestCheck(Microsoft::Xna::Framework::Vector2 point);
    bool LevelCheck(Microsoft::Xna::Framework::Vector2 point);
    bool SelectionCheck(Microsoft::Xna::Framework::Vector2 point);
    bool SetSelection(Microsoft::Xna::Framework::Vector2 point);
    bool ToggleSelection(Microsoft::Xna::Framework::Vector2 point);
    void SetSelection(Microsoft::Xna::Framework::Rectangle rect);
    void ToggleSelection(Microsoft::Xna::Framework::Rectangle rect);
    
};

} // namespace Editor
} // namespace Celeste


