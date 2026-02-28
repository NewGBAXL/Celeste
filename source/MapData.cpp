#include "MapData.h"

#include <system/type_info.h>
#include <system/text/regularexpressions/regex.h>
#include <system/string_comparison.h>
#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/object_ext.h>
#include <system/multi_array.h>
#include <system/math.h>
#include <system/linq/enumerable.h>
#include <system/io/path.h>
#include <system/io/file.h>
#include <system/globalization/culture_info.h>
#include <system/exceptions.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>

#include "WindSnowFG.h"
#include "Tentacles.h"
#include "StarsBG.h"
#include "Starfield.h"
#include "StardustFG.h"
#include "Snow.h"
#include "ReflectionFG.h"
#include "RainFG.h"
#include "Planets.h"
#include "Petals.h"
#include "Parallax.h"
#include "NorthernLights.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "ModeProperties.h"
#include "MirrorFG.h"
#include "LevelData.h"
#include "Level.h"
#include "HeatWave.h"
#include "Godrays.h"
#include "GFX.h"
#include "FinalBossStarfield.h"
#include "EntityData.h"
#include "DreamStars.h"
#include "CoreStarsFG.h"
#include "CheckpointData.h"
#include "BlackholeBG.h"
#include "Backdrop.h"
#include "AreaMode.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(594624029u, ::Celeste::MapData, ThisTypeBaseTypesInfo);

System::String MapData::get_Filename()
{
    return this->Data->Mode[(int32_t)this->Area.Mode]->Path;
}

System::String MapData::get_Filepath()
{
    return System::IO::Path::Combine(Engine::get_ContentDirectory(), u"Maps", this->get_Filename() + u".bin");
}

Microsoft::Xna::Framework::Rectangle MapData::get_TileBounds()
{
    return Microsoft::Xna::Framework::Rectangle(this->Bounds.X / 8, this->Bounds.Y / 8, (int32_t)System::Math::Ceiling((double)((float)this->Bounds.Width / 8.f)), (int32_t)System::Math::Ceiling((double)((float)this->Bounds.Height / 8.f)));
}

int32_t MapData::get_LoadSeed()
{
    int32_t num = 0;
    
    {
        const System::String& str_ = this->Data->Name;
        for (int i_ = 0; i_ < str_.get_Length(); ++i_)
        {
            char16_t c = str_[i_];
            
            num += (int32_t)c;
        }}
    return num;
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
int32_t MapData::get_LevelCount()
{
    int32_t num = 0;
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LevelData>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<LevelData>>::Enumerator>(this->Levels->GetEnumerator());
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
        // ------------------------------------------
        
        try
        {
            while (enumerator->MoveNext())
            {
                if (!enumerator->get_Current()->Dummy)
                {
                    num++;
                }
            }
        }
        catch(...)
        {
            __dispose_guard_0.SetCurrentException(std::current_exception());
        }
    }
    return num;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

MapData::MapData(AreaKey area) : DetectedStrawberries(0), DetectedRemixNotes(false), DetectedHeartGem(false)
    , Levels(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<LevelData>>>())
    , Filler(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>>())
    , Strawberries(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<EntityData>>>())
    , Goldenberries(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<EntityData>>>())
    , BackgroundColor(Microsoft::Xna::Framework::Color::get_Black())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Area = area;
    this->Data = AreaData::Areas->idx_get(this->Area.ID);
    this->ModeData = this->Data->Mode[(int32_t)this->Area.Mode];
    this->Load();
}

System::SharedPtr<LevelData> MapData::GetTransitionTarget(System::SharedPtr<Level> level, Microsoft::Xna::Framework::Vector2 position)
{
    return this->GetAt(position);
}

bool MapData::CanTransitionTo(System::SharedPtr<Level> level, Microsoft::Xna::Framework::Vector2 position)
{
    System::SharedPtr<LevelData> transitionTarget = this->GetTransitionTarget(level, position);
    return transitionTarget != nullptr && !transitionTarget->Dummy;
}

void MapData::Reload()
{
    this->Load();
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
void MapData::Load()
{
    if (!System::IO::File::Exists(this->get_Filepath()))
    {
        return;
    }
    this->Strawberries = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<EntityData>>>();
    System::SharedPtr<BinaryPacker::Element> element = BinaryPacker::FromBinary(this->get_Filepath());
    if (!System::ObjectExt::Equals(element->Package, this->ModeData->Path))
    {
        throw System::Exception(u"Corrupted Level Data");
    }
    
    {
        auto element2_enumerator = (element->Children)->GetEnumerator();
        while (element2_enumerator->MoveNext())
        {
            auto&& element2 = element2_enumerator->get_Current();
            
            if (element2->Name == u"levels")
            {
                this->Levels = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<LevelData>>>();
                {
                    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<BinaryPacker::Element>>::Enumerator> enumerator2 = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<BinaryPacker::Element>>::Enumerator>(element2->Children->GetEnumerator());
                    // Clearing resources under 'using' statement
                    System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator2});
                    // ------------------------------------------
                    
                    try
                    {
                        while (enumerator2->MoveNext())
                        {
                            System::SharedPtr<BinaryPacker::Element> data = enumerator2->get_Current();
                            System::SharedPtr<LevelData> levelData = System::MakeObject<LevelData>(data);
                            this->DetectedStrawberries += levelData->Strawberries;
                            if (levelData->HasGem)
                            {
                                this->DetectedRemixNotes = true;
                            }
                            if (levelData->HasHeartGem)
                            {
                                this->DetectedHeartGem = true;
                            }
                            this->Levels->Add(levelData);
                        }
                        continue;
                    }
                    catch(...)
                    {
                        __dispose_guard_0.SetCurrentException(std::current_exception());
                    }
                }
            }
            if (element2->Name == u"Filler")
            {
                this->Filler = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>>();
                if (element2->Children == nullptr)
                {
                    continue;
                }
                {
                    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<BinaryPacker::Element>>::Enumerator> enumerator2 = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<BinaryPacker::Element>>::Enumerator>(element2->Children->GetEnumerator());
                    // Clearing resources under 'using' statement
                    System::Details::DisposeGuard<1> __dispose_guard_1({ enumerator2});
                    // ------------------------------------------
                    
                    try
                    {
                        while (enumerator2->MoveNext())
                        {
                            System::SharedPtr<BinaryPacker::Element> element3 = enumerator2->get_Current();
                            this->Filler->Add(Microsoft::Xna::Framework::Rectangle(System::ExplicitCast<int32_t>(element3->Attributes->idx_get(u"x")), System::ExplicitCast<int32_t>(element3->Attributes->idx_get(u"y")), System::ExplicitCast<int32_t>(element3->Attributes->idx_get(u"w")), System::ExplicitCast<int32_t>(element3->Attributes->idx_get(u"h"))));
                        }
                        continue;
                    }
                    catch(...)
                    {
                        __dispose_guard_1.SetCurrentException(std::current_exception());
                    }
                }
            }
            if (element2->Name == u"Style")
            {
                if (element2->HasAttr(u"color"))
                {
                    this->BackgroundColor = Calc::HexToColor(element2->Attr(u"color", u""));
                }
                if (element2->Children != nullptr)
                {
                    auto element4_enumerator = (element2->Children)->GetEnumerator();
                    while (element4_enumerator->MoveNext())
                    {
                        auto&& element4 = element4_enumerator->get_Current();
                        
                        if (element4->Name == u"Backgrounds")
                        {
                            this->Background = element4;
                        }
                        else if (element4->Name == u"Foregrounds")
                        {
                            this->Foreground = element4;
                        }
                    }
                }
            }
        }
    }
    
    {
        auto levelData2_enumerator = (this->Levels)->GetEnumerator();
        while (levelData2_enumerator->MoveNext())
        {
            auto&& levelData2 = levelData2_enumerator->get_Current();
            
            auto entityData_enumerator = (levelData2->Entities)->GetEnumerator();
            while (entityData_enumerator->MoveNext())
            {
                auto&& entityData = entityData_enumerator->get_Current();
                
                if (entityData->Name == u"strawberry")
                {
                    this->Strawberries->Add(entityData);
                }
                else if (entityData->Name == u"goldenBerry")
                {
                    this->Goldenberries->Add(entityData);
                }
            }
        }
    }
    int32_t num = std::numeric_limits<int32_t>::max();
    int32_t num2 = std::numeric_limits<int32_t>::max();
    int32_t num3 = std::numeric_limits<int32_t>::lowest();
    int32_t num4 = std::numeric_limits<int32_t>::lowest();
    
    {
        auto levelData3_enumerator = (this->Levels)->GetEnumerator();
        while (levelData3_enumerator->MoveNext())
        {
            auto&& levelData3 = levelData3_enumerator->get_Current();
            
            if (levelData3->Bounds.get_Left() < num)
            {
                num = levelData3->Bounds.get_Left();
            }
            if (levelData3->Bounds.get_Top() < num2)
            {
                num2 = levelData3->Bounds.get_Top();
            }
            if (levelData3->Bounds.get_Right() > num3)
            {
                num3 = levelData3->Bounds.get_Right();
            }
            if (levelData3->Bounds.get_Bottom() > num4)
            {
                num4 = levelData3->Bounds.get_Bottom();
            }
        }
    }
    
    {
        auto rectangle_enumerator = (this->Filler)->GetEnumerator();
        while (rectangle_enumerator->MoveNext())
        {
            auto&& rectangle = rectangle_enumerator->get_Current();
            
            if (rectangle.get_Left() < num)
            {
                num = rectangle.get_Left();
            }
            if (rectangle.get_Top() < num2)
            {
                num2 = rectangle.get_Top();
            }
            if (rectangle.get_Right() > num3)
            {
                num3 = rectangle.get_Right();
            }
            if (rectangle.get_Bottom() > num4)
            {
                num4 = rectangle.get_Bottom();
            }
        }
    }
    int32_t num5 = 64;
    this->Bounds = Microsoft::Xna::Framework::Rectangle(num - num5, num2 - num5, num3 - num + num5 * 2, num4 - num2 + num5 * 2);
    this->ModeData->TotalStrawberries = 0;
    this->ModeData->StartStrawberries = 0;
    this->ModeData->StrawberriesByCheckpoint = System::MakeArray<std::vector<System::SharedPtr<EntityData>>>(10);
    RESIZE_MARRAY(i1, this->ModeData->StrawberriesByCheckpoint->data(), 25)
    RESIZE_MARRAY_END()
    
    int32_t num6 = 0;
    while (this->ModeData->Checkpoints != nullptr && num6 < this->ModeData->Checkpoints->get_Length())
    {
        if (this->ModeData->Checkpoints[num6] != nullptr)
        {
            this->ModeData->Checkpoints[num6]->Strawberries = 0;
        }
        num6++;
    }
    
    {
        auto entityData2_enumerator = (this->Strawberries)->GetEnumerator();
        while (entityData2_enumerator->MoveNext())
        {
            auto&& entityData2 = entityData2_enumerator->get_Current();
            
            if (!entityData2->Bool(u"moon", false))
            {
                int32_t num7 = entityData2->Int(u"checkpointID", 0);
                int32_t num8 = entityData2->Int(u"order", 0);
                if (this->ModeData->StrawberriesByCheckpoint[num7][num8] == nullptr)
                {
                    this->ModeData->StrawberriesByCheckpoint[num7][num8] = entityData2;
                }
                if (num7 == 0)
                {
                    this->ModeData->StartStrawberries++;
                }
                else if (this->ModeData->Checkpoints != nullptr)
                {
                    this->ModeData->Checkpoints[num7 - 1]->Strawberries++;
                }
                this->ModeData->TotalStrawberries++;
            }
        }
    }
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::ArrayPtr<int32_t> MapData::GetStrawberries(int32_t& total)
{
    total = 0;
    System::ArrayPtr<int32_t> array = System::MakeArray<int32_t>(10, 0);
    
    {
        auto levelData_enumerator = (this->Levels)->GetEnumerator();
        while (levelData_enumerator->MoveNext())
        {
            auto&& levelData = levelData_enumerator->get_Current();
            
            auto entityData_enumerator = (levelData->Entities)->GetEnumerator();
            while (entityData_enumerator->MoveNext())
            {
                auto&& entityData = entityData_enumerator->get_Current();
                
                if (entityData->Name == u"strawberry")
                {
                    total++;
                    array[entityData->Int(u"checkpointID", 0)]++;
                }
            }
        }
    }
    return array;
}

System::SharedPtr<LevelData> MapData::StartLevel()
{
    return this->GetAt(Microsoft::Xna::Framework::Vector2::get_Zero());
}

System::SharedPtr<LevelData> MapData::GetAt(Microsoft::Xna::Framework::Vector2 at)
{
    
    {
        auto levelData_enumerator = (this->Levels)->GetEnumerator();
        while (levelData_enumerator->MoveNext())
        {
            auto&& levelData = levelData_enumerator->get_Current();
            
            if (levelData->Check(at))
            {
                return levelData;
            }
        }
    }
    return nullptr;
}

System::SharedPtr<LevelData> MapData::Get(System::String levelName)
{
    
    {
        auto levelData_enumerator = (this->Levels)->GetEnumerator();
        while (levelData_enumerator->MoveNext())
        {
            auto&& levelData = levelData_enumerator->get_Current();
            
            if (System::ObjectExt::Equals(levelData->Name, levelName))
            {
                return levelData;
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
System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Backdrop>>> MapData::CreateBackdrops(System::SharedPtr<BinaryPacker::Element> data)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Backdrop>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Backdrop>>>();
    if (data != nullptr && data->Children != nullptr)
    {
        auto element_enumerator = (data->Children)->GetEnumerator();
        while (element_enumerator->MoveNext())
        {
            auto&& element = element_enumerator->get_Current();
            
            if (element->Name.Equals(u"apply", System::StringComparison::OrdinalIgnoreCase))
            {
                if (element->Children == nullptr)
                {
                    continue;
                }
                {
                    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<BinaryPacker::Element>>::Enumerator> enumerator2 = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<BinaryPacker::Element>>::Enumerator>(element->Children->GetEnumerator());
                    // Clearing resources under 'using' statement
                    System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator2});
                    // ------------------------------------------
                    
                    try
                    {
                        while (enumerator2->MoveNext())
                        {
                            System::SharedPtr<BinaryPacker::Element> child = enumerator2->get_Current();
                            list->Add(this->ParseBackdrop(child, element));
                        }
                        continue;
                    }
                    catch(...)
                    {
                        __dispose_guard_0.SetCurrentException(std::current_exception());
                    }
                }
            }
            list->Add(this->ParseBackdrop(element, nullptr));
        }
    }
    return list;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

System::SharedPtr<Backdrop> MapData::ParseBackdrop(System::SharedPtr<BinaryPacker::Element> child, System::SharedPtr<BinaryPacker::Element> above)
{
    System::SharedPtr<Backdrop> backdrop;
    if (child->Name.Equals(u"parallax", System::StringComparison::OrdinalIgnoreCase))
    {
        System::String id = child->Attr(u"texture", u"");
        System::String a = child->Attr(u"atlas", u"game");
        System::SharedPtr<MTexture> texture;
        if (a == u"game" && GFX::Game->Has(id))
        {
            texture = GFX::Game->idx_get(id);
        }
        else if (a == u"gui" && GFX::Gui->Has(id))
        {
            texture = GFX::Gui->idx_get(id);
        }
        else
        {
            texture = GFX::Misc->idx_get(id);
        }
        System::SharedPtr<Parallax> parallax = System::MakeObject<Parallax>(texture);
        backdrop = parallax;
        System::String text = u"";
        if (child->HasAttr(u"blendmode"))
        {
            text = child->Attr(u"blendmode", u"alphablend").ToLower();
        }
        else if (above != nullptr && above->HasAttr(u"blendmode"))
        {
            text = above->Attr(u"blendmode", u"alphablend").ToLower();
        }
        if (System::ObjectExt::Equals(text, u"additive"))
        {
            parallax->BlendState = Microsoft::Xna::Framework::Graphics::BlendState::Additive;
        }
        parallax->DoFadeIn = System::Boolean::Parse(child->Attr(u"fadeIn", u"false"));
    }
    else if (child->Name.Equals(u"snowfg", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<Snow>(true);
    }
    else if (child->Name.Equals(u"snowbg", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<Snow>(false);
    }
    else if (child->Name.Equals(u"windsnow", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<WindSnowFG>();
    }
    else if (child->Name.Equals(u"dreamstars", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<DreamStars>();
    }
    else if (child->Name.Equals(u"stars", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<StarsBG>();
    }
    else if (child->Name.Equals(u"mirrorfg", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<MirrorFG>();
    }
    else if (child->Name.Equals(u"reflectionfg", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<ReflectionFG>();
    }
    else if (child->Name.Equals(u"godrays", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<Godrays>();
    }
    else if (child->Name.Equals(u"tentacles", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<Tentacles>(System::Enum<Tentacles::Side>::Parse(child->Attr(u"side", u"Right")), Calc::HexToColor(child->Attr(u"color", u"")), child->AttrFloat(u"offset", 0.f));
    }
    else if (child->Name.Equals(u"northernlights", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<NorthernLights>();
    }
    else if (child->Name.Equals(u"bossStarField", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<FinalBossStarfield>();
    }
    else if (child->Name.Equals(u"petals", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<Petals>();
    }
    else if (child->Name.Equals(u"heatwave", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<HeatWave>();
    }
    else if (child->Name.Equals(u"corestarsfg", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<CoreStarsFG>();
    }
    else if (child->Name.Equals(u"starfield", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<Starfield>(Calc::HexToColor(child->Attr(u"color", u"")), child->AttrFloat(u"speed", 1.f));
    }
    else if (child->Name.Equals(u"planets", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<Planets>((int32_t)child->AttrFloat(u"count", 32.f), child->Attr(u"size", u"small"));
    }
    else if (child->Name.Equals(u"rain", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<RainFG>();
    }
    else if (child->Name.Equals(u"stardust", System::StringComparison::OrdinalIgnoreCase))
    {
        backdrop = System::MakeObject<StardustFG>();
    }
    else
    {
        if (!child->Name.Equals(u"blackhole", System::StringComparison::OrdinalIgnoreCase))
        {
            throw System::Exception(System::String(u"Background type ") + child->Name + u" does not exist");
        }
        backdrop = System::MakeObject<BlackholeBG>();
    }
    if (child->HasAttr(u"tag"))
    {
        backdrop->Tags->TryAdd(child->Attr(u"tag", u""));
    }
    if (above != nullptr && above->HasAttr(u"tag"))
    {
        backdrop->Tags->TryAdd(above->Attr(u"tag", u""));
    }
    if (child->HasAttr(u"x"))
    {
        backdrop->Position.X = child->AttrFloat(u"x", 0.f);
    }
    else if (above != nullptr && above->HasAttr(u"x"))
    {
        backdrop->Position.X = above->AttrFloat(u"x", 0.f);
    }
    if (child->HasAttr(u"y"))
    {
        backdrop->Position.Y = child->AttrFloat(u"y", 0.f);
    }
    else if (above != nullptr && above->HasAttr(u"y"))
    {
        backdrop->Position.Y = above->AttrFloat(u"y", 0.f);
    }
    if (child->HasAttr(u"scrollx"))
    {
        backdrop->Scroll.X = child->AttrFloat(u"scrollx", 0.f);
    }
    else if (above != nullptr && above->HasAttr(u"scrollx"))
    {
        backdrop->Scroll.X = above->AttrFloat(u"scrollx", 0.f);
    }
    if (child->HasAttr(u"scrolly"))
    {
        backdrop->Scroll.Y = child->AttrFloat(u"scrolly", 0.f);
    }
    else if (above != nullptr && above->HasAttr(u"scrolly"))
    {
        backdrop->Scroll.Y = above->AttrFloat(u"scrolly", 0.f);
    }
    if (child->HasAttr(u"speedx"))
    {
        backdrop->Speed.X = child->AttrFloat(u"speedx", 0.f);
    }
    else if (above != nullptr && above->HasAttr(u"speedx"))
    {
        backdrop->Speed.X = above->AttrFloat(u"speedx", 0.f);
    }
    if (child->HasAttr(u"speedy"))
    {
        backdrop->Speed.Y = child->AttrFloat(u"speedy", 0.f);
    }
    else if (above != nullptr && above->HasAttr(u"speedy"))
    {
        backdrop->Speed.Y = above->AttrFloat(u"speedy", 0.f);
    }
    backdrop->Color = Microsoft::Xna::Framework::Color::get_White();
    if (child->HasAttr(u"color"))
    {
        backdrop->Color = Calc::HexToColor(child->Attr(u"color", u""));
    }
    else if (above != nullptr && above->HasAttr(u"color"))
    {
        backdrop->Color = Calc::HexToColor(above->Attr(u"color", u""));
    }
    if (child->HasAttr(u"alpha"))
    {
        backdrop->Color *= child->AttrFloat(u"alpha", 0.f);
    }
    else if (above != nullptr && above->HasAttr(u"alpha"))
    {
        backdrop->Color *= above->AttrFloat(u"alpha", 0.f);
    }
    if (child->HasAttr(u"flipx"))
    {
        backdrop->FlipX = child->AttrBool(u"flipx", false);
    }
    else if (above != nullptr && above->HasAttr(u"flipx"))
    {
        backdrop->FlipX = above->AttrBool(u"flipx", false);
    }
    if (child->HasAttr(u"flipy"))
    {
        backdrop->FlipY = child->AttrBool(u"flipy", false);
    }
    else if (above != nullptr && above->HasAttr(u"flipy"))
    {
        backdrop->FlipY = above->AttrBool(u"flipy", false);
    }
    if (child->HasAttr(u"loopx"))
    {
        backdrop->LoopX = child->AttrBool(u"loopx", false);
    }
    else if (above != nullptr && above->HasAttr(u"loopx"))
    {
        backdrop->LoopX = above->AttrBool(u"loopx", false);
    }
    if (child->HasAttr(u"loopy"))
    {
        backdrop->LoopY = child->AttrBool(u"loopy", false);
    }
    else if (above != nullptr && above->HasAttr(u"loopy"))
    {
        backdrop->LoopY = above->AttrBool(u"loopy", false);
    }
    if (child->HasAttr(u"wind"))
    {
        backdrop->WindMultiplier = child->AttrFloat(u"wind", 0.f);
    }
    else if (above != nullptr && above->HasAttr(u"wind"))
    {
        backdrop->WindMultiplier = above->AttrFloat(u"wind", 0.f);
    }
    System::String text2;
    if (child->HasAttr(u"exclude"))
    {
        text2 = child->Attr(u"exclude", u"");
    }
    else if (above != nullptr && above->HasAttr(u"exclude"))
    {
        text2 = above->Attr(u"exclude", u"");
    }
    if (text2 != nullptr)
    {
        backdrop->ExcludeFrom = this->ParseLevelsList(text2);
    }
    System::String text3;
    if (child->HasAttr(u"only"))
    {
        text3 = child->Attr(u"only", u"");
    }
    else if (above != nullptr && above->HasAttr(u"only"))
    {
        text3 = above->Attr(u"only", u"");
    }
    if (text3 != nullptr)
    {
        backdrop->OnlyIn = this->ParseLevelsList(text3);
    }
    System::String text4;
    if (child->HasAttr(u"flag"))
    {
        text4 = child->Attr(u"flag", u"");
    }
    else if (above != nullptr && above->HasAttr(u"flag"))
    {
        text4 = above->Attr(u"flag", u"");
    }
    if (text4 != nullptr)
    {
        backdrop->OnlyIfFlag = text4;
    }
    System::String text5;
    if (child->HasAttr(u"notflag"))
    {
        text5 = child->Attr(u"notflag", u"");
    }
    else if (above != nullptr && above->HasAttr(u"notflag"))
    {
        text5 = above->Attr(u"notflag", u"");
    }
    if (text5 != nullptr)
    {
        backdrop->OnlyIfNotFlag = text5;
    }
    System::String text6;
    if (child->HasAttr(u"always"))
    {
        text6 = child->Attr(u"always", u"");
    }
    else if (above != nullptr && above->HasAttr(u"always"))
    {
        text6 = above->Attr(u"always", u"");
    }
    if (text6 != nullptr)
    {
        backdrop->AlsoIfFlag = text6;
    }
    System::Nullable<bool> dreaming;
    if (child->HasAttr(u"dreaming"))
    {
        dreaming = System::Nullable<bool>(child->AttrBool(u"dreaming", false));
    }
    else if (above != nullptr && above->HasAttr(u"dreaming"))
    {
        dreaming = System::Nullable<bool>(above->AttrBool(u"dreaming", false));
    }
    if (dreaming != nullptr)
    {
        backdrop->Dreaming = dreaming;
    }
    if (child->HasAttr(u"instantIn"))
    {
        backdrop->InstantIn = child->AttrBool(u"instantIn", false);
    }
    else if (above != nullptr && above->HasAttr(u"instantIn"))
    {
        backdrop->InstantIn = above->AttrBool(u"instantIn", false);
    }
    if (child->HasAttr(u"instantOut"))
    {
        backdrop->InstantOut = child->AttrBool(u"instantOut", false);
    }
    else if (above != nullptr && above->HasAttr(u"instantOut"))
    {
        backdrop->InstantOut = above->AttrBool(u"instantOut", false);
    }
    System::String text7;
    if (child->HasAttr(u"fadex"))
    {
        text7 = child->Attr(u"fadex", u"");
    }
    else if (above != nullptr && above->HasAttr(u"fadex"))
    {
        text7 = above->Attr(u"fadex", u"");
    }
    if (text7 != nullptr)
    {
        backdrop->FadeX = System::MakeObject<Backdrop::Fader>();
        System::ArrayPtr<System::String> array = text7.Split(System::MakeArray<char16_t>({u':'}));
        for (int32_t i = 0; i < array->get_Length(); i++)
        {
            System::ArrayPtr<System::String> array2 = array[i].Split(System::MakeArray<char16_t>({u','}));
            if (array2->get_Length() == 2)
            {
                System::ArrayPtr<System::String> array3 = array2[0].Split(System::MakeArray<char16_t>({u'-'}));
                System::ArrayPtr<System::String> array4 = array2[1].Split(System::MakeArray<char16_t>({u'-'}));
                float fadeFrom = System::Single::Parse(array4[0], System::Globalization::CultureInfo::get_InvariantCulture());
                float fadeTo = System::Single::Parse(array4[1], System::Globalization::CultureInfo::get_InvariantCulture());
                int32_t num = 1;
                int32_t num2 = 1;
                if (array3[0][0] == u'n')
                {
                    num = -1;
                    array3[0] = array3[0].Substring(1);
                }
                if (array3[1][0] == u'n')
                {
                    num2 = -1;
                    array3[1] = array3[1].Substring(1);
                }
                backdrop->FadeX->Add((float)(num * System::Int32::Parse(array3[0])), (float)(num2 * System::Int32::Parse(array3[1])), fadeFrom, fadeTo);
            }
        }
    }
    System::String text8;
    if (child->HasAttr(u"fadey"))
    {
        text8 = child->Attr(u"fadey", u"");
    }
    else if (above != nullptr && above->HasAttr(u"fadey"))
    {
        text8 = above->Attr(u"fadey", u"");
    }
    if (text8 != nullptr)
    {
        backdrop->FadeY = System::MakeObject<Backdrop::Fader>();
        System::ArrayPtr<System::String> array = text8.Split(System::MakeArray<char16_t>({u':'}));
        for (int32_t i = 0; i < array->get_Length(); i++)
        {
            System::ArrayPtr<System::String> array5 = array[i].Split(System::MakeArray<char16_t>({u','}));
            if (array5->get_Length() == 2)
            {
                System::ArrayPtr<System::String> array6 = array5[0].Split(System::MakeArray<char16_t>({u'-'}));
                System::ArrayPtr<System::String> array7 = array5[1].Split(System::MakeArray<char16_t>({u'-'}));
                float fadeFrom2 = System::Single::Parse(array7[0], System::Globalization::CultureInfo::get_InvariantCulture());
                float fadeTo2 = System::Single::Parse(array7[1], System::Globalization::CultureInfo::get_InvariantCulture());
                int32_t num3 = 1;
                int32_t num4 = 1;
                if (array6[0][0] == u'n')
                {
                    num3 = -1;
                    array6[0] = array6[0].Substring(1);
                }
                if (array6[1][0] == u'n')
                {
                    num4 = -1;
                    array6[1] = array6[1].Substring(1);
                }
                backdrop->FadeY->Add((float)(num3 * System::Int32::Parse(array6[0])), (float)(num4 * System::Int32::Parse(array6[1])), fadeFrom2, fadeTo2);
            }
        }
    }
    return backdrop;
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
System::SharedPtr<System::Collections::Generic::HashSet<System::String>> MapData::ParseLevelsList(System::String list)
{
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> hashSet = System::MakeObject<System::Collections::Generic::HashSet<System::String>>();
    System::ArrayPtr<System::String> array = list.Split(System::MakeArray<char16_t>({u','}));
    int32_t i = 0;
    while (i < array->get_Length())
    {
        System::String text = array[i];
        if (text.LINQ_Contains(u'*'))
        {
            System::String pattern = System::String(u"^") + System::Text::RegularExpressions::Regex::Escape(text).Replace(u"\\*", u".*") + u"$";
            {
                System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<LevelData>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<LevelData>>::Enumerator>(this->Levels->GetEnumerator());
                // Clearing resources under 'using' statement
                System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
                // ------------------------------------------
                
                try
                {
                    while (enumerator->MoveNext())
                    {
                        System::SharedPtr<LevelData> levelData = enumerator->get_Current();
                        if (System::Text::RegularExpressions::Regex::IsMatch(levelData->Name, pattern))
                        {
                            hashSet->TryAdd(levelData->Name);
                        }
                    }
                    goto IL_AA;
                }
                catch(...)
                {
                    __dispose_guard_0.SetCurrentException(std::current_exception());
                }
            }
            goto IL_A2;
        }
        goto IL_A2;
        IL_AA:
        i++;
        continue;
        IL_A2:
        hashSet->TryAdd(text);
        goto IL_AA;
    }
    return hashSet;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MapData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::MapData::Area", this->Area);
    result.Add("Celeste::MapData::Data", this->Data);
    result.Add("Celeste::MapData::ModeData", this->ModeData);
    result.Add("Celeste::MapData::Levels", this->Levels);
    result.Add("Celeste::MapData::Filler", this->Filler);
    result.Add("Celeste::MapData::Strawberries", this->Strawberries);
    result.Add("Celeste::MapData::Goldenberries", this->Goldenberries);
    result.Add("Celeste::MapData::BackgroundColor", this->BackgroundColor);
    result.Add("Celeste::MapData::Foreground", this->Foreground);
    result.Add("Celeste::MapData::Background", this->Background);
    result.Add("Celeste::MapData::Bounds", this->Bounds);
}
#endif

} // namespace Celeste
