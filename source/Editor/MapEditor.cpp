#include "Editor/MapEditor.h"

#include <system/string_extra.h>
#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/math.h>
#include <system/io/path.h>
#include <system/io/file.h>
#include <system/details/dispose_guard.h>
#include <system/convert.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>

#include "Session.h"
#include "SaveData.h"
#include "Monocle/VirtualIntegerAxis.h"
#include "Monocle/MInput.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "ModeProperties.h"
#include "MapData.h"
#include "LevelLoader.h"
#include "LevelData.h"
#include "Language.h"
#include "Input.h"
#include "Editor/LevelTemplateType.h"
#include "Editor/LevelTemplate.h"
#include "Dialog.h"
#include "AreaStats.h"
#include "AreaMode.h"
#include "AreaData.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

namespace Editor {

RTTI_INFO_IMPL_HASH(3653432403u, ::Celeste::Editor::MapEditor, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Color MapEditor::gridColor = Microsoft::Xna::Framework::Color(0.1f, 0.1f, 0.1f);
System::SharedPtr<Monocle::Camera> MapEditor::Camera;
AreaKey MapEditor::area = AreaKey::None;
float MapEditor::saveFlash = 0.f;

MapEditor::MapEditor(AreaKey area, bool reloadMapData /* = true*/)
    : levels(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<LevelTemplate>>>())
    , mouseMode(((Celeste::Editor::MapEditor::MouseModes)0))
    , selection(System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<LevelTemplate>>>())
    , hovered(System::MakeObject<System::Collections::Generic::HashSet<System::SharedPtr<LevelTemplate>>>()), fade(0)
    , undoStack(System::MakeObject<System::Collections::Generic::List<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>>>())
    , redoStack(System::MakeObject<System::Collections::Generic::List<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    area.ID = Calc::Clamp(area.ID, 0, AreaData::Areas->get_Count() - 1);
    this->mapData = AreaData::Areas->idx_get(area.ID)->Mode[(int32_t)area.Mode]->MapData;
    if (reloadMapData)
    {
        this->mapData->Reload();
    }
    
    {
        auto data_enumerator = (this->mapData->Levels)->GetEnumerator();
        while (data_enumerator->MoveNext())
        {
            auto&& data = data_enumerator->get_Current();
            
            this->levels->Add(System::MakeObject<LevelTemplate>(data));
        }
    }
    
    {
        auto rectangle_enumerator = (this->mapData->Filler)->GetEnumerator();
        while (rectangle_enumerator->MoveNext())
        {
            auto&& rectangle = rectangle_enumerator->get_Current();
            
            this->levels->Add(System::MakeObject<LevelTemplate>(rectangle.X, rectangle.Y, rectangle.Width, rectangle.Height));
        }
    }
    if (area != MapEditor::area)
    {
        MapEditor::area = area;
        MapEditor::Camera = System::MakeObject<Monocle::Camera>();
        MapEditor::Camera->set_Zoom(6.f);
        MapEditor::Camera->CenterOrigin();
    }
    if (SaveData::Instance == nullptr)
    {
        SaveData::InitializeDebugMode(true);
    }
}

void MapEditor::GainFocus()
{
    Monocle::Scene::GainFocus();
    this->SaveAndReload();
}

void MapEditor::SelectAll()
{
    this->selection->Clear();
    
    {
        auto item_enumerator = (this->levels)->GetEnumerator();
        while (item_enumerator->MoveNext())
        {
            auto&& item = item_enumerator->get_Current();
            
            this->selection->TryAdd(item);
        }
    }
}

void MapEditor::Rename(System::String oldName, System::String newName)
{
    System::SharedPtr<LevelTemplate> levelTemplate;
    System::SharedPtr<LevelTemplate> levelTemplate2;
    
    {
        auto levelTemplate3_enumerator = (this->levels)->GetEnumerator();
        while (levelTemplate3_enumerator->MoveNext())
        {
            auto&& levelTemplate3 = levelTemplate3_enumerator->get_Current();
            
            if (levelTemplate == nullptr && levelTemplate3->Name == oldName)
            {
                levelTemplate = levelTemplate3;
                if (levelTemplate2 != nullptr)
                {
                    break;
                }
            }
            else if (levelTemplate2 == nullptr && levelTemplate3->Name == newName)
            {
                levelTemplate2 = levelTemplate3;
                if (levelTemplate != nullptr)
                {
                    break;
                }
            }
        }
    }
    System::String path = System::IO::Path::Combine(System::MakeArray<System::String>({u"..", u"..", u"..", u"Content", u"Levels", this->mapData->get_Filename()}));
    if (levelTemplate2 == nullptr)
    {
        System::IO::File::Move(System::IO::Path::Combine(path, levelTemplate->Name + u".xml"), System::IO::Path::Combine(path, newName + u".xml"));
        levelTemplate->Name = newName;
    }
    else
    {
        System::String text = System::IO::Path::Combine(path, u"TEMP.xml");
        System::IO::File::Move(System::IO::Path::Combine(path, levelTemplate->Name + u".xml"), text);
        System::IO::File::Move(System::IO::Path::Combine(path, levelTemplate2->Name + u".xml"), System::IO::Path::Combine(path, oldName + u".xml"));
        System::IO::File::Move(text, System::IO::Path::Combine(path, newName + u".xml"));
        levelTemplate->Name = newName;
        levelTemplate2->Name = oldName;
    }
    this->Save();
}

void MapEditor::Save()
{
}

void MapEditor::SaveAndReload()
{
}

void MapEditor::UpdateMouse()
{
    this->mousePosition = Microsoft::Xna::Framework::Vector2::Transform(MInput::get_Mouse()->get_Position(), Microsoft::Xna::Framework::Matrix::Invert(MapEditor::Camera->get_Matrix()));
}

void MapEditor::Update()
{
    Microsoft::Xna::Framework::Vector2 value;
    value.X = (this->lastMouseScreenPosition.X - MInput::get_Mouse()->get_Position().X) / MapEditor::Camera->get_Zoom();
    value.Y = (this->lastMouseScreenPosition.Y - MInput::get_Mouse()->get_Position().Y) / MapEditor::Camera->get_Zoom();
    if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::Space) && MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::LeftControl))
    {
        MapEditor::Camera->set_Zoom(6.f);
        MapEditor::Camera->set_Position(Microsoft::Xna::Framework::Vector2::get_Zero());
    }
    int32_t num = System::Math::Sign(MInput::get_Mouse()->get_WheelDelta());
    if ((num > 0 && MapEditor::Camera->get_Zoom() >= 1.f) || MapEditor::Camera->get_Zoom() > 1.f)
    {
        System::setter_add_wrap(static_cast<Monocle::Camera*>(MapEditor::Camera.GetPointer()), &Monocle::Camera::get_Zoom, &Monocle::Camera::set_Zoom, (float)num);
    }
    else
    {
        System::setter_add_wrap(static_cast<Monocle::Camera*>(MapEditor::Camera.GetPointer()), &Monocle::Camera::get_Zoom, &Monocle::Camera::set_Zoom, (float)num * 0.25f);
    }
    MapEditor::Camera->set_Zoom(System::Math::Max(0.25f, System::Math::Min(24.f, MapEditor::Camera->get_Zoom())));
    System::setter_add_wrap(static_cast<Monocle::Camera*>(MapEditor::Camera.GetPointer()), &Monocle::Camera::get_Position, &Monocle::Camera::set_Position, Microsoft::Xna::Framework::Vector2((float)Input::MoveX->Value, (float)Input::MoveY->Value) * 300.f * Engine::get_DeltaTime());
    this->UpdateMouse();
    this->hovered->Clear();
    if (this->mouseMode == Celeste::Editor::MapEditor::MouseModes::Hover)
    {
        this->mouseDragStart = this->mousePosition;
        if (MInput::get_Mouse()->get_PressedLeftButton())
        {
            bool flag = this->LevelCheck(this->mousePosition);
            if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::Space))
            {
                this->mouseMode = Celeste::Editor::MapEditor::MouseModes::Pan;
            }
            else if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::LeftControl))
            {
                if (flag)
                {
                    this->ToggleSelection(this->mousePosition);
                }
                else
                {
                    this->mouseMode = Celeste::Editor::MapEditor::MouseModes::Select;
                }
            }
            else if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::F))
            {
                this->levels->Add(System::MakeObject<LevelTemplate>((int32_t)this->mousePosition.X, (int32_t)this->mousePosition.Y, 32, 32));
            }
            else if (flag)
            {
                if (!this->SelectionCheck(this->mousePosition))
                {
                    this->SetSelection(this->mousePosition);
                }
                bool flag2 = false;
                if (this->selection->get_Count() == 1)
                {
                    auto levelTemplate_enumerator = (this->selection)->GetEnumerator();
                    while (levelTemplate_enumerator->MoveNext())
                    {
                        auto&& levelTemplate = levelTemplate_enumerator->get_Current();
                        
                        if (levelTemplate->ResizePosition(this->mousePosition) && levelTemplate->Type == Celeste::Editor::LevelTemplateType::Filler)
                        {
                            flag2 = true;
                        }
                    }
                }
                if (flag2)
                {
                    
                    {
                        auto levelTemplate2_enumerator = (this->selection)->GetEnumerator();
                        while (levelTemplate2_enumerator->MoveNext())
                        {
                            auto&& levelTemplate2 = levelTemplate2_enumerator->get_Current();
                            
                            levelTemplate2->StartResizing();
                        }
                    }
                    this->mouseMode = Celeste::Editor::MapEditor::MouseModes::Resize;
                }
                else
                {
                    this->StoreUndo();
                    
                    {
                        auto levelTemplate3_enumerator = (this->selection)->GetEnumerator();
                        while (levelTemplate3_enumerator->MoveNext())
                        {
                            auto&& levelTemplate3 = levelTemplate3_enumerator->get_Current();
                            
                            levelTemplate3->StartMoving();
                        }
                    }
                    this->mouseMode = Celeste::Editor::MapEditor::MouseModes::Move;
                }
            }
            else
            {
                this->mouseMode = Celeste::Editor::MapEditor::MouseModes::Select;
            }
        }
        else if (MInput::get_Mouse()->get_PressedRightButton())
        {
            System::SharedPtr<LevelTemplate> levelTemplate4 = this->TestCheck(this->mousePosition);
            if (levelTemplate4 != nullptr)
            {
                if (levelTemplate4->Type == Celeste::Editor::LevelTemplateType::Filler)
                {
                    if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::F))
                    {
                        this->levels->Remove(levelTemplate4);
                        return;
                    }
                }
                else
                {
                    this->LoadLevel(levelTemplate4, this->mousePosition * 8.f);
                }
                return;
            }
        }
        else if (MInput::get_Mouse()->get_PressedMiddleButton())
        {
            this->mouseMode = Celeste::Editor::MapEditor::MouseModes::Pan;
        }
        else if (!MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::Space))
        {
            
            {
                auto levelTemplate5_enumerator = (this->levels)->GetEnumerator();
                while (levelTemplate5_enumerator->MoveNext())
                {
                    auto&& levelTemplate5 = levelTemplate5_enumerator->get_Current();
                    
                    if (levelTemplate5->Check(this->mousePosition))
                    {
                        this->hovered->TryAdd(levelTemplate5);
                    }
                }
            }
            if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::LeftControl))
            {
                if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::Z))
                {
                    this->Undo();
                }
                else if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::Y))
                {
                    this->Redo();
                }
                else if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::A))
                {
                    this->SelectAll();
                }
            }
        }
    }
    else if (this->mouseMode == Celeste::Editor::MapEditor::MouseModes::Pan)
    {
        System::setter_add_wrap(static_cast<Monocle::Camera*>(MapEditor::Camera.GetPointer()), &Monocle::Camera::get_Position, &Monocle::Camera::set_Position, value);
        if (!MInput::get_Mouse()->get_CheckLeftButton() && !MInput::get_Mouse()->get_CheckMiddleButton())
        {
            this->mouseMode = Celeste::Editor::MapEditor::MouseModes::Hover;
        }
    }
    else if (this->mouseMode == Celeste::Editor::MapEditor::MouseModes::Select)
    {
        Microsoft::Xna::Framework::Rectangle mouseRect = this->GetMouseRect(this->mouseDragStart, this->mousePosition);
        
        {
            auto levelTemplate6_enumerator = (this->levels)->GetEnumerator();
            while (levelTemplate6_enumerator->MoveNext())
            {
                auto&& levelTemplate6 = levelTemplate6_enumerator->get_Current();
                
                if (levelTemplate6->Check(mouseRect))
                {
                    this->hovered->TryAdd(levelTemplate6);
                }
            }
        }
        if (!MInput::get_Mouse()->get_CheckLeftButton())
        {
            if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::LeftControl))
            {
                this->ToggleSelection(mouseRect);
            }
            else
            {
                this->SetSelection(mouseRect);
            }
            this->mouseMode = Celeste::Editor::MapEditor::MouseModes::Hover;
        }
    }
    else if (this->mouseMode == Celeste::Editor::MapEditor::MouseModes::Move)
    {
        Microsoft::Xna::Framework::Vector2 relativeMove = Calc::Round((this->mousePosition - this->mouseDragStart));
        bool snap = this->selection->get_Count() == 1 && !MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::LeftAlt);
        
        {
            auto levelTemplate7_enumerator = (this->selection)->GetEnumerator();
            while (levelTemplate7_enumerator->MoveNext())
            {
                auto&& levelTemplate7 = levelTemplate7_enumerator->get_Current();
                
                levelTemplate7->Move(relativeMove, this->levels, snap);
            }
        }
        if (!MInput::get_Mouse()->get_CheckLeftButton())
        {
            this->mouseMode = Celeste::Editor::MapEditor::MouseModes::Hover;
        }
    }
    else if (this->mouseMode == Celeste::Editor::MapEditor::MouseModes::Resize)
    {
        Microsoft::Xna::Framework::Vector2 relativeMove2 = Calc::Round((this->mousePosition - this->mouseDragStart));
        
        {
            auto levelTemplate8_enumerator = (this->selection)->GetEnumerator();
            while (levelTemplate8_enumerator->MoveNext())
            {
                auto&& levelTemplate8 = levelTemplate8_enumerator->get_Current();
                
                levelTemplate8->Resize(relativeMove2);
            }
        }
        if (!MInput::get_Mouse()->get_CheckLeftButton())
        {
            this->mouseMode = Celeste::Editor::MapEditor::MouseModes::Hover;
        }
    }
    if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::D1))
    {
        this->SetEditorColor(0);
    }
    else if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::D2))
    {
        this->SetEditorColor(1);
    }
    else if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::D3))
    {
        this->SetEditorColor(2);
    }
    else if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::D4))
    {
        this->SetEditorColor(3);
    }
    else if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::D5))
    {
        this->SetEditorColor(4);
    }
    else if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::D6))
    {
        this->SetEditorColor(5);
    }
    else if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::D7))
    {
        this->SetEditorColor(6);
    }
    if (MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::F1) || (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::LeftControl) && MInput::get_Keyboard()->Pressed(Microsoft::Xna::Framework::Input::Keys::S)))
    {
        this->SaveAndReload();
        return;
    }
    if (MapEditor::saveFlash > 0.f)
    {
        MapEditor::saveFlash -= Engine::get_DeltaTime() * 4.f;
    }
    this->lastMouseScreenPosition = MInput::get_Mouse()->get_Position();
    Monocle::Scene::Update();
}

void MapEditor::SetEditorColor(int32_t index)
{
    auto levelTemplate_enumerator = (this->selection)->GetEnumerator();
    while (levelTemplate_enumerator->MoveNext())
    {
        auto&& levelTemplate = levelTemplate_enumerator->get_Current();
        
        levelTemplate->EditorColorIndex = index;
    }
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
void MapEditor::Render()
{
    this->UpdateMouse();
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::PointClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, MapEditor::Camera->get_Matrix() * Engine::ScreenMatrix);
    float num = 1920.f / MapEditor::Camera->get_Zoom();
    float num2 = 1080.f / MapEditor::Camera->get_Zoom();
    int32_t num3 = 5;
    float num4 = (float)System::Math::Floor((double)(MapEditor::Camera->get_Left() / (float)num3 - 1.f)) * (float)num3;
    float num5 = (float)System::Math::Floor((double)(MapEditor::Camera->get_Top() / (float)num3 - 1.f)) * (float)num3;
    for (float num6 = num4; num6 <= num4 + num + 10.f; num6 += 5.f)
    {
        Draw::Line(num6, MapEditor::Camera->get_Top(), num6, MapEditor::Camera->get_Top() + num2, MapEditor::gridColor);
    }
    for (float num7 = num5; num7 <= num5 + num2 + 10.f; num7 += 5.f)
    {
        Draw::Line(MapEditor::Camera->get_Left(), num7, MapEditor::Camera->get_Left() + num, num7, MapEditor::gridColor);
    }
    Draw::Line(0.f, MapEditor::Camera->get_Top(), 0.f, MapEditor::Camera->get_Top() + num2, Microsoft::Xna::Framework::Color::get_DarkSlateBlue(), 1.f / MapEditor::Camera->get_Zoom());
    Draw::Line(MapEditor::Camera->get_Left(), 0.f, MapEditor::Camera->get_Left() + num, 0.f, Microsoft::Xna::Framework::Color::get_DarkSlateBlue(), 1.f / MapEditor::Camera->get_Zoom());
    
    {
        auto levelTemplate_enumerator = (this->levels)->GetEnumerator();
        while (levelTemplate_enumerator->MoveNext())
        {
            auto&& levelTemplate = levelTemplate_enumerator->get_Current();
            
            levelTemplate->RenderContents(MapEditor::Camera, this->levels);
        }
    }
    
    {
        auto levelTemplate2_enumerator = (this->levels)->GetEnumerator();
        while (levelTemplate2_enumerator->MoveNext())
        {
            auto&& levelTemplate2 = levelTemplate2_enumerator->get_Current();
            
            levelTemplate2->RenderOutline(MapEditor::Camera);
        }
    }
    
    {
        auto levelTemplate3_enumerator = (this->levels)->GetEnumerator();
        while (levelTemplate3_enumerator->MoveNext())
        {
            auto&& levelTemplate3 = levelTemplate3_enumerator->get_Current();
            
            levelTemplate3->RenderHighlight(MapEditor::Camera, this->selection->Contains(levelTemplate3), this->hovered->Contains(levelTemplate3));
        }
    }
    if (this->mouseMode == Celeste::Editor::MapEditor::MouseModes::Hover)
    {
        Draw::Line(this->mousePosition.X - 12.f / MapEditor::Camera->get_Zoom(), this->mousePosition.Y, this->mousePosition.X + 12.f / MapEditor::Camera->get_Zoom(), this->mousePosition.Y, Microsoft::Xna::Framework::Color::get_Yellow(), 3.f / MapEditor::Camera->get_Zoom());
        Draw::Line(this->mousePosition.X, this->mousePosition.Y - 12.f / MapEditor::Camera->get_Zoom(), this->mousePosition.X, this->mousePosition.Y + 12.f / MapEditor::Camera->get_Zoom(), Microsoft::Xna::Framework::Color::get_Yellow(), 3.f / MapEditor::Camera->get_Zoom());
    }
    else if (this->mouseMode == Celeste::Editor::MapEditor::MouseModes::Select)
    {
        Draw::Rect(this->GetMouseRect(this->mouseDragStart, this->mousePosition), Microsoft::Xna::Framework::Color::get_Lime() * 0.25f);
    }
    if (MapEditor::saveFlash > 0.f)
    {
        Draw::Rect(MapEditor::Camera->get_Left(), MapEditor::Camera->get_Top(), num, num2, Microsoft::Xna::Framework::Color::get_White() * Ease::CubeInOut(MapEditor::saveFlash));
    }
    if (this->fade > 0.f)
    {
        Draw::Rect(0.f, 0.f, 320.f, 180.f, Microsoft::Xna::Framework::Color::get_Black() * this->fade);
    }
    Draw::get_SpriteBatch()->End();
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, Microsoft::Xna::Framework::Graphics::DepthStencilState::None, Microsoft::Xna::Framework::Graphics::RasterizerState::CullNone, nullptr, Engine::ScreenMatrix);
    Draw::Rect(0.f, 0.f, 1920.f, 72.f, Microsoft::Xna::Framework::Color::get_Black());
    Microsoft::Xna::Framework::Vector2 position(16.f, 4.f);
    Microsoft::Xna::Framework::Vector2 position2(1904.f, 4.f);
    if (MInput::get_Keyboard()->Check(Microsoft::Xna::Framework::Input::Keys::Q))
    {
        Draw::Rect(-10.f, -10.f, 1940.f, 1100.f, Microsoft::Xna::Framework::Color::get_Black() * 0.25f);
        
        {
            auto levelTemplate4_enumerator = (this->levels)->GetEnumerator();
            while (levelTemplate4_enumerator->MoveNext())
            {
                auto&& levelTemplate4 = levelTemplate4_enumerator->get_Current();
                
                int32_t num8 = 0;
                while (levelTemplate4->Strawberries != nullptr && num8 < levelTemplate4->Strawberries->get_Count())
                {
                    Microsoft::Xna::Framework::Vector2 vector = levelTemplate4->Strawberries->idx_get(num8);
                    ActiveFont::DrawOutline(levelTemplate4->StrawberryMetadata->idx_get(num8), (Microsoft::Xna::Framework::Vector2((float)levelTemplate4->X + vector.X, (float)levelTemplate4->Y + vector.Y) - MapEditor::Camera->get_Position()) * MapEditor::Camera->get_Zoom() + Microsoft::Xna::Framework::Vector2(960.f, 532.f), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Vector2::get_One() * 1.f, Microsoft::Xna::Framework::Color::get_Red(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
                    num8++;
                }
            }
        }
    }
    if (this->hovered->get_Count() == 0)
    {
        if (this->selection->get_Count() > 0)
        {
            ActiveFont::Draw(System::Convert::ToString(this->selection->get_Count()) + u" levels selected", position, Microsoft::Xna::Framework::Color::get_Red());
        }
        else
        {
            ActiveFont::Draw(Dialog::Clean(this->mapData->Data->Name, nullptr), position, Microsoft::Xna::Framework::Color::get_Aqua());
            ActiveFont::Draw(System::ObjectExt::ToString(this->mapData->Area.Mode) + u" MODE", position2, Microsoft::Xna::Framework::Vector2::get_UnitX(), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_Red());
        }
    }
    else if (this->hovered->get_Count() == 1)
    {
        System::SharedPtr<LevelTemplate> levelTemplate5;
        {
            System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<LevelTemplate>>::Enumerator> enumerator2 = System::ExplicitCast<System::Collections::Generic::HashSet<System::SharedPtr<LevelTemplate>>::Enumerator>(this->hovered->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator2});
            // ------------------------------------------
            
            try
            {
                if (enumerator2->MoveNext())
                {
                    levelTemplate5 = enumerator2->get_Current();
                }
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
        System::String text = System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(System::Convert::ToString(levelTemplate5->ActualWidth)), System::ExplicitCast<System::Object>(u"x"), System::ExplicitCast<System::Object>(System::Convert::ToString(levelTemplate5->ActualHeight)), System::ExplicitCast<System::Object>(u"   "), System::ExplicitCast<System::Object>(levelTemplate5->X), System::ExplicitCast<System::Object>(u","), System::ExplicitCast<System::Object>(levelTemplate5->Y), System::ExplicitCast<System::Object>(u"   "), System::ExplicitCast<System::Object>(levelTemplate5->X * 8), System::ExplicitCast<System::Object>(u","), System::ExplicitCast<System::Object>(levelTemplate5->Y * 8)}));
        ActiveFont::Draw(levelTemplate5->Name, position, Microsoft::Xna::Framework::Color::get_Yellow());
        ActiveFont::Draw(text, position2, Microsoft::Xna::Framework::Vector2::get_UnitX(), Microsoft::Xna::Framework::Vector2::get_One(), Microsoft::Xna::Framework::Color::get_Green());
    }
    else
    {
        ActiveFont::Draw(System::Convert::ToString(this->hovered->get_Count()) + u" levels", position, Microsoft::Xna::Framework::Color::get_Yellow());
    }
    Draw::get_SpriteBatch()->End();
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void MapEditor::LoadLevel(System::SharedPtr<LevelTemplate> level, Microsoft::Xna::Framework::Vector2 at)
{
    this->Save();
    Engine::set_Scene(System::MakeObject<LevelLoader>([&]{ auto tmp_0 = System::MakeObject<Session>(MapEditor::area, nullptr, nullptr); tmp_0->FirstLevel = false; tmp_0->Level = level->Name; tmp_0->StartedFromBeginning = false; return tmp_0; }(), System::Nullable<Microsoft::Xna::Framework::Vector2>(at)));
}

void MapEditor::StoreUndo()
{
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array = System::MakeArray<Microsoft::Xna::Framework::Vector2>(this->levels->get_Count());
    for (int32_t i = 0; i < this->levels->get_Count(); i++)
    {
        array[i] = Microsoft::Xna::Framework::Vector2((float)this->levels->idx_get(i)->X, (float)this->levels->idx_get(i)->Y);
    }
    this->undoStack->Add(array);
    while (this->undoStack->get_Count() > 30)
    {
        this->undoStack->RemoveAt(0);
    }
    this->redoStack->Clear();
}

void MapEditor::Undo()
{
    if (this->undoStack->get_Count() > 0)
    {
        System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array = System::MakeArray<Microsoft::Xna::Framework::Vector2>(this->levels->get_Count());
        for (int32_t i = 0; i < this->levels->get_Count(); i++)
        {
            array[i] = Microsoft::Xna::Framework::Vector2((float)this->levels->idx_get(i)->X, (float)this->levels->idx_get(i)->Y);
        }
        this->redoStack->Add(array);
        System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array2 = this->undoStack->idx_get(this->undoStack->get_Count() - 1);
        this->undoStack->RemoveAt(this->undoStack->get_Count() - 1);
        for (int32_t j = 0; j < array2->get_Length(); j++)
        {
            this->levels->idx_get(j)->X = (int32_t)array2[j].X;
            this->levels->idx_get(j)->Y = (int32_t)array2[j].Y;
        }
    }
}

void MapEditor::Redo()
{
    if (this->redoStack->get_Count() > 0)
    {
        System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array = System::MakeArray<Microsoft::Xna::Framework::Vector2>(this->levels->get_Count());
        for (int32_t i = 0; i < this->levels->get_Count(); i++)
        {
            array[i] = Microsoft::Xna::Framework::Vector2((float)this->levels->idx_get(i)->X, (float)this->levels->idx_get(i)->Y);
        }
        this->undoStack->Add(array);
        System::ArrayPtr<Microsoft::Xna::Framework::Vector2> array2 = this->redoStack->idx_get(this->undoStack->get_Count() - 1);
        this->redoStack->RemoveAt(this->undoStack->get_Count() - 1);
        for (int32_t j = 0; j < array2->get_Length(); j++)
        {
            this->levels->idx_get(j)->X = (int32_t)array2[j].X;
            this->levels->idx_get(j)->Y = (int32_t)array2[j].Y;
        }
    }
}

Microsoft::Xna::Framework::Rectangle MapEditor::GetMouseRect(Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b)
{
    Microsoft::Xna::Framework::Vector2 vector(System::Math::Min(a.X, b.X), System::Math::Min(a.Y, b.Y));
    Microsoft::Xna::Framework::Vector2 vector2(System::Math::Max(a.X, b.X), System::Math::Max(a.Y, b.Y));
    return Microsoft::Xna::Framework::Rectangle((int32_t)vector.X, (int32_t)vector.Y, (int32_t)(vector2.X - vector.X), (int32_t)(vector2.Y - vector.Y));
}

System::SharedPtr<LevelTemplate> MapEditor::TestCheck(Microsoft::Xna::Framework::Vector2 point)
{
    
    {
        auto levelTemplate_enumerator = (this->levels)->GetEnumerator();
        while (levelTemplate_enumerator->MoveNext())
        {
            auto&& levelTemplate = levelTemplate_enumerator->get_Current();
            
            if (!levelTemplate->Dummy && levelTemplate->Check(point))
            {
                return levelTemplate;
            }
        }
    }
    return nullptr;
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
bool MapEditor::LevelCheck(Microsoft::Xna::Framework::Vector2 point)
{
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LevelTemplate>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<LevelTemplate>>::Enumerator>(this->levels->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (enumerator->get_Current()->Check(point))
                {
                    return true;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return false;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
bool MapEditor::SelectionCheck(Microsoft::Xna::Framework::Vector2 point)
{
    {
        System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<LevelTemplate>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::HashSet<System::SharedPtr<LevelTemplate>>::Enumerator>(this->selection->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (enumerator->get_Current()->Check(point))
                {
                    return true;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return false;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

bool MapEditor::SetSelection(Microsoft::Xna::Framework::Vector2 point)
{
    this->selection->Clear();
    
    {
        auto levelTemplate_enumerator = (this->levels)->GetEnumerator();
        while (levelTemplate_enumerator->MoveNext())
        {
            auto&& levelTemplate = levelTemplate_enumerator->get_Current();
            
            if (levelTemplate->Check(point))
            {
                this->selection->TryAdd(levelTemplate);
            }
        }
    }
    return this->selection->get_Count() > 0;
}

bool MapEditor::ToggleSelection(Microsoft::Xna::Framework::Vector2 point)
{
    bool result = false;
    
    {
        auto levelTemplate_enumerator = (this->levels)->GetEnumerator();
        while (levelTemplate_enumerator->MoveNext())
        {
            auto&& levelTemplate = levelTemplate_enumerator->get_Current();
            
            if (levelTemplate->Check(point))
            {
                result = true;
                if (this->selection->Contains(levelTemplate))
                {
                    this->selection->Remove(levelTemplate);
                }
                else
                {
                    this->selection->TryAdd(levelTemplate);
                }
            }
        }
    }
    return result;
}

void MapEditor::SetSelection(Microsoft::Xna::Framework::Rectangle rect)
{
    this->selection->Clear();
    
    {
        auto levelTemplate_enumerator = (this->levels)->GetEnumerator();
        while (levelTemplate_enumerator->MoveNext())
        {
            auto&& levelTemplate = levelTemplate_enumerator->get_Current();
            
            if (levelTemplate->Check(rect))
            {
                this->selection->TryAdd(levelTemplate);
            }
        }
    }
}

void MapEditor::ToggleSelection(Microsoft::Xna::Framework::Rectangle rect)
{
    auto levelTemplate_enumerator = (this->levels)->GetEnumerator();
    while (levelTemplate_enumerator->MoveNext())
    {
        auto&& levelTemplate = levelTemplate_enumerator->get_Current();
        
        if (levelTemplate->Check(rect))
        {
            if (this->selection->Contains(levelTemplate))
            {
                this->selection->Remove(levelTemplate);
            }
            else
            {
                this->selection->TryAdd(levelTemplate);
            }
        }
    }
}

MapEditor::~MapEditor()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MapEditor::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::Editor::MapEditor::mapData", this->mapData);
    result.Add("Celeste::Editor::MapEditor::levels", this->levels);
    result.Add("Celeste::Editor::MapEditor::mousePosition", this->mousePosition);
    result.Add("Celeste::Editor::MapEditor::mouseMode", this->mouseMode);
    result.Add("Celeste::Editor::MapEditor::lastMouseScreenPosition", this->lastMouseScreenPosition);
    result.Add("Celeste::Editor::MapEditor::mouseDragStart", this->mouseDragStart);
    result.Add("Celeste::Editor::MapEditor::selection", this->selection);
    result.Add("Celeste::Editor::MapEditor::hovered", this->hovered);
    result.Add("Celeste::Editor::MapEditor::undoStack", this->undoStack);
    result.Add("Celeste::Editor::MapEditor::redoStack", this->redoStack);
}
#endif

} // namespace Editor
} // namespace Celeste
