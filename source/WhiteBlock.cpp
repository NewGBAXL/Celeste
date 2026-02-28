#include "WhiteBlock.h"

#include <system/scope_guard.h>
#include <system/multi_array.h>

#include "Solid.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Grid.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Collider.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "HeartGem.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3727248589u, ::Celeste::WhiteBlock, ThisTypeBaseTypesInfo);

const float WhiteBlock::duckDuration = 3.f;

WhiteBlock::WhiteBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : JumpThru(data->Position + offset, 48, true), playerDuckTimer(0), enabled(true), activated(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::Add(this->sprite = System::MakeObject<Image>(GFX::Game->idx_get(u"objects/whiteblock")));
    Celeste::JumpThru::set_Depth(8990);
    this->SurfaceSoundIndex = 27;
}

void WhiteBlock::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::JumpThru::Awake(scene);
    if ((System::AsCast<Celeste::Level>(scene))->Session->HeartGem)
    {
        this->Disable();
    }
}

void WhiteBlock::Disable()
{
    this->enabled = false;
    this->sprite->Color = Microsoft::Xna::Framework::Color::get_White() * 0.25f;
    this->Collidable = false;
}

void WhiteBlock::Activate(System::SharedPtr<Player> player)
{
    Audio::Play(u"event:/game/04_cliffside/whiteblock_fallthru", Celeste::JumpThru::get_Center());
    this->activated = true;
    this->Collidable = false;
    player->set_Depth(10001);
    Celeste::JumpThru::set_Depth(-9000);
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::JumpThru::get_Scene());
    Microsoft::Xna::Framework::Rectangle rectangle(level->get_Bounds().get_Left() / 8, level->get_Bounds().Y / 8, level->get_Bounds().Width / 8, level->get_Bounds().Height / 8);
    Microsoft::Xna::Framework::Rectangle tileBounds = level->Session->MapData->TileBounds;
    System::ArrayPtr<std::vector<bool>> array = System::MakeArray<std::vector<bool>>(rectangle.Width);
    RESIZE_MARRAY_INIT(i1, array->data(), rectangle.Height, false)
    RESIZE_MARRAY_END()
    
    for (int32_t i = 0; i < rectangle.Width; i++)
    {
        for (int32_t j = 0; j < rectangle.Height; j++)
        {
            array[i][j] = (level->BgData->idx_get(i + rectangle.get_Left() - tileBounds.get_Left(), j + rectangle.get_Top() - tileBounds.get_Top()) != u'0');
        }
    }
    this->bgSolidTiles = System::MakeObject<Solid>(Microsoft::Xna::Framework::Vector2((float)level->get_Bounds().get_Left(), (float)level->get_Bounds().get_Top()), 1.f, 1.f, true);
    this->bgSolidTiles->set_Collider(System::MakeObject<Grid>(8.f, 8.f, array));
    Celeste::JumpThru::get_Scene()->Add(this->bgSolidTiles);
}

void WhiteBlock::Update()
{
    Celeste::Platform::Update();
    if (this->enabled)
    {
        if (!this->activated)
        {
            System::SharedPtr<Player> entity = Celeste::JumpThru::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
            if (Celeste::JumpThru::HasPlayerRider() && entity != nullptr && entity->get_Ducking())
            {
                this->playerDuckTimer += Engine::get_DeltaTime();
                if (this->playerDuckTimer >= 3.f)
                {
                    this->Activate(entity);
                }
            }
            else
            {
                this->playerDuckTimer = 0.f;
            }
            if ((System::AsCast<Celeste::Level>(Celeste::JumpThru::get_Scene()))->Session->HeartGem)
            {
                this->Disable();
                return;
            }
        }
        else if (Celeste::JumpThru::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<HeartGem> >() == nullptr)
        {
            System::SharedPtr<Player> entity2 = Celeste::JumpThru::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
            if (entity2 != nullptr)
            {
                this->Disable();
                entity2->set_Depth(0);
                Celeste::JumpThru::get_Scene()->Remove(this->bgSolidTiles);
            }
        }
    }
}

WhiteBlock::~WhiteBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void WhiteBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    JumpThru::GetSharedMembers(result);
    
    result.Add("Celeste::WhiteBlock::sprite", this->sprite);
    result.Add("Celeste::WhiteBlock::bgSolidTiles", this->bgSolidTiles);
}
#endif

} // namespace Celeste
