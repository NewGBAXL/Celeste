#include "OuiJournalPage.h"

#include "OuiJournal.h"
#include "MTN.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Atlas.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3461343074u, ::Celeste::OuiJournalPage::Table, ThisTypeBaseTypesInfo);

const float OuiJournalPage::Table::headerHeight = 80.f;
const float OuiJournalPage::Table::headerBottomMargin = 20.f;
const float OuiJournalPage::Table::rowHeight = 60.f;

int32_t OuiJournalPage::Table::get_Rows()
{
    return this->rows->get_Count();
}

System::SharedPtr<OuiJournalPage::Row> OuiJournalPage::Table::get_Header()
{
    if (this->rows->get_Count() <= 0)
    {
        return nullptr;
    }
    return this->rows->idx_get(0);
}

System::SharedPtr<OuiJournalPage::Table> OuiJournalPage::Table::AddColumn(System::SharedPtr<OuiJournalPage::Cell> label)
{
    if (this->rows->get_Count() == 0)
    {
        this->AddRow();
    }
    this->rows->idx_get(0)->Add(label);
    return System::MakeSharedPtr(this);
}

System::SharedPtr<OuiJournalPage::Row> OuiJournalPage::Table::AddRow()
{
    System::SharedPtr<OuiJournalPage::Row> row = System::MakeObject<OuiJournalPage::Row>();
    this->rows->Add(row);
    return row;
}

float OuiJournalPage::Table::Height()
{
    return 100.f + 60.f * (float)(this->rows->get_Count() - 1);
}

void OuiJournalPage::Table::Render(Microsoft::Xna::Framework::Vector2 position)
{
    if (this->get_Header() == nullptr)
    {
        return;
    }
    float num = 0.f;
    float num2 = 0.f;
    for (int32_t i = 0; i < this->get_Header()->get_Count(); i++)
    {
        num2 += this->get_Header()->idx_get(i)->Width() + 20.f;
    }
    for (int32_t j = 0; j < this->get_Header()->get_Count(); j++)
    {
        float num3 = this->get_Header()->idx_get(j)->Width();
        this->get_Header()->idx_get(j)->Render(position + Microsoft::Xna::Framework::Vector2(num + num3 * 0.5f, 40.f), num3);
        int32_t num4 = 1;
        float num5 = 130.f;
        for (int32_t k = 1; k < this->rows->get_Count(); k++)
        {
            Microsoft::Xna::Framework::Vector2 vector = position + Microsoft::Xna::Framework::Vector2(num + num3 * 0.5f, num5);
            if (this->rows->idx_get(k)->get_Count() > 0)
            {
                if (num4 % 2 == 0)
                {
                    Draw::Rect(vector.X - num3 * 0.5f, vector.Y - 27.f, num3 + 20.f, 54.f, Microsoft::Xna::Framework::Color::get_Black() * 0.08f);
                }
                if (j < this->rows->idx_get(k)->get_Count() && this->rows->idx_get(k)->idx_get(j) != nullptr)
                {
                    System::SharedPtr<OuiJournalPage::Cell> cell = this->rows->idx_get(k)->idx_get(j);
                    if (cell->SpreadOverColumns > 1)
                    {
                        for (int32_t l = j + 1; l < j + cell->SpreadOverColumns; l++)
                        {
                            vector.X += this->get_Header()->idx_get(l)->Width() * 0.5f;
                        }
                        vector.X += (float)(cell->SpreadOverColumns - 1) * 20.f * 0.5f;
                    }
                    this->rows->idx_get(k)->idx_get(j)->Render(vector, num3);
                }
                num4++;
                num5 += 60.f;
            }
            else
            {
                Draw::Rect(vector.X - num3 * 0.5f, vector.Y - 25.5f, num3 + 20.f, 6.f, Microsoft::Xna::Framework::Color::get_Black() * 0.3f);
                num5 += 15.f;
            }
        }
        num += num3 + 20.f;
    }
}

OuiJournalPage::Table::Table()
    : rows(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<OuiJournalPage::Row>>>())
{
}

OuiJournalPage::Table::~Table()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiJournalPage::Table::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::OuiJournalPage::Table::rows", this->rows);
}
#endif

RTTI_INFO_IMPL_HASH(3205600622u, ::Celeste::OuiJournalPage::Row, ThisTypeBaseTypesInfo);

int32_t OuiJournalPage::Row::get_Count()
{
    return this->Entries->get_Count();
}

System::SharedPtr<OuiJournalPage::Row> OuiJournalPage::Row::Add(System::SharedPtr<OuiJournalPage::Cell> entry)
{
    this->Entries->Add(entry);
    return System::MakeSharedPtr(this);
}

System::SharedPtr<OuiJournalPage::Cell> OuiJournalPage::Row::idx_get(int32_t index)
{
    return this->Entries->idx_get(index);
}

OuiJournalPage::Row::Row()
    : Entries(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<OuiJournalPage::Cell>>>())
{
}

OuiJournalPage::Row::~Row()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiJournalPage::Row::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::OuiJournalPage::Row::Entries", this->Entries);
}
#endif

RTTI_INFO_IMPL_HASH(3689147790u, ::Celeste::OuiJournalPage::Cell, ThisTypeBaseTypesInfo);

float OuiJournalPage::Cell::Width()
{
    return 0.f;
}

void OuiJournalPage::Cell::Render(Microsoft::Xna::Framework::Vector2 center, float columnWidth)
{
}

OuiJournalPage::Cell::Cell() : SpreadOverColumns(1)
{
}

RTTI_INFO_IMPL_HASH(3313226819u, ::Celeste::OuiJournalPage::EmptyCell, ThisTypeBaseTypesInfo);

OuiJournalPage::EmptyCell::EmptyCell(float width) : width(0)
{
    this->width = width;
}

float OuiJournalPage::EmptyCell::Width()
{
    return this->width;
}

RTTI_INFO_IMPL_HASH(4144549659u, ::Celeste::OuiJournalPage::TextCell, ThisTypeBaseTypesInfo);

OuiJournalPage::TextCell::TextCell(System::String text, Microsoft::Xna::Framework::Vector2 justify, float scale, Microsoft::Xna::Framework::Color color, float width /* = 0.f*/, bool forceWidth /* = false*/)
    : scale(0), width(0), forceWidth(false)
{
    this->text = text;
    this->justify = justify;
    this->scale = scale;
    this->color = color;
    this->width = width;
    this->forceWidth = forceWidth;
}

float OuiJournalPage::TextCell::Width()
{
    if (this->forceWidth)
    {
        return this->width;
    }
    return System::Math::Max(this->width, ActiveFont::Measure(this->text).X * this->scale);
}

void OuiJournalPage::TextCell::Render(Microsoft::Xna::Framework::Vector2 center, float columnWidth)
{
    float num = ActiveFont::Measure(this->text).X * this->scale;
    float scaleFactor = 1.f;
    if (!this->forceWidth && num > columnWidth)
    {
        scaleFactor = columnWidth / num;
    }
    ActiveFont::Draw(this->text, center + Microsoft::Xna::Framework::Vector2(-columnWidth / 2.f + columnWidth * this->justify.X, 0.f), this->justify, Microsoft::Xna::Framework::Vector2::get_One() * this->scale * scaleFactor, this->color);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiJournalPage::TextCell::GetSharedMembers(System::Object::shared_members_type& result) const
{
    OuiJournalPage::Cell::GetSharedMembers(result);
    
    result.Add("Celeste::OuiJournalPage::TextCell::justify", this->justify);
    result.Add("Celeste::OuiJournalPage::TextCell::color", this->color);
}
#endif

RTTI_INFO_IMPL_HASH(3923159463u, ::Celeste::OuiJournalPage::IconCell, ThisTypeBaseTypesInfo);

OuiJournalPage::IconCell::IconCell(System::String icon, float width /* = 0.f*/) : width(0)
{
    this->icon = icon;
    this->width = width;
}

float OuiJournalPage::IconCell::Width()
{
    return System::Math::Max((float)MTN::Journal->idx_get(this->icon)->get_Width(), this->width);
}

void OuiJournalPage::IconCell::Render(Microsoft::Xna::Framework::Vector2 center, float columnWidth)
{
    MTN::Journal->idx_get(this->icon)->DrawCentered(center);
}

RTTI_INFO_IMPL_HASH(3228723920u, ::Celeste::OuiJournalPage::IconsCell, ThisTypeBaseTypesInfo);

OuiJournalPage::IconsCell::IconsCell(float iconSpacing, const System::ArrayPtr<System::String>& icons)
    : iconSpacing(4.f)
{
    this->iconSpacing = iconSpacing;
    this->icons = icons;
}

OuiJournalPage::IconsCell::IconsCell(const System::ArrayPtr<System::String>& icons) : iconSpacing(4.f)
{
    this->icons = icons;
}

float OuiJournalPage::IconsCell::Width()
{
    float num = 0.f;
    for (int32_t i = 0; i < this->icons->get_Length(); i++)
    {
        num += (float)MTN::Journal->idx_get(this->icons[i])->get_Width();
    }
    return num + (float)(this->icons->get_Length() - 1) * this->iconSpacing;
}

void OuiJournalPage::IconsCell::Render(Microsoft::Xna::Framework::Vector2 center, float columnWidth)
{
    float num = this->Width();
    Microsoft::Xna::Framework::Vector2 position = center + Microsoft::Xna::Framework::Vector2(-num * 0.5f, 0.f);
    for (int32_t i = 0; i < this->icons->get_Length(); i++)
    {
        System::SharedPtr<MTexture> mtexture = MTN::Journal->idx_get(this->icons[i]);
        mtexture->DrawJustified(position, Microsoft::Xna::Framework::Vector2(0.f, 0.5f));
        position.X += (float)mtexture->get_Width() + this->iconSpacing;
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiJournalPage::IconsCell::GetSharedMembers(System::Object::shared_members_type& result) const
{
    OuiJournalPage::Cell::GetSharedMembers(result);
    
    result.Add("Celeste::OuiJournalPage::IconsCell::icons", this->icons);
}
#endif


RTTI_INFO_IMPL_HASH(1763673644u, ::Celeste::OuiJournalPage, ThisTypeBaseTypesInfo);

const int32_t OuiJournalPage::PageWidth = 1610;
const int32_t OuiJournalPage::PageHeight = 1000;
const float OuiJournalPage::TextScale = 0.5f;

OuiJournalPage::OuiJournalPage(System::SharedPtr<OuiJournal> journal)
    : TextJustify(Microsoft::Xna::Framework::Vector2(0.5f, 0.5f))
    , TextColor(Microsoft::Xna::Framework::Color::get_Black() * 0.6f), PageIndex(0)
{
    this->Journal = journal;
}

void OuiJournalPage::Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer)
{
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(buffer));
    Engine::get_Graphics()->get_GraphicsDevice()->Clear(Microsoft::Xna::Framework::Color::get_Transparent());
}

void OuiJournalPage::Update()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OuiJournalPage::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::OuiJournalPage::TextJustify", this->TextJustify);
    result.Add("Celeste::OuiJournalPage::TextColor", this->TextColor);
    result.Add("Celeste::OuiJournalPage::Journal", this->Journal);
}
#endif

} // namespace Celeste
