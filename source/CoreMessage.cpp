#include "CoreMessage.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/enum_helpers.h>
#include <system/array.h>
#include <cstdint>

#include "Tags.h"
#include "SaveData.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Level.h"
#include "Language.h"
#include "EntityData.h"
#include "Dialog.h"
#include "Assists.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(887166943u, ::Celeste::CoreMessage, ThisTypeBaseTypesInfo);

CoreMessage::CoreMessage(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), alpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    System::ArrayPtr<System::String> array = Dialog::Clean(u"app_ending", nullptr).Split(System::MakeArray<char16_t>({u'\n', u'\r'}), System::StringSplitOptions::RemoveEmptyEntries);
    this->text = array[data->Int(u"line", 0)];
}

void CoreMessage::Update()
{
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity != nullptr)
    {
        this->alpha = Ease::CubeInOut(Calc::ClampedMap(System::Math::Abs(Monocle::Entity::get_X() - entity->get_X()), 0.f, 128.f, 1.f, 0.f));
    }
    Monocle::Entity::Update();
}

void CoreMessage::Render()
{
    Microsoft::Xna::Framework::Vector2 position = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Position;
    Microsoft::Xna::Framework::Vector2 value = position + Microsoft::Xna::Framework::Vector2(160.f, 90.f);
    Microsoft::Xna::Framework::Vector2 vector = (this->Position - position + (this->Position - value) * 0.2f) * 6.f;
    if (SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode)
    {
        vector.X = 1920.f - vector.X;
    }
    ActiveFont::Draw(this->text, vector, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 1.25f, Microsoft::Xna::Framework::Color::get_White() * this->alpha);
}

CoreMessage::~CoreMessage()
{
}

} // namespace Celeste
