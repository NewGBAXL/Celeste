#include "Credits.h"

#include <system/scope_guard.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>

#include "Monocle/VirtualButton.h"
#include "Monocle/PixelFontSize.h"
#include "Monocle/PixelFont.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Language.h"
#include "Input.h"
#include "GFX.h"
#include "Dialog.h"
#include "Celeste.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3424409036u, ::Celeste::Credits::CreditNode, ThisTypeBaseTypesInfo);

RTTI_INFO_IMPL_HASH(1712211783u, ::Celeste::Credits::Role, ThisTypeBaseTypesInfo);

const float Credits::Role::NameScale = 1.8f;
const float Credits::Role::RolesScale = 1.f;
const float Credits::Role::Spacing = 8.f;
const float Credits::Role::BottomSpacing = 64.f;
Microsoft::Xna::Framework::Color Credits::Role::NameColor = Microsoft::Xna::Framework::Color::get_White();
Microsoft::Xna::Framework::Color Credits::Role::RolesColor = Microsoft::Xna::Framework::Color::get_White() * 0.8f;

Credits::Role::Role(System::String name, const System::ArrayPtr<System::String>& roles)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Name = name;
    this->Roles = System::String::Join(u", ", roles);
}

void Credits::Role::Render(Microsoft::Xna::Framework::Vector2 position, float alignment /* = 0.5f*/, float scale /* = 1.f*/)
{
    Credits::Font->DrawOutline(Credits::FontSize, this->Name, Calc::Floor(position), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 1.8f * scale, Credits::Role::NameColor, 2.f, Credits::BorderColor);
    position.Y += (Credits::LineHeight * 1.8f + 8.f) * scale;
    Credits::Font->DrawOutline(Credits::FontSize, this->Roles, Calc::Floor(position), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 1.f * scale, Credits::Role::RolesColor, 2.f, Credits::BorderColor);
}

float Credits::Role::Height(float scale /* = 1.f*/)
{
    return (Credits::LineHeight * 2.8f + 8.f + 64.f) * scale;
}

RTTI_INFO_IMPL_HASH(3190049550u, ::Celeste::Credits::Team, ThisTypeBaseTypesInfo);

const float Credits::Team::TeamScale = 1.4f;
Microsoft::Xna::Framework::Color Credits::Team::TeamColor = Microsoft::Xna::Framework::Color::get_White();

Credits::Team::Team(System::String name, System::ArrayPtr<System::String> members, const System::ArrayPtr<System::String>& roles)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Name = name;
    this->Members = members;
    this->Roles = System::String::Join(u", ", roles);
}

void Credits::Team::Render(Microsoft::Xna::Framework::Vector2 position, float alignment /* = 0.5f*/, float scale /* = 1.f*/)
{
    Credits::Font->DrawOutline(Credits::FontSize, this->Name, Calc::Floor(position), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 1.8f * scale, Credits::Role::NameColor, 2.f, Credits::BorderColor);
    position.Y += (Credits::LineHeight * 1.8f + 8.f) * scale;
    for (int32_t i = 0; i < this->Members->get_Length(); i++)
    {
        Credits::Font->DrawOutline(Credits::FontSize, this->Members[i], Calc::Floor(position), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 1.4f * scale, Credits::Team::TeamColor, 2.f, Credits::BorderColor);
        position.Y += Credits::LineHeight * 1.4f * scale;
    }
    Credits::Font->DrawOutline(Credits::FontSize, this->Roles, Calc::Floor(position), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 1.f * scale, Credits::Role::RolesColor, 2.f, Credits::BorderColor);
}

float Credits::Team::Height(float scale /* = 1.f*/)
{
    return (Credits::LineHeight * (1.8f + (float)this->Members->get_Length() * 1.4f + 1.f) + 8.f + 64.f) * scale;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Credits::Team::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Credits::CreditNode::GetSharedMembers(result);
    
    result.Add("Celeste::Credits::Team::Members", this->Members);
}
#endif

RTTI_INFO_IMPL_HASH(2923555674u, ::Celeste::Credits::Thanks, ThisTypeBaseTypesInfo);

const float Credits::Thanks::TitleScale = 1.4f;
const float Credits::Thanks::CreditsScale = 1.15f;
const float Credits::Thanks::Spacing = 8.f;

Credits::Thanks::Thanks(System::String title, const System::ArrayPtr<System::String>& to) : Thanks(0, title, to)
{
}

Credits::Thanks::Thanks(int32_t topPadding, System::String title, const System::ArrayPtr<System::String>& to)
    : TitleColor(Microsoft::Xna::Framework::Color::get_White())
    , CreditsColor(Microsoft::Xna::Framework::Color::get_White() * 0.8f), TopPadding(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->TopPadding = topPadding;
    this->Title = title;
    this->Credits = to;
    this->linkedImages = System::MakeArray<System::String>(this->Credits->get_Length());
    for (int32_t i = 0; i < this->linkedImages->get_Length(); i++)
    {
        this->linkedImages[i] = nullptr;
        if (this->Credits[i].StartsWith(u"image:"))
        {
            this->linkedImages[i] = this->Credits[i].Substring(6);
        }
    }
}

void Credits::Thanks::Render(Microsoft::Xna::Framework::Vector2 position, float alignment /* = 0.5f*/, float scale /* = 1.f*/)
{
    position.Y += (float)this->TopPadding * scale;
    Celeste::Celeste::Credits->Font->DrawOutline(Celeste::Celeste::Credits->FontSize, this->Title, Calc::Floor(position), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 1.4f * scale, this->TitleColor, 2.f, Celeste::Celeste::Credits->BorderColor);
    position.Y += (Celeste::Celeste::Credits->LineHeight * 1.4f + 8.f) * scale;
    for (int32_t i = 0; i < this->Credits->get_Length(); i++)
    {
        if (this->linkedImages[i] != nullptr)
        {
            System::SharedPtr<MTexture> mtexture = GFX::Gui->idx_get(this->linkedImages[i]);
            mtexture->DrawJustified(Calc::Floor(position) + Microsoft::Xna::Framework::Vector2(0.f, -2.f), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Celeste::Celeste::Credits->BorderColor, 1.15f * scale, 0.f);
            mtexture->DrawJustified(Calc::Floor(position) + Microsoft::Xna::Framework::Vector2(0.f, 2.f), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Celeste::Celeste::Credits->BorderColor, 1.15f * scale, 0.f);
            mtexture->DrawJustified(Calc::Floor(position) + Microsoft::Xna::Framework::Vector2(-2.f, 0.f), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Celeste::Celeste::Credits->BorderColor, 1.15f * scale, 0.f);
            mtexture->DrawJustified(Calc::Floor(position) + Microsoft::Xna::Framework::Vector2(2.f, 0.f), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Celeste::Celeste::Credits->BorderColor, 1.15f * scale, 0.f);
            mtexture->DrawJustified(Calc::Floor(position), Microsoft::Xna::Framework::Vector2(alignment, 0.f), this->CreditsColor, 1.15f * scale, 0.f);
            position.Y += (float)mtexture->get_Height() * 1.15f * scale;
        }
        else
        {
            Celeste::Celeste::Credits->Font->DrawOutline(Celeste::Celeste::Credits->FontSize, this->Credits[i], Calc::Floor(position), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 1.15f * scale, this->CreditsColor, 2.f, Celeste::Celeste::Credits->BorderColor);
            position.Y += Celeste::Celeste::Credits->LineHeight * 1.15f * scale;
        }
    }
}

float Credits::Thanks::Height(float scale /* = 1.f*/)
{
    return (Celeste::Celeste::Credits->LineHeight * (1.4f + (float)this->Credits->get_Length() * 1.15f) + ((this->Credits->get_Length() != 0) ? 8.f : 0.f) + (float)this->TopPadding) * scale;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Credits::Thanks::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Credits::CreditNode::GetSharedMembers(result);
    
    result.Add("Celeste::Credits::Thanks::TitleColor", this->TitleColor);
    result.Add("Celeste::Credits::Thanks::CreditsColor", this->CreditsColor);
    result.Add("Celeste::Credits::Thanks::Credits", this->Credits);
    result.Add("Celeste::Credits::Thanks::linkedImages", this->linkedImages);
}
#endif

RTTI_INFO_IMPL_HASH(86490884u, ::Celeste::Credits::MultiCredit::Section, ThisTypeBaseTypesInfo);

Credits::MultiCredit::Section::Section(System::String subtitle, const System::ArrayPtr<System::String>& credits)
    : SubtitleLines(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Subtitle = subtitle.ToUpper();
    this->SubtitleLines = subtitle.Split(System::MakeArray<char16_t>({u'\n'}))->get_Length();
    this->Credits = credits;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Credits::MultiCredit::Section::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Credits::MultiCredit::Section::Credits", this->Credits);
}
#endif


RTTI_INFO_IMPL_HASH(453988865u, ::Celeste::Credits::MultiCredit, ThisTypeBaseTypesInfo);

const float Credits::MultiCredit::TitleScale = 1.4f;
const float Credits::MultiCredit::SubtitleScale = 0.7f;
const float Credits::MultiCredit::CreditsScale = 1.15f;
const float Credits::MultiCredit::Spacing = 8.f;
const float Credits::MultiCredit::SectionSpacing = 32.f;

Credits::MultiCredit::MultiCredit(System::String title, const System::ArrayPtr<System::SharedPtr<Credits::MultiCredit::Section>>& to)
    : MultiCredit(0, title, to)
{
}

Credits::MultiCredit::MultiCredit(int32_t topPadding, System::String title, System::ArrayPtr<System::SharedPtr<Credits::MultiCredit::Section>> to)
    : TitleColor(Microsoft::Xna::Framework::Color::get_White())
    , CreditsColor(Microsoft::Xna::Framework::Color::get_White() * 0.8f), TopPadding(0)
{
    this->SubtitleColor = Calc::HexToColor(u"a8a694");
    
    this->TopPadding = topPadding;
    this->Title = title;
    this->Sections = to;
}

void Credits::MultiCredit::Render(Microsoft::Xna::Framework::Vector2 position, float alignment /* = 0.5f*/, float scale /* = 1.f*/)
{
    position.Y += (float)this->TopPadding * scale;
    Credits::Font->DrawOutline(Credits::FontSize, this->Title, Calc::Floor(position), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 1.4f * scale, this->TitleColor, 2.f, Credits::BorderColor);
    position.Y += (Credits::LineHeight * 1.4f + 8.f) * scale;
    for (int32_t i = 0; i < this->Sections->get_Length(); i++)
    {
        System::SharedPtr<Credits::MultiCredit::Section> section = this->Sections[i];
        System::String subtitle = section->Subtitle;
        Credits::Font->DrawOutline(Credits::FontSize, section->Subtitle, Calc::Floor(position), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 0.7f * scale, this->SubtitleColor, 2.f, Credits::BorderColor);
        position.Y += (float)section->SubtitleLines * Credits::LineHeight * 0.7f * scale;
        for (int32_t j = 0; j < section->Credits->get_Length(); j++)
        {
            Credits::Font->DrawOutline(Credits::FontSize, section->Credits[j], Calc::Floor(position), Microsoft::Xna::Framework::Vector2(alignment, 0.f), Microsoft::Xna::Framework::Vector2::get_One() * 1.15f * scale, this->CreditsColor, 2.f, Credits::BorderColor);
            position.Y += Credits::LineHeight * 1.15f * scale;
        }
        position.Y += 32.f * scale;
    }
}

float Credits::MultiCredit::Height(float scale /* = 1.f*/)
{
    float num = 0.f;
    num += (float)this->TopPadding;
    num += Credits::LineHeight * 1.4f + 8.f;
    for (int32_t i = 0; i < this->Sections->get_Length(); i++)
    {
        num += (float)this->Sections[i]->SubtitleLines * Credits::LineHeight * 0.7f;
        num += Credits::LineHeight * 1.15f * (float)this->Sections[i]->Credits->get_Length();
    }
    num += 32.f * (float)(this->Sections->get_Length() - 1);
    return num * scale;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Credits::MultiCredit::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Credits::CreditNode::GetSharedMembers(result);
    
    result.Add("Celeste::Credits::MultiCredit::TitleColor", this->TitleColor);
    result.Add("Celeste::Credits::MultiCredit::SubtitleColor", this->SubtitleColor);
    result.Add("Celeste::Credits::MultiCredit::CreditsColor", this->CreditsColor);
    result.Add("Celeste::Credits::MultiCredit::Sections", this->Sections);
}
#endif

RTTI_INFO_IMPL_HASH(2186516504u, ::Celeste::Credits::Ending, ThisTypeBaseTypesInfo);

Credits::Ending::Ending(System::String text, bool spacing) : Spacing(false)
{
    this->Text = text;
    this->Spacing = spacing;
}

void Credits::Ending::Render(Microsoft::Xna::Framework::Vector2 position, float alignment /* = 0.5f*/, float scale /* = 1.f*/)
{
    if (this->Spacing)
    {
        position.Y += 540.f;
    }
    else
    {
        position.Y += ActiveFont::get_LineHeight() * 1.5f * scale * 0.5f;
    }
    ActiveFont::DrawOutline(this->Text, Microsoft::Xna::Framework::Vector2(960.f, position.Y), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 1.5f * scale, Microsoft::Xna::Framework::Color::get_White(), 2.f, Credits::BorderColor);
}

float Credits::Ending::Height(float scale /* = 1.f*/)
{
    if (this->Spacing)
    {
        return 540.f;
    }
    return ActiveFont::get_LineHeight() * 1.5f * scale;
}

RTTI_INFO_IMPL_HASH(2667898954u, ::Celeste::Credits::Image, ThisTypeBaseTypesInfo);

Credits::Image::Image(System::String path, float bottomPadding /* = 0.f*/)
    : Image(GFX::Gui, path, bottomPadding, 0.f, false)
{
}

Credits::Image::Image(System::SharedPtr<Monocle::Atlas> atlas, System::String path, float bottomPadding /* = 0.f*/, float rotation /* = 0.f*/, bool screenCenter /* = false*/)
    : BottomPadding(0), Rotation(0), ScreenCenter(false)
{
    this->Atlas = atlas;
    this->ImagePath = path;
    this->BottomPadding = bottomPadding;
    this->Rotation = rotation;
    this->ScreenCenter = screenCenter;
}

void Credits::Image::Render(Microsoft::Xna::Framework::Vector2 position, float alignment /* = 0.5f*/, float scale /* = 1.f*/)
{
    System::SharedPtr<MTexture> mtexture = this->Atlas->idx_get(this->ImagePath);
    Microsoft::Xna::Framework::Vector2 position2 = position + Microsoft::Xna::Framework::Vector2((float)mtexture->get_Width() * (0.5f - alignment), (float)mtexture->get_Height() * 0.5f) * scale;
    if (this->ScreenCenter)
    {
        position2.X = 960.f;
    }
    mtexture->DrawCentered(position2, Microsoft::Xna::Framework::Color::get_White(), scale, this->Rotation);
}

float Credits::Image::Height(float scale /* = 1.f*/)
{
    return ((float)this->Atlas->idx_get(this->ImagePath)->get_Height() + this->BottomPadding) * scale;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Credits::Image::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Credits::CreditNode::GetSharedMembers(result);
    
    result.Add("Celeste::Credits::Image::Atlas", this->Atlas);
}
#endif

RTTI_INFO_IMPL_HASH(2901508688u, ::Celeste::Credits::ImageRow, ThisTypeBaseTypesInfo);

Credits::ImageRow::ImageRow(const System::ArrayPtr<System::SharedPtr<Credits::Image>>& images)
{
    this->images = images;
}

void Credits::ImageRow::Render(Microsoft::Xna::Framework::Vector2 position, float alignment /* = 0.5f*/, float scale /* = 1.f*/)
{
    float num = this->Height(scale);
    float num2 = 0.f;
    
    {
        for (System::SharedPtr<Credits::Image> image : this->images)
        {
            num2 += (float)(image->Atlas->idx_get(image->ImagePath)->get_Width() + 32) * scale;
        }
        
    }
    num2 -= 32.f * scale;
    Microsoft::Xna::Framework::Vector2 value = position - Microsoft::Xna::Framework::Vector2(alignment * num2, 0.f);
    
    {
        for (System::SharedPtr<Credits::Image> image2 : this->images)
        {
            image2->Render(value + Microsoft::Xna::Framework::Vector2(0.f, (num - image2->Height(scale)) / 2.f), 0.f, scale);
            value.X += (float)(image2->Atlas->idx_get(image2->ImagePath)->get_Width() + 32) * scale;
        }
        
    }
}

float Credits::ImageRow::Height(float scale /* = 1.f*/)
{
    float num = 0.f;
    
    {
        for (System::SharedPtr<Credits::Image> image : this->images)
        {
            if (image->Height(scale) > num)
            {
                num = image->Height(scale);
            }
        }
        
    }
    return num;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Credits::ImageRow::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Credits::CreditNode::GetSharedMembers(result);
    
    result.Add("Celeste::Credits::ImageRow::images", this->images);
}
#endif

RTTI_INFO_IMPL_HASH(2921504654u, ::Celeste::Credits::Break, ThisTypeBaseTypesInfo);

Credits::Break::Break(float size /* = 64.f*/) : Size(0)
{
    this->Size = size;
}

void Credits::Break::Render(Microsoft::Xna::Framework::Vector2 position, float alignment /* = 0.5f*/, float scale /* = 1.f*/)
{
}

float Credits::Break::Height(float scale /* = 1.f*/)
{
    return this->Size * scale;
}


RTTI_INFO_IMPL_HASH(676913457u, ::Celeste::Credits, ThisTypeBaseTypesInfo);

System::ArrayPtr<System::String> Credits::Remixers;
Microsoft::Xna::Framework::Color Credits::BorderColor = Microsoft::Xna::Framework::Color::get_Black();
const float Credits::CreditSpacing = 64.f;
const float Credits::AutoScrollSpeed = 100.f;
const float Credits::InputScrollSpeed = 600.f;
const float Credits::ScrollResumeDelay = 1.f;
const float Credits::ScrollAcceleration = 1800.f;
System::SharedPtr<Monocle::PixelFont> Credits::Font;
float Credits::FontSize = 0;
float Credits::LineHeight = 0;

Credits::__StaticConstructor__ Credits::s_constructor__;

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Credits::CreditNode>>> Credits::CreateCredits(bool title, bool polaroids)
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Credits::CreditNode>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Credits::CreditNode>>>();
    if (title)
    {
        list->Add(System::MakeObject<Credits::Image>(u"title", 320.f));
    }
    list->AddRange([&]{ System::SharedPtr<Celeste::Credits::CreditNode> init_0[] = {System::MakeObject<Credits::Role>(u"Maddy Thorson", System::MakeArray<System::String>({u"Director", u"Designer", u"Writer", u"Gameplay Coder"})), System::MakeObject<Credits::Role>(u"Noel Berry", System::MakeArray<System::String>({u"Co-Creator", u"Programmer", u"Artist"})), System::MakeObject<Credits::Role>(u"Amora B.", System::MakeArray<System::String>({u"Concept Artist", u"High Res Artist"})), System::MakeObject<Credits::Role>(u"Pedro Medeiros", System::MakeArray<System::String>({u"Pixel Artist", u"UI Artist"})), System::MakeObject<Credits::Role>(u"Lena Raine", System::MakeArray<System::String>({u"Composer"})), System::MakeObject<Credits::Team>(u"Power Up Audio", System::MakeArray<System::String>({u"Kevin Regamey", u"Jeff Tangsoc", u"Joey Godard", u"Cole Verderber"}), System::MakeArray<System::String>({u"Sound Designers"}))}; auto list_0 = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Credits::CreditNode>>>(); list_0->AddInitializer(6, init_0); return list_0; }());
    if (polaroids)
    {
        list->Add(System::MakeObject<Credits::Image>(GFX::Portraits, u"credits/a", 64.f, -0.05f, false));
    }
    list->AddRange([&]{ System::SharedPtr<Celeste::Credits::CreditNode> init_1[] = {System::MakeObject<Credits::Role>(u"Gabby DaRienzo", System::MakeArray<System::String>({u"3D Artist"})), System::MakeObject<Credits::Role>(u"Sven Bergström", System::MakeArray<System::String>({u"3D Lighting Artist"}))}; auto list_1 = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Credits::CreditNode>>>(); list_1->AddInitializer(2, init_1); return list_1; }());
    list->AddRange([&]{ System::SharedPtr<Celeste::Credits::CreditNode> init_2[] = {System::MakeObject<Credits::Thanks>(u"Writing Assistance", System::MakeArray<System::String>({u"Noel Berry", u"Amora B.", u"Greg Lobanov", u"Lena Raine", u"Nick Suttner"})), System::MakeObject<Credits::Thanks>(u"Script Editor", System::MakeArray<System::String>({u"Nick Suttner"})), System::MakeObject<Credits::Thanks>(u"Narrative Consulting", System::MakeArray<System::String>({u"Silverstring Media", u"Claris Cyarron", u"with Lucas JW Johnson", u"and Tanya Kan"}))}; auto list_2 = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Credits::CreditNode>>>(); list_2->AddInitializer(3, init_2); return list_2; }());
    list->Add(System::MakeObject<Credits::Thanks>(u"Remixers", Credits::Remixers));
    list->Add(System::MakeObject<Credits::MultiCredit>(u"Musical Performances", System::MakeArray<System::SharedPtr<Celeste::Credits::MultiCredit::Section>>({System::MakeObject<Credits::MultiCredit::Section>(u"Violin, Viola", System::MakeArray<System::String>({u"Michaela Nachtigall"})), System::MakeObject<Credits::MultiCredit::Section>(u"Cello", System::MakeArray<System::String>({u"SungHa Hong"})), System::MakeObject<Credits::MultiCredit::Section>(u"Drums", System::MakeArray<System::String>({u"Doug Perry"}))})));
    if (polaroids)
    {
        list->Add(System::MakeObject<Credits::Image>(GFX::Portraits, u"credits/b", 64.f, 0.05f, false));
    }
    list->Add(System::MakeObject<Credits::Thanks>(u"Operations Manager", System::MakeArray<System::String>({u"Heidy Motta"})));
    list->Add(System::MakeObject<Credits::Thanks>(u"Porting", System::MakeArray<System::String>({u"Sickhead Games, LLC", u"Ethan Lee"})));
    list->Add(System::MakeObject<Credits::MultiCredit>(u"Localization", System::MakeArray<System::SharedPtr<Celeste::Credits::MultiCredit::Section>>({System::MakeObject<Credits::MultiCredit::Section>(u"French, Italian, Korean, Russian,\nSimplified Chinese, Spanish,\nBrazilian Portuguese, German", System::MakeArray<System::String>({u"EDS Wordland, Ltd."})), System::MakeObject<Credits::MultiCredit::Section>(u"Japanese", System::MakeArray<System::String>({u"8-4, Ltd", u"Keiko Fukuichi", u"Graeme Howard", u"John Ricciardi"})), System::MakeObject<Credits::MultiCredit::Section>(u"German, Additional Brazilian Portuguese", System::MakeArray<System::String>({u"Shloc, Ltd.", u"Oli Chance", u"Isabel Sterner", u"Nadine Leonhardt"})), System::MakeObject<Credits::MultiCredit::Section>(u"Additional Brazilian Portuguese", System::MakeArray<System::String>({u"Amora B."}))})));
    list->Add(System::MakeObject<Credits::Thanks>(u"Contributors & Playtesters", System::MakeArray<System::String>({u"Nels Anderson", u"Liam & Graeme Berry", u"Tamara Bruketta", u"Allan Defensor", u"Grayson Evans", u"Jada Gibbs", u"Em Halberstadt", u"Justin Jaffray", u"Chevy Ray Johnston", u"Will Lacerda", u"Myriame Lachapelle", u"Greg Lobanov", u"Rafinha Martinelli", u"Shane Neville", u"Kyle Pulver", u"Murphy Pyan", u"Garret Randell", u"Kevin Regamey", u"Atlas Regaudie", u"Stefano Strapazzon", u"Nick Suttner", u"Ryan Thorson", u"Greg Wohlwend", u"Justin Yngelmo", u"baldjared", u"zep", u"DevilSquirrel", u"Covert_Muffin", u"buhbai", u"Chaikitty", u"Msushi", u"TGH"})));
    list->Add(System::MakeObject<Credits::Thanks>(u"Community", System::MakeArray<System::String>({u"Speedrunners & Tool Assisted Speedrunners", u"Everest Modding Community", u"The Celeste Discord"})));
    list->Add(System::MakeObject<Credits::Thanks>(u"Special Thanks", System::MakeArray<System::String>({u"Fe Angelo", u"Bruce Berry & Marilyn Firth", u"Josephine Baird", u"Liliane Carpinski", u"Yvonne Hanson", u"Katherine Elaine Jones", u"Clint 'halfcoordinated' Lexa", u"Greg Lobanov", u"Gabi 'Platy' Madureira", u"Rodrigo Monteiro", u"Fernando Piovesan", u"Paulo Szyszko Pita", u"Zoe Si", u"Julie, Richard, & Ryan Thorson", u"Davey Wreden"})));
    if (polaroids)
    {
        list->Add(System::MakeObject<Credits::Image>(GFX::Portraits, u"credits/c", 64.f, -0.05f, false));
    }
    list->Add(System::MakeObject<Credits::Thanks>(u"Production Kitties", System::MakeArray<System::String>({u"Jiji, Mr Satan, Peridot", u"Azzy, Phil, Furiosa", u"Fred, Bastion, Meredith", u"Bobbin, Finn"})));
    list->AddRange([&]{ System::SharedPtr<Celeste::Credits::CreditNode> init_3[] = {System::MakeObject<Credits::Image>(GFX::Misc, u"fmod", 0.f, 0.f, false), System::MakeObject<Credits::Image>(GFX::Misc, u"monogame", 0.f, 0.f, false), System::MakeObject<Credits::ImageRow>(System::MakeArray<System::SharedPtr<Celeste::Credits::Image>>({System::MakeObject<Credits::Image>(GFX::Misc, u"fna", 0.f, 0.f, false), System::MakeObject<Credits::Image>(GFX::Misc, u"xna", 0.f, 0.f, false)}))}; auto list_3 = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Credits::CreditNode>>>(); list_3->AddInitializer(3, init_3); return list_3; }());
    list->Add(System::MakeObject<Credits::Break>(540.f));
    if (polaroids)
    {
        list->Add(System::MakeObject<Credits::Image>(GFX::Portraits, u"credits/d", 0.f, 0.05f, true));
    }
    list->Add(System::MakeObject<Credits::Ending>(Dialog::Clean(u"CREDITS_THANKYOU", nullptr), !polaroids));
    return list;
}

Credits::Credits(float alignment /* = 0.5f*/, float scale /* = 1.f*/, bool haveTitle /* = true*/, bool havePolaroids /* = false*/)
    : AutoScrollSpeedMultiplier(1.f), BottomTimer(0), Enabled(true), AllowInput(true), scrollSpeed(100.f), scroll(0)
    , height(0), scrollDelay(0), scrollbarAlpha(0), alignment(0), scale(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->alignment = alignment;
    this->scale = scale;
    this->credits = Credits::CreateCredits(haveTitle, havePolaroids);
    Credits::Font = Dialog::Languages->idx_get(u"english")->get_Font();
    Credits::FontSize = Dialog::Languages->idx_get(u"english")->FontFaceSize;
    Credits::LineHeight = (float)Credits::Font->Get(Credits::FontSize)->LineHeight;
    this->height = 0.f;
    
    {
        auto creditNode_enumerator = (this->credits)->GetEnumerator();
        while (creditNode_enumerator->MoveNext())
        {
            auto&& creditNode = creditNode_enumerator->get_Current();
            
            this->height += creditNode->Height(scale) + 64.f * scale;
        }
    }
    this->height += 476.f;
    if (havePolaroids)
    {
        this->height -= 280.f;
    }
}

void Credits::Update()
{
    if (this->Enabled)
    {
        this->scroll += this->scrollSpeed * Engine::get_DeltaTime() * this->scale;
        if (this->scrollDelay <= 0.f)
        {
            this->scrollSpeed = Calc::Approach(this->scrollSpeed, 100.f * this->AutoScrollSpeedMultiplier, 1800.f * Engine::get_DeltaTime());
        }
        else
        {
            this->scrollDelay -= Engine::get_DeltaTime();
        }
        if (this->AllowInput)
        {
            if (Input::MenuDown->get_Check())
            {
                this->scrollDelay = 1.f;
                this->scrollSpeed = Calc::Approach(this->scrollSpeed, 600.f, 1800.f * Engine::get_DeltaTime());
            }
            else if (Input::MenuUp->get_Check())
            {
                this->scrollDelay = 1.f;
                this->scrollSpeed = Calc::Approach(this->scrollSpeed, -600.f, 1800.f * Engine::get_DeltaTime());
            }
            else if (this->scrollDelay > 0.f)
            {
                this->scrollSpeed = Calc::Approach(this->scrollSpeed, 0.f, 1800.f * Engine::get_DeltaTime());
            }
        }
        if (this->scroll < 0.f || this->scroll > this->height)
        {
            this->scrollSpeed = 0.f;
        }
        this->scroll = Calc::Clamp(this->scroll, 0.f, this->height);
        if (this->scroll >= this->height)
        {
            this->BottomTimer += Engine::get_DeltaTime();
        }
        else
        {
            this->BottomTimer = 0.f;
        }
    }
    this->scrollbarAlpha = Calc::Approach(this->scrollbarAlpha, (this->Enabled && this->scrollDelay > 0.f) ? 1.f : 0.f, Engine::get_DeltaTime() * 2.f);
}

void Credits::Render(Microsoft::Xna::Framework::Vector2 position)
{
    Microsoft::Xna::Framework::Vector2 vector = position + Calc::Floor(Microsoft::Xna::Framework::Vector2(0.f, 1080.f - this->scroll));
    
    {
        auto creditNode_enumerator = (this->credits)->GetEnumerator();
        while (creditNode_enumerator->MoveNext())
        {
            auto&& creditNode = creditNode_enumerator->get_Current();
            
            float num = creditNode->Height(this->scale);
            if (vector.Y > -num && vector.Y < 1080.f)
            {
                creditNode->Render(vector, this->alignment, this->scale);
            }
            vector.Y += num + 64.f * this->scale;
        }
    }
    if (this->scrollbarAlpha > 0.f)
    {
        int32_t num2 = 64;
        int32_t num3 = 1080 - num2 * 2;
        float num4 = (float)num3 * ((float)num3 / this->height);
        float num5 = this->scroll / this->height * ((float)num3 - num4);
        Draw::Rect(1844.f, (float)num2, 12.f, (float)num3, Microsoft::Xna::Framework::Color::get_White() * 0.2f * this->scrollbarAlpha);
        Draw::Rect(1844.f, (float)num2 + num5, 12.f, num4, Microsoft::Xna::Framework::Color::get_White() * 0.5f * this->scrollbarAlpha);
    }
}

Credits::__StaticConstructor__::__StaticConstructor__()
{
    Remixers = System::MakeArray<System::String>({u"Maxo", u"Ben Prunty", u"Christa Lee", u"in love with a ghost", u"2 Mello", u"Jukio Kallio", u"Kuraine", u"image:matthewseiji"});
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Credits::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Credits::credits", this->credits);
}
#endif

} // namespace Celeste
