#include "CompleteRenderer.h"

#include <xml/xml_element.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/math.h>
#include <system/enum_helpers.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/array.h>
#include <cstdint>

#include "SaveData.h"
#include "Monocle/VirtualTexture.h"
#include "Monocle/VirtualJoystick.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Input.h"
#include "Assists.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(569652908u, ::Celeste::CompleteRenderer::Layer, ThisTypeBaseTypesInfo);

CompleteRenderer::Layer::Layer(System::SharedPtr<System::Xml::XmlElement> xml)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = Calc::Position(xml, Microsoft::Xna::Framework::Vector2::get_Zero());
    if (Calc::HasAttr(xml, u"scroll"))
    {
        this->ScrollFactor.X = (this->ScrollFactor.Y = Calc::AttrFloat(xml, u"scroll"));
        return;
    }
    this->ScrollFactor.X = Calc::AttrFloat(xml, u"scrollX", 0.f);
    this->ScrollFactor.Y = Calc::AttrFloat(xml, u"scrollY", 0.f);
}

void CompleteRenderer::Layer::Update(System::SharedPtr<Monocle::Scene> scene)
{
}

Microsoft::Xna::Framework::Vector2 CompleteRenderer::Layer::GetScrollPosition(Microsoft::Xna::Framework::Vector2 scroll)
{
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    if (this->ScrollFactor != Microsoft::Xna::Framework::Vector2::get_Zero())
    {
        position.X = Microsoft::Xna::Framework::MathHelper::Lerp(this->Position.X, this->Position.X + scroll.X, this->ScrollFactor.X);
        position.Y = Microsoft::Xna::Framework::MathHelper::Lerp(this->Position.Y, this->Position.Y + scroll.Y, this->ScrollFactor.Y);
    }
    return position;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CompleteRenderer::Layer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::CompleteRenderer::Layer::Position", this->Position);
    result.Add("Celeste::CompleteRenderer::Layer::ScrollFactor", this->ScrollFactor);
}
#endif

RTTI_INFO_IMPL_HASH(544503032u, ::Celeste::CompleteRenderer::UILayer, ThisTypeBaseTypesInfo);

CompleteRenderer::UILayer::UILayer(System::SharedPtr<CompleteRenderer> renderer, System::SharedPtr<System::Xml::XmlElement> xml)
    : CompleteRenderer::Layer(xml)
{
    this->renderer = renderer;
}

void CompleteRenderer::UILayer::Render(Microsoft::Xna::Framework::Vector2 scroll)
{
    if (this->renderer->RenderUI != nullptr)
    {
        this->renderer->RenderUI(scroll);
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CompleteRenderer::UILayer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CompleteRenderer::Layer::GetSharedMembers(result);
    
    result.Add("Celeste::CompleteRenderer::UILayer::renderer", this->renderer);
}
#endif

RTTI_INFO_IMPL_HASH(741949051u, ::Celeste::CompleteRenderer::ImageLayer, ThisTypeBaseTypesInfo);

CompleteRenderer::ImageLayer::ImageLayer(Microsoft::Xna::Framework::Vector2 offset, System::SharedPtr<Monocle::Atlas> atlas, System::SharedPtr<System::Xml::XmlElement> xml)
    : CompleteRenderer::Layer(xml)
    , Images(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MTexture>>>()), Frame(0)
    , FrameRate(0), Alpha(0), Scale(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position += offset;
    
    {
        for (System::String id : Calc::Attr(xml, u"img").Split(System::MakeArray<char16_t>({u','})))
        {
            if (atlas->Has(id))
            {
                this->Images->Add(atlas->idx_get(id));
            }
            else
            {
                this->Images->Add(nullptr);
            }
        }
        
    }
    this->FrameRate = Calc::AttrFloat(xml, u"fps", 6.f);
    this->Alpha = Calc::AttrFloat(xml, u"alpha", 1.f);
    this->Speed = Microsoft::Xna::Framework::Vector2(Calc::AttrFloat(xml, u"speedx", 0.f), Calc::AttrFloat(xml, u"speedy", 0.f));
    this->Scale = Calc::AttrFloat(xml, u"scale", 1.f);
}

void CompleteRenderer::ImageLayer::Update(System::SharedPtr<Monocle::Scene> scene)
{
    this->Frame += Engine::get_DeltaTime() * this->FrameRate;
    this->Offset += this->Speed * Engine::get_DeltaTime();
}

void CompleteRenderer::ImageLayer::Render(Microsoft::Xna::Framework::Vector2 scroll)
{
    Microsoft::Xna::Framework::Vector2 vector = Calc::Floor(Celeste::CompleteRenderer::Layer::GetScrollPosition(scroll));
    System::SharedPtr<MTexture> mtexture = this->Images->idx_get((int32_t)(System::Math::Modulus(this->Frame,(float)this->Images->get_Count())));
    if (mtexture != nullptr)
    {
        bool flag = SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode;
        if (flag)
        {
            vector.X = 1920.f - vector.X - mtexture->get_DrawOffset().X * this->Scale - (float)mtexture->get_Texture()->Texture->get_Width() * this->Scale;
            vector.Y += mtexture->get_DrawOffset().Y * this->Scale;
        }
        else
        {
            vector += mtexture->get_DrawOffset() * this->Scale;
        }
        Microsoft::Xna::Framework::Rectangle clipRect = mtexture->get_ClipRect();
        bool flag2 = this->Offset.X != 0.f || this->Offset.Y != 0.f;
        if (flag2)
        {
            clipRect = Microsoft::Xna::Framework::Rectangle((int32_t)(-this->Offset.X / this->Scale) + 1, (int32_t)(-this->Offset.Y / this->Scale) + 1, mtexture->get_ClipRect().Width - 2, mtexture->get_ClipRect().Height - 2);
            HiresRenderer::EndRender();
            HiresRenderer::BeginRender(Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearWrap);
        }
        Draw::get_SpriteBatch()->Draw(mtexture->get_Texture()->Texture, vector, System::Nullable<Microsoft::Xna::Framework::Rectangle>(clipRect), Microsoft::Xna::Framework::Color::get_White() * this->Alpha, 0.f, Microsoft::Xna::Framework::Vector2::get_Zero(), this->Scale, flag ? Microsoft::Xna::Framework::Graphics::SpriteEffects::FlipHorizontally : Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
        if (flag2)
        {
            HiresRenderer::EndRender();
            HiresRenderer::BeginRender(Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp);
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CompleteRenderer::ImageLayer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    CompleteRenderer::Layer::GetSharedMembers(result);
    
    result.Add("Celeste::CompleteRenderer::ImageLayer::Images", this->Images);
    result.Add("Celeste::CompleteRenderer::ImageLayer::Offset", this->Offset);
    result.Add("Celeste::CompleteRenderer::ImageLayer::Speed", this->Speed);
}
#endif


RTTI_INFO_IMPL_HASH(2225057157u, ::Celeste::CompleteRenderer, ThisTypeBaseTypesInfo);

const float CompleteRenderer::ScrollRange = 200.f;
const float CompleteRenderer::ScrollSpeed = 600.f;

bool CompleteRenderer::get_HasUI()
{
    return pr_HasUI;
}

void CompleteRenderer::set_HasUI(bool value)
{
    pr_HasUI = value;
}

CompleteRenderer::CompleteRenderer(System::SharedPtr<System::Xml::XmlElement> xml, System::SharedPtr<Monocle::Atlas> atlas, float delay, System::Action<> onDoneSlide /* = nullptr*/)
    : pr_HasUI(false), SlideDuration(1.5f)
    , Layers(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<CompleteRenderer::Layer>>>())
    , Scale(0), fadeAlpha(1.f), controlMult(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->atlas = atlas;
    this->xml = xml;
    if (xml != nullptr)
    {
        if (xml->idx_get(u"start") != nullptr)
        {
            this->StartScroll = Calc::Position(xml->idx_get(u"start"));
        }
        if (xml->idx_get(u"center") != nullptr)
        {
            this->CenterScroll = Calc::Position(xml->idx_get(u"center"));
        }
        if (xml->idx_get(u"offset") != nullptr)
        {
            this->Offset = Calc::Position(xml->idx_get(u"offset"));
        }
        
        {
            auto obj_enumerator = (xml->idx_get(u"layers"))->GetEnumerator();
            while (obj_enumerator->MoveNext())
            {
                auto&& obj = obj_enumerator->get_Current();
                
                if (System::ObjectExt::Is<System::Xml::XmlElement>(obj))
                {
                    System::SharedPtr<System::Xml::XmlElement> xmlElement = System::AsCast<System::Xml::XmlElement>(obj);
                    if (xmlElement->get_Name() == u"layer")
                    {
                        this->Layers->Add(System::MakeObject<CompleteRenderer::ImageLayer>(this->Offset, atlas, xmlElement));
                    }
                    else if (xmlElement->get_Name() == u"ui")
                    {
                        this->set_HasUI(true);
                        this->Layers->Add(System::MakeObject<CompleteRenderer::UILayer>(System::MakeSharedPtr(this), xmlElement));
                    }
                }
            }
        }
    }
    this->Scroll = this->StartScroll;
    this->routine = System::MakeObject<Coroutine>(this->SlideRoutine(delay, onDoneSlide), true);
}

void CompleteRenderer::Dispose()
{
    if (this->atlas != nullptr)
    {
        this->atlas->Dispose();
    }
}

System::SharedPtr<System::Collections::IEnumerator> CompleteRenderer::SlideRoutine(float delay, System::Action<> onDoneSlide)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return delay;
    
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / this->SlideDuration)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        this->Scroll = Microsoft::Xna::Framework::Vector2::Lerp(this->StartScroll, this->CenterScroll, Ease::SineOut(p));
        this->fadeAlpha = Calc::LerpClamp(1.f, 0.f, p * 2.f);
    }
    this->Scroll = this->CenterScroll;
    this->fadeAlpha = 0.f;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    if (onDoneSlide != nullptr)
    {
        onDoneSlide();
    }
    for (; ; )
    {
        this->controlMult = Calc::Approach(this->controlMult, 1.f, 5.f * Engine::get_DeltaTime());
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void CompleteRenderer::Update(System::SharedPtr<Monocle::Scene> scene)
{
    Microsoft::Xna::Framework::Vector2 vector = Input::Aim->get_Value();
    vector += Input::MountainAim->get_Value();
    if (vector.Length() > 1.f)
    {
        vector.Normalize();
    }
    vector *= 200.f;
    this->controlScroll = Calc::Approach(this->controlScroll, vector, 600.f * Engine::get_DeltaTime());
    
    {
        auto layer_enumerator = (this->Layers)->GetEnumerator();
        while (layer_enumerator->MoveNext())
        {
            auto&& layer = layer_enumerator->get_Current();
            
            layer->Update(scene);
        }
    }
    this->routine->Update();
}

void CompleteRenderer::RenderContent(System::SharedPtr<Monocle::Scene> scene)
{
    HiresRenderer::BeginRender(Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp);
    
    {
        auto layer_enumerator = (this->Layers)->GetEnumerator();
        while (layer_enumerator->MoveNext())
        {
            auto&& layer = layer_enumerator->get_Current();
            
            layer->Render(-this->Scroll - this->controlScroll * this->controlMult);
        }
    }
    if (this->RenderPostUI != nullptr)
    {
        this->RenderPostUI();
    }
    if (this->fadeAlpha > 0.f)
    {
        Draw::Rect(-10.f, -10.f, (float)(Engine::get_Width() + 20), (float)(Engine::get_Height() + 20), Microsoft::Xna::Framework::Color::get_Black() * this->fadeAlpha);
    }
    HiresRenderer::EndRender();
}

CompleteRenderer::~CompleteRenderer()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CompleteRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    HiresRenderer::GetSharedMembers(result);
    
    result.Add("Celeste::CompleteRenderer::Layers", this->Layers);
    result.Add("Celeste::CompleteRenderer::Scroll", this->Scroll);
    result.Add("Celeste::CompleteRenderer::StartScroll", this->StartScroll);
    result.Add("Celeste::CompleteRenderer::CenterScroll", this->CenterScroll);
    result.Add("Celeste::CompleteRenderer::Offset", this->Offset);
    result.Add("Celeste::CompleteRenderer::RenderUI", this->RenderUI);
    result.Add("Celeste::CompleteRenderer::RenderPostUI", this->RenderPostUI);
    result.Add("Celeste::CompleteRenderer::atlas", this->atlas);
    result.Add("Celeste::CompleteRenderer::xml", this->xml);
    result.Add("Celeste::CompleteRenderer::routine", this->routine);
    result.Add("Celeste::CompleteRenderer::controlScroll", this->controlScroll);
}
#endif

} // namespace Celeste
