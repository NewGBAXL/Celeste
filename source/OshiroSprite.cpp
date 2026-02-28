#include "OshiroSprite.h"

#include <system/string_comparison.h>
#include <system/scope_guard.h>
#include <functional>

#include "Textbox.h"
#include "Monocle/Wiggler.h"
#include "Monocle/Tracker.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"
#include "Monocle/Component.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(668931312u, ::Celeste::OshiroSprite, ThisTypeBaseTypesInfo);

OshiroSprite::OshiroSprite(int32_t facing) : AllowSpriteChanges(true), AllowTurnInvisible(true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Scale.X = (float)facing;
    GFX::SpriteBank->CreateOn(System::MakeSharedPtr(this), u"oshiro");
}

void OshiroSprite::_anonymous_method_0(System::SharedPtr<OshiroSprite> self, float f)
{
    this->Scale.X = (float)System::Math::Sign(this->Scale.X) * (1.f + f * 0.2f);
    this->Scale.Y = 1.f - f * 0.2f;
}

void OshiroSprite::Added(System::SharedPtr<Monocle::Entity> entity)
{
    Monocle::Component::Added(entity);
    entity->Add(this->wiggler = Wiggler::Create(0.3f, 2.f, static_cast<System::Action<float>>(std::bind(&OshiroSprite::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
}

void OshiroSprite::Update()
{
    Monocle::Sprite::Update();
    if (this->AllowSpriteChanges)
    {
        System::SharedPtr<Textbox> entity = Monocle::Sprite::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Textbox> >();
        if (entity != nullptr)
        {
            if (entity->get_PortraitName().Equals(u"oshiro", System::StringComparison::OrdinalIgnoreCase) && entity->get_PortraitAnimation().StartsWith(u"side", System::StringComparison::OrdinalIgnoreCase))
            {
                if (System::ObjectExt::Equals(Monocle::Sprite::get_CurrentAnimationID(), u"idle"))
                {
                    this->Pop(u"side", true);
                }
            }
            else if (System::ObjectExt::Equals(Monocle::Sprite::get_CurrentAnimationID(), u"side"))
            {
                this->Pop(u"idle", true);
            }
        }
    }
    if (this->AllowTurnInvisible && this->Visible)
    {
        System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Sprite::get_Scene());
        this->Visible = (Monocle::Sprite::get_RenderPosition().X > (float)(level->get_Bounds().get_Left() - 8) && Monocle::Sprite::get_RenderPosition().Y > (float)(level->get_Bounds().get_Top() - 8) && Monocle::Sprite::get_RenderPosition().X < (float)(level->get_Bounds().get_Right() + 8) && Monocle::Sprite::get_RenderPosition().Y < (float)(level->get_Bounds().get_Bottom() + 16));
    }
}

void OshiroSprite::Wiggle()
{
    this->wiggler->Start();
}

void OshiroSprite::Pop(System::String name, bool flip)
{
    if (!System::ObjectExt::Equals(Monocle::Sprite::get_CurrentAnimationID(), name))
    {
        Monocle::Sprite::Play(name, false, false);
        if (flip)
        {
            this->Scale.X = -this->Scale.X;
            if (this->Scale.X < 0.f)
            {
                Audio::Play(u"event:/char/oshiro/chat_turn_left", Monocle::Sprite::get_Entity()->Position);
            }
            else
            {
                Audio::Play(u"event:/char/oshiro/chat_turn_right", Monocle::Sprite::get_Entity()->Position);
            }
        }
        this->wiggler->Start();
    }
}

OshiroSprite::~OshiroSprite()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void OshiroSprite::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Sprite::GetSharedMembers(result);
    
    result.Add("Celeste::OshiroSprite::wiggler", this->wiggler);
}
#endif

} // namespace Celeste
