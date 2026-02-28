#include "Editor/LevelTemplate.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/details/dispose_guard.h>
#include <system/convert.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "Monocle/Scene.h"
#include "Monocle/Grid.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "LevelData.h"
#include "EntityData.h"
#include "Editor/LevelTemplateType.h"


using namespace Monocle;
namespace Celeste {

namespace Editor {

RTTI_INFO_IMPL_HASH(3942774504u, ::Celeste::Editor::LevelTemplate, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Color LevelTemplate::bgTilesColor = Microsoft::Xna::Framework::Color::get_DarkSlateGray() * 0.5f;
System::ArrayPtr<Microsoft::Xna::Framework::Color> LevelTemplate::fgTilesColor;
Microsoft::Xna::Framework::Color LevelTemplate::inactiveBorderColor = Microsoft::Xna::Framework::Color::get_DarkSlateGray();
Microsoft::Xna::Framework::Color LevelTemplate::selectedBorderColor = Microsoft::Xna::Framework::Color::get_Red();
Microsoft::Xna::Framework::Color LevelTemplate::hoveredBorderColor = Microsoft::Xna::Framework::Color::get_Yellow();
Microsoft::Xna::Framework::Color LevelTemplate::dummyBgTilesColor = Microsoft::Xna::Framework::Color::get_DarkSlateGray() * 0.5f;
Microsoft::Xna::Framework::Color LevelTemplate::dummyFgTilesColor = Microsoft::Xna::Framework::Color::get_LightGray();
Microsoft::Xna::Framework::Color LevelTemplate::dummyInactiveBorderColor = Microsoft::Xna::Framework::Color::get_DarkOrange();
Microsoft::Xna::Framework::Color LevelTemplate::firstBorderColor = Microsoft::Xna::Framework::Color::get_Aqua();

LevelTemplate::__StaticConstructor__ LevelTemplate::s_constructor__;

Microsoft::Xna::Framework::Vector2 LevelTemplate::get_resizeHoldSize()
{
    return Microsoft::Xna::Framework::Vector2((float)System::Math::Min(this->Width, 4), (float)System::Math::Min(this->Height, 4));
}

Microsoft::Xna::Framework::Rectangle LevelTemplate::get_Rect()
{
    return Microsoft::Xna::Framework::Rectangle(this->X, this->Y, this->Width, this->Height);
}

int32_t LevelTemplate::get_Left()
{
    return this->X;
}

void LevelTemplate::set_Left(int32_t value)
{
    this->X = value;
}

int32_t LevelTemplate::get_Top()
{
    return this->Y;
}

void LevelTemplate::set_Top(int32_t value)
{
    this->Y = value;
}

int32_t LevelTemplate::get_Right()
{
    return this->X + this->Width;
}

void LevelTemplate::set_Right(int32_t value)
{
    this->X = value - this->Width;
}

int32_t LevelTemplate::get_Bottom()
{
    return this->Y + this->Height;
}

void LevelTemplate::set_Bottom(int32_t value)
{
    this->Y = value - this->Height;
}

LevelTemplate::LevelTemplate(System::SharedPtr<LevelData> data) : Type(((Celeste::Editor::LevelTemplateType)0)), X(0)
    , Y(0), Width(0), Height(0), ActualWidth(0), ActualHeight(0), Dummy(false), EditorColorIndex(0)
    , solids(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>>())
    , backs(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Name = data->Name;
    this->EditorColorIndex = data->EditorColorIndex;
    this->X = data->Bounds.X / 8;
    this->Y = data->Bounds.Y / 8;
    this->ActualWidth = data->Bounds.Width;
    this->ActualHeight = data->Bounds.Height;
    this->Width = (int32_t)System::Math::Ceiling((double)((float)this->ActualWidth / 8.f));
    this->Height = (int32_t)System::Math::Ceiling((double)((float)this->ActualHeight / 8.f));
    this->Grid = System::MakeObject<Monocle::Grid>(8.f, 8.f, data->Solids);
    this->Back = System::MakeObject<Monocle::Grid>(8.f, 8.f, data->Bg);
    for (int32_t i = 0; i < this->Height; i++)
    {
        for (int32_t j = 0; j < this->Width; j++)
        {
            int32_t num = 0;
            while (j + num < this->Width && this->Back->idx_get(j + num, i) && !this->Grid->idx_get(j + num, i))
            {
                num++;
            }
            if (num > 0)
            {
                this->backs->Add(Microsoft::Xna::Framework::Rectangle(j, i, num, 1));
                j += num - 1;
            }
        }
        for (int32_t k = 0; k < this->Width; k++)
        {
            int32_t num2 = 0;
            while (k + num2 < this->Width && this->Grid->idx_get(k + num2, i))
            {
                num2++;
            }
            if (num2 > 0)
            {
                this->solids->Add(Microsoft::Xna::Framework::Rectangle(k, i, num2, 1));
                k += num2 - 1;
            }
        }
    }
    this->Spawns = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>();
    
    {
        auto value_enumerator = (data->Spawns)->GetEnumerator();
        while (value_enumerator->MoveNext())
        {
            auto&& value = value_enumerator->get_Current();
            
            this->Spawns->Add(value / 8.f - Microsoft::Xna::Framework::Vector2((float)this->X, (float)this->Y));
        }
    }
    this->Strawberries = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>();
    this->StrawberryMetadata = System::MakeObject<System::Collections::Generic::List<System::String>>();
    this->Checkpoints = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>();
    this->Jumpthrus = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>>();
    
    {
        auto entityData_enumerator = (data->Entities)->GetEnumerator();
        while (entityData_enumerator->MoveNext())
        {
            auto&& entityData = entityData_enumerator->get_Current();
            
            if (System::ObjectExt::Equals(entityData->Name, u"strawberry") || System::ObjectExt::Equals(entityData->Name, u"snowberry"))
            {
                this->Strawberries->Add(entityData->Position / 8.f);
                this->StrawberryMetadata->Add(System::Convert::ToString(entityData->Int(u"checkpointID", 0)) + u":" + entityData->Int(u"order", 0));
            }
            else if (System::ObjectExt::Equals(entityData->Name, u"checkpoint"))
            {
                this->Checkpoints->Add(entityData->Position / 8.f);
            }
            else if (System::ObjectExt::Equals(entityData->Name, u"jumpThru"))
            {
                this->Jumpthrus->Add(Microsoft::Xna::Framework::Rectangle((int32_t)(entityData->Position.X / 8.f), (int32_t)(entityData->Position.Y / 8.f), entityData->Width / 8, 1));
            }
        }
    }
    this->Dummy = data->Dummy;
    this->Type = Celeste::Editor::LevelTemplateType::Level;
}

LevelTemplate::LevelTemplate(int32_t x, int32_t y, int32_t w, int32_t h)
    : Type(((Celeste::Editor::LevelTemplateType)0)), X(0), Y(0), Width(0), Height(0), ActualWidth(0), ActualHeight(0)
    , Dummy(false), EditorColorIndex(0)
    , solids(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>>())
    , backs(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>>())
{
    this->Name = u"FILLER";
    this->X = x;
    this->Y = y;
    this->Width = w;
    this->Height = h;
    this->ActualWidth = w * 8;
    this->ActualHeight = h * 8;
    this->Type = Celeste::Editor::LevelTemplateType::Filler;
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
void LevelTemplate::RenderContents(System::SharedPtr<Monocle::Camera> camera, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LevelTemplate>>> allLevels)
{
    if (this->Type == Celeste::Editor::LevelTemplateType::Level)
    {
        bool flag = false;
        if (Engine::get_Scene()->BetweenInterval(0.1f))
        {
            auto levelTemplate_enumerator = (allLevels)->GetEnumerator();
            while (levelTemplate_enumerator->MoveNext())
            {
                auto&& levelTemplate = levelTemplate_enumerator->get_Current();
                
                if (levelTemplate != this && levelTemplate->get_Rect().Intersects(this->get_Rect()))
                {
                    flag = true;
                    break;
                }
            }
        }
        Draw::Rect((float)this->X, (float)this->Y, (float)this->Width, (float)this->Height, (flag ? Microsoft::Xna::Framework::Color::get_Red() : Microsoft::Xna::Framework::Color::get_Black()) * 0.5f);
        
        {
            auto rectangle_enumerator = (this->backs)->GetEnumerator();
            while (rectangle_enumerator->MoveNext())
            {
                auto&& rectangle = rectangle_enumerator->get_Current();
                
                Draw::Rect((float)(this->X + rectangle.X), (float)(this->Y + rectangle.Y), (float)rectangle.Width, (float)rectangle.Height, this->Dummy ? LevelTemplate::dummyBgTilesColor : LevelTemplate::bgTilesColor);
            }
        }
        
        {
            auto rectangle2_enumerator = (this->solids)->GetEnumerator();
            while (rectangle2_enumerator->MoveNext())
            {
                auto&& rectangle2 = rectangle2_enumerator->get_Current();
                
                Draw::Rect((float)(this->X + rectangle2.X), (float)(this->Y + rectangle2.Y), (float)rectangle2.Width, (float)rectangle2.Height, this->Dummy ? LevelTemplate::dummyFgTilesColor : LevelTemplate::fgTilesColor[this->EditorColorIndex]);
            }
        }
        
        {
            auto vector_enumerator = (this->Spawns)->GetEnumerator();
            while (vector_enumerator->MoveNext())
            {
                auto&& vector = vector_enumerator->get_Current();
                
                Draw::Rect((float)this->X + vector.X, (float)this->Y + vector.Y - 1.f, 1.f, 1.f, Microsoft::Xna::Framework::Color::get_Red());
            }
        }
        
        {
            auto vector2_enumerator = (this->Strawberries)->GetEnumerator();
            while (vector2_enumerator->MoveNext())
            {
                auto&& vector2 = vector2_enumerator->get_Current();
                
                Draw::HollowRect((float)this->X + vector2.X - 1.f, (float)this->Y + vector2.Y - 2.f, 3.f, 3.f, Microsoft::Xna::Framework::Color::get_LightPink());
            }
        }
        
        {
            auto vector3_enumerator = (this->Checkpoints)->GetEnumerator();
            while (vector3_enumerator->MoveNext())
            {
                auto&& vector3 = vector3_enumerator->get_Current();
                
                Draw::HollowRect((float)this->X + vector3.X - 1.f, (float)this->Y + vector3.Y - 2.f, 3.f, 3.f, Microsoft::Xna::Framework::Color::get_Lime());
            }
        }
        {
            System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>::Enumerator> enumerator2 = System::ExplicitCast<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>::Enumerator>(this->Jumpthrus->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator2});
            // ------------------------------------------
            
            try
            {
                while (enumerator2->MoveNext())
                {
                    Microsoft::Xna::Framework::Rectangle rectangle3 = enumerator2->get_Current();
                    Draw::Rect((float)(this->X + rectangle3.X), (float)(this->Y + rectangle3.Y), (float)rectangle3.Width, 1.f, Microsoft::Xna::Framework::Color::get_Yellow());
                }
                return;
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
    }
    Draw::Rect((float)this->X, (float)this->Y, (float)this->Width, (float)this->Height, LevelTemplate::dummyFgTilesColor);
    Draw::Rect((float)(this->X + this->Width) - this->get_resizeHoldSize().X, (float)(this->Y + this->Height) - this->get_resizeHoldSize().Y, this->get_resizeHoldSize().X, this->get_resizeHoldSize().Y, Microsoft::Xna::Framework::Color::get_Orange());
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void LevelTemplate::RenderOutline(System::SharedPtr<Monocle::Camera> camera)
{
    float t = 1.f / camera->get_Zoom() * 2.f;
    if (this->Check(Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        this->Outline((float)(this->X + 1), (float)(this->Y + 1), (float)(this->Width - 2), (float)(this->Height - 2), t, LevelTemplate::firstBorderColor);
    }
    this->Outline((float)this->X, (float)this->Y, (float)this->Width, (float)this->Height, t, this->Dummy ? LevelTemplate::dummyInactiveBorderColor : LevelTemplate::inactiveBorderColor);
}

void LevelTemplate::RenderHighlight(System::SharedPtr<Monocle::Camera> camera, bool hovered, bool selected)
{
    if (selected || hovered)
    {
        float t = 1.f / camera->get_Zoom() * 2.f;
        this->Outline((float)this->X, (float)this->Y, (float)this->Width, (float)this->Height, t, hovered ? LevelTemplate::hoveredBorderColor : LevelTemplate::selectedBorderColor);
    }
}

void LevelTemplate::Outline(float x, float y, float w, float h, float t, Microsoft::Xna::Framework::Color color)
{
    Draw::Line(x, y, x + w, y, color, t);
    Draw::Line(x + w, y, x + w, y + h, color, t);
    Draw::Line(x, y + h, x + w, y + h, color, t);
    Draw::Line(x, y, x, y + h, color, t);
}

bool LevelTemplate::Check(Microsoft::Xna::Framework::Vector2 point)
{
    return point.X >= (float)this->get_Left() && point.Y >= (float)this->get_Top() && point.X < (float)this->get_Right() && point.Y < (float)this->get_Bottom();
}

bool LevelTemplate::Check(Microsoft::Xna::Framework::Rectangle rect)
{
    return this->get_Rect().Intersects(rect);
}

void LevelTemplate::StartMoving()
{
    this->moveAnchor = Microsoft::Xna::Framework::Vector2((float)this->X, (float)this->Y);
}

void LevelTemplate::Move(Microsoft::Xna::Framework::Vector2 relativeMove, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LevelTemplate>>> allLevels, bool snap)
{
    this->X = (int32_t)(this->moveAnchor.X + relativeMove.X);
    this->Y = (int32_t)(this->moveAnchor.Y + relativeMove.Y);
    if (snap)
    {
        auto levelTemplate_enumerator = (allLevels)->GetEnumerator();
        while (levelTemplate_enumerator->MoveNext())
        {
            auto&& levelTemplate = levelTemplate_enumerator->get_Current();
            
            if (levelTemplate != this)
            {
                if (this->get_Bottom() >= levelTemplate->get_Top() && this->get_Top() <= levelTemplate->get_Bottom())
                {
                    bool flag = System::Math::Abs(this->get_Left() - levelTemplate->get_Right()) < 3;
                    bool flag2 = System::Math::Abs(this->get_Right() - levelTemplate->get_Left()) < 3;
                    if (flag)
                    {
                        this->set_Left(levelTemplate->get_Right());
                    }
                    else if (flag2)
                    {
                        this->set_Right(levelTemplate->get_Left());
                    }
                    if (flag || flag2)
                    {
                        if (System::Math::Abs(this->get_Top() - levelTemplate->get_Top()) < 3)
                        {
                            this->set_Top(levelTemplate->get_Top());
                        }
                        else if (System::Math::Abs(this->get_Bottom() - levelTemplate->get_Bottom()) < 3)
                        {
                            this->set_Bottom(levelTemplate->get_Bottom());
                        }
                    }
                }
                if (this->get_Right() >= levelTemplate->get_Left() && this->get_Left() <= levelTemplate->get_Right())
                {
                    bool flag3 = System::Math::Abs(this->get_Top() - levelTemplate->get_Bottom()) < 5;
                    bool flag4 = System::Math::Abs(this->get_Bottom() - levelTemplate->get_Top()) < 5;
                    if (flag3)
                    {
                        this->set_Top(levelTemplate->get_Bottom());
                    }
                    else if (flag4)
                    {
                        this->set_Bottom(levelTemplate->get_Top());
                    }
                    if (flag3 || flag4)
                    {
                        if (System::Math::Abs(this->get_Left() - levelTemplate->get_Left()) < 3)
                        {
                            this->set_Left(levelTemplate->get_Left());
                        }
                        else if (System::Math::Abs(this->get_Right() - levelTemplate->get_Right()) < 3)
                        {
                            this->set_Right(levelTemplate->get_Right());
                        }
                    }
                }
            }
        }
    }
}

void LevelTemplate::StartResizing()
{
    this->resizeAnchor = Microsoft::Xna::Framework::Vector2((float)this->Width, (float)this->Height);
}

void LevelTemplate::Resize(Microsoft::Xna::Framework::Vector2 relativeMove)
{
    this->Width = System::Math::Max(1, (int32_t)(this->resizeAnchor.X + relativeMove.X));
    this->Height = System::Math::Max(1, (int32_t)(this->resizeAnchor.Y + relativeMove.Y));
    this->ActualWidth = this->Width * 8;
    this->ActualHeight = this->Height * 8;
}

bool LevelTemplate::ResizePosition(Microsoft::Xna::Framework::Vector2 mouse)
{
    return mouse.X > (float)(this->X + this->Width) - this->get_resizeHoldSize().X && mouse.Y > (float)(this->Y + this->Height) - this->get_resizeHoldSize().Y && mouse.X < (float)(this->X + this->Width) && mouse.Y < (float)(this->Y + this->Height);
}

LevelTemplate::__StaticConstructor__::__StaticConstructor__()
{
    fgTilesColor = System::MakeArray<Microsoft::Xna::Framework::Color>({Microsoft::Xna::Framework::Color::get_White(), Calc::HexToColor(u"f6735e"), Calc::HexToColor(u"85f65e"), Calc::HexToColor(u"37d7e3"), Calc::HexToColor(u"376be3"), Calc::HexToColor(u"c337e3"), Calc::HexToColor(u"e33773")});
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void LevelTemplate::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Editor::LevelTemplate::Type", this->Type);
    result.Add("Celeste::Editor::LevelTemplate::Grid", this->Grid);
    result.Add("Celeste::Editor::LevelTemplate::Back", this->Back);
    result.Add("Celeste::Editor::LevelTemplate::Spawns", this->Spawns);
    result.Add("Celeste::Editor::LevelTemplate::Strawberries", this->Strawberries);
    result.Add("Celeste::Editor::LevelTemplate::StrawberryMetadata", this->StrawberryMetadata);
    result.Add("Celeste::Editor::LevelTemplate::Checkpoints", this->Checkpoints);
    result.Add("Celeste::Editor::LevelTemplate::Jumpthrus", this->Jumpthrus);
    result.Add("Celeste::Editor::LevelTemplate::moveAnchor", this->moveAnchor);
    result.Add("Celeste::Editor::LevelTemplate::resizeAnchor", this->resizeAnchor);
    result.Add("Celeste::Editor::LevelTemplate::solids", this->solids);
    result.Add("Celeste::Editor::LevelTemplate::backs", this->backs);
}
#endif

} // namespace Editor
} // namespace Celeste
