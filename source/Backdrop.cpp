#include "Backdrop.h"

#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>

#include "Monocle/Scene.h"
#include "Monocle/Calc.h"
#include "Level.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(68040444u, ::Celeste::Backdrop::Fader::Segment, ThisTypeBaseTypesInfo);

Backdrop::Fader::Segment::Segment() : PositionFrom(0), PositionTo(0), From(0), To(0)
{
}


RTTI_INFO_IMPL_HASH(4034565143u, ::Celeste::Backdrop::Fader, ThisTypeBaseTypesInfo);

System::SharedPtr<Backdrop::Fader> Backdrop::Fader::Add(float posFrom, float posTo, float fadeFrom, float fadeTo)
{
    this->Segments->Add([&]{ auto tmp_0 = Backdrop::Fader::Segment(); tmp_0.PositionFrom = posFrom; tmp_0.PositionTo = posTo; tmp_0.From = fadeFrom; tmp_0.To = fadeTo; return tmp_0; }());
    return System::MakeSharedPtr(this);
}

float Backdrop::Fader::Value(float position)
{
    float num = 1.f;
    
    {
        auto segment_enumerator = (this->Segments)->GetEnumerator();
        while (segment_enumerator->MoveNext())
        {
            auto&& segment = segment_enumerator->get_Current();
            
            num *= Calc::ClampedMap(position, segment.PositionFrom, segment.PositionTo, segment.From, segment.To);
        }
    }
    return num;
}

Backdrop::Fader::Fader()
    : Segments(System::MakeObject<System::Collections::Generic::List<Backdrop::Fader::Segment>>())
{
}

Backdrop::Fader::~Fader()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Backdrop::Fader::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Backdrop::Fader::Segments", this->Segments);
}
#endif


RTTI_INFO_IMPL_HASH(3097527807u, ::Celeste::Backdrop, ThisTypeBaseTypesInfo);

Backdrop::Backdrop() : UseSpritebatch(true)
    , Tags(System::MakeObject<System::Collections::Generic::HashSet<System::String>>())
    , Scroll(Microsoft::Xna::Framework::Vector2::get_One()), Color(Microsoft::Xna::Framework::Color::get_White())
    , LoopX(true), LoopY(true), FlipX(false), FlipY(false), FadeAlphaMultiplier(1.f), WindMultiplier(0)
    , Visible(false), InstantIn(true), InstantOut(false), ForceVisible(false)
{
    this->Visible = true;
}

bool Backdrop::IsVisible(System::SharedPtr<Level> level)
{
    return this->ForceVisible || ((System::String::IsNullOrEmpty(this->OnlyIfNotFlag) || !level->Session->GetFlag(this->OnlyIfNotFlag)) && ((!System::String::IsNullOrEmpty(this->AlsoIfFlag) && level->Session->GetFlag(this->AlsoIfFlag)) || ((this->Dreaming == nullptr || this->Dreaming.get_Value() == level->Session->Dreaming) && (System::String::IsNullOrEmpty(this->OnlyIfFlag) || level->Session->GetFlag(this->OnlyIfFlag)) && (this->ExcludeFrom == nullptr || !this->ExcludeFrom->Contains(level->Session->Level)) && (this->OnlyIn == nullptr || this->OnlyIn->Contains(level->Session->Level)))));
}

void Backdrop::Update(System::SharedPtr<Monocle::Scene> scene)
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(scene);
    if (level->get_Transitioning())
    {
        if (this->InstantIn && this->IsVisible(level))
        {
            this->Visible = true;
        }
        if (this->InstantOut && !this->IsVisible(level))
        {
            this->Visible = false;
            return;
        }
    }
    else
    {
        this->Visible = this->IsVisible(level);
    }
}

void Backdrop::BeforeRender(System::SharedPtr<Monocle::Scene> scene)
{
}

void Backdrop::Render(System::SharedPtr<Monocle::Scene> scene)
{
}

void Backdrop::Ended(System::SharedPtr<Monocle::Scene> scene)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Backdrop::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Backdrop::Tags", this->Tags);
    result.Add("Celeste::Backdrop::Position", this->Position);
    result.Add("Celeste::Backdrop::Scroll", this->Scroll);
    result.Add("Celeste::Backdrop::Speed", this->Speed);
    result.Add("Celeste::Backdrop::Color", this->Color);
    result.Add("Celeste::Backdrop::FadeX", this->FadeX);
    result.Add("Celeste::Backdrop::FadeY", this->FadeY);
    result.Add("Celeste::Backdrop::ExcludeFrom", this->ExcludeFrom);
    result.Add("Celeste::Backdrop::OnlyIn", this->OnlyIn);
    result.Add("Celeste::Backdrop::Dreaming", this->Dreaming);
    result.Add("Celeste::Backdrop::Renderer", this->Renderer);
}
#endif

} // namespace Celeste
