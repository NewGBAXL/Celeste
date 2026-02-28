#include "MiniTextbox.h"

#include <xml/xml_element.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>
#include <system/action.h>
#include <functional>

#include "TransitionListener.h"
#include "Tags.h"
#include "SoundSource.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteDataSource.h"
#include "Monocle/SpriteData.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Language.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Dialog.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2894570302u, ::Celeste::MiniTextbox, ThisTypeBaseTypesInfo);

const float MiniTextbox::TextScale = 0.75f;
const float MiniTextbox::BoxWidth = 1688.f;
const float MiniTextbox::BoxHeight = 144.f;
const float MiniTextbox::HudElementHeight = 180.f;

bool MiniTextbox::get_Displayed()
{
    
    {
        auto entity_enumerator = (Engine::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<MiniTextbox> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<MiniTextbox> miniTextbox = System::ExplicitCast<Celeste::MiniTextbox>(entity);
            if (!miniTextbox->closing && miniTextbox->ease > 0.25f)
            {
                return true;
            }
        }
    }
    return false;
}

void MiniTextbox::_anonymous_method_0(System::SharedPtr<MiniTextbox> self)
{
    if (!this->closing)
    {
        this->routine->Replace(this->Close());
    }
}

MiniTextbox::MiniTextbox(System::String dialogId) : index(0), ease(0), closing(false), portraitSize(0)
    , portraitScale(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::TransitionUpdate)));
    this->portraitSize = 112.f;
    this->box = GFX::Portraits->idx_get(u"textbox/default_mini");
    this->text = FancyText::Parse(Dialog::Get(dialogId.Trim(), nullptr), (int32_t)(1688.f - this->portraitSize - 32.f), 2, 1.f, nullptr, nullptr);
    
    {
        auto node_enumerator = (this->text->Nodes)->GetEnumerator();
        while (node_enumerator->MoveNext())
        {
            auto&& node = node_enumerator->get_Current();
            
            if (System::ObjectExt::Is<FancyText::Portrait>(node))
            {
                System::SharedPtr<FancyText::Portrait> portrait = System::AsCast<Celeste::FancyText::Portrait>(node);
                this->portraitData = portrait;
                this->portrait = GFX::PortraitsSpriteBank->Create(System::String(u"portrait_") + portrait->Sprite);
                System::SharedPtr<System::Xml::XmlElement> xml = GFX::PortraitsSpriteBank->SpriteData->idx_get(System::String(u"portrait_") + portrait->Sprite)->Sources->idx_get(0)->XML;
                this->portraitScale = this->portraitSize / Calc::AttrFloat(xml, u"size", 160.f);
                System::String id = System::String(u"textbox/") + Calc::Attr(xml, u"textbox", u"default") + u"_mini";
                if (GFX::Portraits->Has(id))
                {
                    this->box = GFX::Portraits->idx_get(id);
                }
                Monocle::Entity::Add(this->portrait);
            }
        }
    }
    Monocle::Entity::Add(this->routine = System::MakeObject<Coroutine>(this->Routine(), true));
    this->routine->UseRawDeltaTime = true;
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<TransitionListener>(); tmp_0->OnOutBegin = std::bind(&MiniTextbox::_anonymous_method_0, this, System::MakeSharedPtr(this)); return tmp_0; }());
    if (Level::DialogSnapshot == nullptr)
    {
        Level::DialogSnapshot = Audio::CreateSnapshot(u"snapshot:/dialogue_in_progress", false);
    }
    Audio::ResumeSnapshot(Level::DialogSnapshot);
}

System::SharedPtr<System::Collections::IEnumerator> MiniTextbox::Routine()
{
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Entity>>> entities = Monocle::Entity::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<MiniTextbox> >();
    
    {
        auto entity_enumerator = (entities)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<MiniTextbox> miniTextbox = System::ExplicitCast<Celeste::MiniTextbox>(entity);
            if (miniTextbox != this)
            {
                miniTextbox->Add(System::MakeObject<Coroutine>(miniTextbox->Close(), true));
            }
        }
    }
    if (entities->get_Count() > 0)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.3f;
        
    }
    while ((this->ease += Engine::get_DeltaTime() * 4.f) < 1.f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->ease = 1.f;
    if (this->portrait != nullptr)
    {
        System::String beginAnim = System::String(u"begin_") + this->portraitData->Animation;
        if (this->portrait->Has(beginAnim))
        {
            this->portrait->Play(beginAnim, false, false);
            while (this->portrait->get_CurrentAnimationID() == beginAnim && this->portrait->get_Animating())
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
        }
        this->portrait->Play(System::String(u"talk_") + this->portraitData->Animation, false, false);
        this->talkerSfx = System::MakeObject<SoundSource>()->Play(this->portraitData->SfxEvent, nullptr, 0.f);
        this->talkerSfx->Param(u"dialogue_portrait", (float)this->portraitData->SfxExpression);
        this->talkerSfx->Param(u"dialogue_end", 0.f);
        Monocle::Entity::Add(this->talkerSfx);
        beginAnim.reset();
    }
    float num = 0.f;
    while (this->index < this->text->Nodes->get_Count())
    {
        if (System::ObjectExt::Is<FancyText::Char>(this->text->Nodes->idx_get(this->index)))
        {
            num += (System::AsCast<Celeste::FancyText::Char>(this->text->Nodes->idx_get(this->index)))->Delay;
        }
        this->index++;
        if (num > 0.016f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return num;
            
            num = 0.f;
        }
    }
    if (this->portrait != nullptr)
    {
        this->portrait->Play(System::String(u"idle_") + this->portraitData->Animation, false, false);
    }
    if (this->talkerSfx != nullptr)
    {
        this->talkerSfx->Param(u"dialogue_portrait", 0.f);
        this->talkerSfx->Param(u"dialogue_end", 1.f);
    }
    Audio::EndSnapshot(Level::DialogSnapshot);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 3f;
    
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return this.Close ();
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> MiniTextbox::Close()
{
    if (!this->closing)
    {
        this->closing = true;
        while ((this->ease -= Engine::get_DeltaTime() * 4.f) > 0.f)
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        this->ease = 0.f;
        Monocle::Entity::RemoveSelf();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void MiniTextbox::Update()
{
    if ((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->RetryPlayerCorpse != nullptr && !this->closing)
    {
        this->routine->Replace(this->Close());
    }
    Monocle::Entity::Update();
}

void MiniTextbox::Render()
{
    if (this->ease <= 0.f)
    {
        return;
    }
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level->get_FrozenOrPaused() || level->RetryPlayerCorpse != nullptr || level->SkippingCutscene)
    {
        return;
    }
    Microsoft::Xna::Framework::Vector2 vector((float)(Engine::get_Width() / 2), 72.f + ((float)Engine::get_Width() - 1688.f) / 4.f);
    Microsoft::Xna::Framework::Vector2 vector2 = vector + Microsoft::Xna::Framework::Vector2(-828.f, -56.f);
    this->box->DrawCentered(vector, Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Vector2(1.f, this->ease));
    if (this->portrait != nullptr)
    {
        this->portrait->Scale = Microsoft::Xna::Framework::Vector2(1.f, this->ease) * this->portraitScale;
        this->portrait->set_RenderPosition(vector2 + Microsoft::Xna::Framework::Vector2(this->portraitSize / 2.f, this->portraitSize / 2.f));
        this->portrait->Render();
    }
    this->text->Draw(Microsoft::Xna::Framework::Vector2(vector2.X + this->portraitSize + 32.f, vector.Y), Microsoft::Xna::Framework::Vector2(0.f, 0.5f), Microsoft::Xna::Framework::Vector2(1.f, this->ease) * 0.75f, 1.f, 0, this->index);
}

void MiniTextbox::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Audio::EndSnapshot(Level::DialogSnapshot);
    Monocle::Entity::Removed(scene);
}

void MiniTextbox::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Audio::EndSnapshot(Level::DialogSnapshot);
    Monocle::Entity::SceneEnd(scene);
}

MiniTextbox::~MiniTextbox()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MiniTextbox::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::MiniTextbox::text", this->text);
    result.Add("Celeste::MiniTextbox::box", this->box);
    result.Add("Celeste::MiniTextbox::routine", this->routine);
    result.Add("Celeste::MiniTextbox::portrait", this->portrait);
    result.Add("Celeste::MiniTextbox::portraitData", this->portraitData);
    result.Add("Celeste::MiniTextbox::talkerSfx", this->talkerSfx);
}
#endif

} // namespace Celeste
