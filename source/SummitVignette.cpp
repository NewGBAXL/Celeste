#include "SummitVignette.h"

#include <xml/xml_element.h>
#include <xml/xml_document.h>
#include <system/scope_guard.h>
#include <system/io/path.h>
#include <functional>

#include "Session.h"
#include "RunThread.h"
#include "MountainWipe.h"
#include "Monocle/VirtualButton.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LevelLoader.h"
#include "Input.h"
#include "GFX.h"
#include "CompleteRenderer.h"
#include "AudioState.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1441030352u, ::Celeste::SummitVignette, ThisTypeBaseTypesInfo);

SummitVignette::SummitVignette(System::SharedPtr<Session> session) : slideFinished(false), ending(false), ready(false)
    , addedRenderer(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->session = session;
    session->Audio->Apply(false);
    RunThread::Start(static_cast<System::Action<>>(System::Delegate<void()>(&SummitVignette::LoadCompleteThread, this)), u"SUMMIT_VIGNETTE", false);
}

void SummitVignette::_anonymous_method_0(System::SharedPtr<SummitVignette> self)
{
    this->slideFinished = true;
}

void SummitVignette::LoadCompleteThread()
{
    System::SharedPtr<Atlas> atlas;
    System::SharedPtr<System::Xml::XmlElement> xmlElement = GFX::CompleteScreensXml->idx_get(u"Screens")->idx_get(u"SummitIntro");
    if (xmlElement != nullptr)
    {
        atlas = Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", Calc::Attr(xmlElement, u"atlas")), Monocle::Atlas::AtlasDataFormat::PackerNoAtlas);
    }
    this->complete = System::MakeObject<CompleteRenderer>(xmlElement, atlas, 0.f, static_cast<System::Action<>>(std::bind(&SummitVignette::_anonymous_method_0, this, System::MakeSharedPtr(this))));
    this->complete->SlideDuration = 7.5f;
    this->ready = true;
}

void SummitVignette::_anonymous_method_1(System::SharedPtr<SummitVignette> self)
{
    Engine::set_Scene(System::MakeObject<LevelLoader>(this->session, nullptr));
}

void SummitVignette::Update()
{
    if (this->ready && !this->addedRenderer)
    {
        Monocle::Scene::Add(this->complete);
        this->addedRenderer = true;
    }
    Monocle::Scene::Update();
    if ((Input::MenuConfirm->get_Pressed() || this->slideFinished) && !this->ending && this->ready)
    {
        this->ending = true;
        System::MakeObject<MountainWipe>(System::MakeSharedPtr(this), false, static_cast<System::Action<>>(std::bind(&SummitVignette::_anonymous_method_1, this, System::MakeSharedPtr(this))));
    }
}

void SummitVignette::End()
{
    Monocle::Scene::End();
    if (this->complete != nullptr)
    {
        this->complete->Dispose();
    }
}

SummitVignette::~SummitVignette()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SummitVignette::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Scene::GetSharedMembers(result);
    
    result.Add("Celeste::SummitVignette::complete", this->complete);
    result.Add("Celeste::SummitVignette::session", this->session);
}
#endif

} // namespace Celeste
