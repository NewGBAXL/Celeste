#include "Monocle/AutotileData.h"

#include <xml/xml_element.h>
#include <system/scope_guard.h>
#include <system/random.h>

#include "Monocle/Tiler.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(4027724192u, ::Monocle::AutotileData, ThisTypeBaseTypesInfo);

AutotileData::AutotileData(System::SharedPtr<System::Xml::XmlElement> xml)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Center = Calc::ReadCSVInt(Calc::ChildText(xml, u"Center", u""));
    this->Single = Calc::ReadCSVInt(Calc::ChildText(xml, u"Single", u""));
    this->SingleHorizontalLeft = Calc::ReadCSVInt(Calc::ChildText(xml, u"SingleHorizontalLeft", u""));
    this->SingleHorizontalCenter = Calc::ReadCSVInt(Calc::ChildText(xml, u"SingleHorizontalCenter", u""));
    this->SingleHorizontalRight = Calc::ReadCSVInt(Calc::ChildText(xml, u"SingleHorizontalRight", u""));
    this->SingleVerticalTop = Calc::ReadCSVInt(Calc::ChildText(xml, u"SingleVerticalTop", u""));
    this->SingleVerticalCenter = Calc::ReadCSVInt(Calc::ChildText(xml, u"SingleVerticalCenter", u""));
    this->SingleVerticalBottom = Calc::ReadCSVInt(Calc::ChildText(xml, u"SingleVerticalBottom", u""));
    this->Top = Calc::ReadCSVInt(Calc::ChildText(xml, u"Top", u""));
    this->Bottom = Calc::ReadCSVInt(Calc::ChildText(xml, u"Bottom", u""));
    this->Left = Calc::ReadCSVInt(Calc::ChildText(xml, u"Left", u""));
    this->Right = Calc::ReadCSVInt(Calc::ChildText(xml, u"Right", u""));
    this->TopLeft = Calc::ReadCSVInt(Calc::ChildText(xml, u"TopLeft", u""));
    this->TopRight = Calc::ReadCSVInt(Calc::ChildText(xml, u"TopRight", u""));
    this->BottomLeft = Calc::ReadCSVInt(Calc::ChildText(xml, u"BottomLeft", u""));
    this->BottomRight = Calc::ReadCSVInt(Calc::ChildText(xml, u"BottomRight", u""));
    this->InsideTopLeft = Calc::ReadCSVInt(Calc::ChildText(xml, u"InsideTopLeft", u""));
    this->InsideTopRight = Calc::ReadCSVInt(Calc::ChildText(xml, u"InsideTopRight", u""));
    this->InsideBottomLeft = Calc::ReadCSVInt(Calc::ChildText(xml, u"InsideBottomLeft", u""));
    this->InsideBottomRight = Calc::ReadCSVInt(Calc::ChildText(xml, u"InsideBottomRight", u""));
}

int32_t AutotileData::TileHandler()
{
    if (Tiler::get_Left() && Tiler::get_Right() && Tiler::get_Up() && Tiler::get_Down() && Tiler::get_UpLeft() && Tiler::get_UpRight() && Tiler::get_DownLeft() && Tiler::get_DownRight())
    {
        return this->GetTileID(this->Center);
    }
    if (!Tiler::get_Up() && !Tiler::get_Down())
    {
        if (Tiler::get_Left() && Tiler::get_Right())
        {
            return this->GetTileID(this->SingleHorizontalCenter);
        }
        if (!Tiler::get_Left() && !Tiler::get_Right())
        {
            return this->GetTileID(this->Single);
        }
        if (Tiler::get_Left())
        {
            return this->GetTileID(this->SingleHorizontalRight);
        }
        return this->GetTileID(this->SingleHorizontalLeft);
    }
    else if (!Tiler::get_Left() && !Tiler::get_Right())
    {
        if (Tiler::get_Up() && Tiler::get_Down())
        {
            return this->GetTileID(this->SingleVerticalCenter);
        }
        if (Tiler::get_Down())
        {
            return this->GetTileID(this->SingleVerticalTop);
        }
        return this->GetTileID(this->SingleVerticalBottom);
    }
    else
    {
        if (Tiler::get_Up() && Tiler::get_Down() && Tiler::get_Left() && !Tiler::get_Right())
        {
            return this->GetTileID(this->Right);
        }
        if (Tiler::get_Up() && Tiler::get_Down() && !Tiler::get_Left() && Tiler::get_Right())
        {
            return this->GetTileID(this->Left);
        }
        if (Tiler::get_Up() && !Tiler::get_Left() && Tiler::get_Right() && !Tiler::get_Down())
        {
            return this->GetTileID(this->BottomLeft);
        }
        if (Tiler::get_Up() && Tiler::get_Left() && !Tiler::get_Right() && !Tiler::get_Down())
        {
            return this->GetTileID(this->BottomRight);
        }
        if (Tiler::get_Down() && Tiler::get_Right() && !Tiler::get_Left() && !Tiler::get_Up())
        {
            return this->GetTileID(this->TopLeft);
        }
        if (Tiler::get_Down() && !Tiler::get_Right() && Tiler::get_Left() && !Tiler::get_Up())
        {
            return this->GetTileID(this->TopRight);
        }
        if (Tiler::get_Up() && Tiler::get_Down() && !Tiler::get_DownRight() && Tiler::get_DownLeft())
        {
            return this->GetTileID(this->InsideTopLeft);
        }
        if (Tiler::get_Up() && Tiler::get_Down() && Tiler::get_DownRight() && !Tiler::get_DownLeft())
        {
            return this->GetTileID(this->InsideTopRight);
        }
        if (Tiler::get_Up() && Tiler::get_Down() && Tiler::get_UpLeft() && !Tiler::get_UpRight())
        {
            return this->GetTileID(this->InsideBottomLeft);
        }
        if (Tiler::get_Up() && Tiler::get_Down() && !Tiler::get_UpLeft() && Tiler::get_UpRight())
        {
            return this->GetTileID(this->InsideBottomRight);
        }
        if (!Tiler::get_Down())
        {
            return this->GetTileID(this->Bottom);
        }
        return this->GetTileID(this->Top);
    }
}

int32_t AutotileData::GetTileID(System::ArrayPtr<int32_t> choices)
{
    if (choices->get_Length() == 0)
    {
        return -1;
    }
    if (choices->get_Length() == 1)
    {
        return choices[0];
    }
    return Calc::Choose(Calc::Random, choices);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AutotileData::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::AutotileData::Center", this->Center);
    result.Add("Monocle::AutotileData::Single", this->Single);
    result.Add("Monocle::AutotileData::SingleHorizontalLeft", this->SingleHorizontalLeft);
    result.Add("Monocle::AutotileData::SingleHorizontalCenter", this->SingleHorizontalCenter);
    result.Add("Monocle::AutotileData::SingleHorizontalRight", this->SingleHorizontalRight);
    result.Add("Monocle::AutotileData::SingleVerticalTop", this->SingleVerticalTop);
    result.Add("Monocle::AutotileData::SingleVerticalCenter", this->SingleVerticalCenter);
    result.Add("Monocle::AutotileData::SingleVerticalBottom", this->SingleVerticalBottom);
    result.Add("Monocle::AutotileData::Top", this->Top);
    result.Add("Monocle::AutotileData::Bottom", this->Bottom);
    result.Add("Monocle::AutotileData::Left", this->Left);
    result.Add("Monocle::AutotileData::Right", this->Right);
    result.Add("Monocle::AutotileData::TopLeft", this->TopLeft);
    result.Add("Monocle::AutotileData::TopRight", this->TopRight);
    result.Add("Monocle::AutotileData::BottomLeft", this->BottomLeft);
    result.Add("Monocle::AutotileData::BottomRight", this->BottomRight);
    result.Add("Monocle::AutotileData::InsideTopLeft", this->InsideTopLeft);
    result.Add("Monocle::AutotileData::InsideTopRight", this->InsideTopRight);
    result.Add("Monocle::AutotileData::InsideBottomLeft", this->InsideBottomLeft);
    result.Add("Monocle::AutotileData::InsideBottomRight", this->InsideBottomRight);
}
#endif

} // namespace Monocle
