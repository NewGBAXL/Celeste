#include "Bridge.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/array.h>

#include "SoundSource.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "EntityData.h"
#include "BridgeTile.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(916058354u, ::Celeste::Bridge, ThisTypeBaseTypesInfo);

Bridge::Bridge(Microsoft::Xna::Framework::Vector2 position, int32_t width, float gapStartX, float gapEndX)
    : Entity(position), canCollapse(false), canEndCollapseA(false), canEndCollapseB(false), collapseTimer(0), width(0)
    , tileSizes(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Rectangle>>())
    , ending(false), gapStartX(0), gapEndX(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->width = width;
    this->gapStartX = gapStartX;
    this->gapEndX = gapEndX;
    this->tileSizes->Add(Microsoft::Xna::Framework::Rectangle(0, 0, 16, 52));
    this->tileSizes->Add(Microsoft::Xna::Framework::Rectangle(16, 0, 8, 52));
    this->tileSizes->Add(Microsoft::Xna::Framework::Rectangle(24, 0, 8, 52));
    this->tileSizes->Add(Microsoft::Xna::Framework::Rectangle(32, 0, 8, 52));
    this->tileSizes->Add(Microsoft::Xna::Framework::Rectangle(40, 0, 8, 52));
    this->tileSizes->Add(Microsoft::Xna::Framework::Rectangle(48, 0, 8, 52));
    this->tileSizes->Add(Microsoft::Xna::Framework::Rectangle(56, 0, 8, 52));
    this->tileSizes->Add(Microsoft::Xna::Framework::Rectangle(64, 0, 8, 52));
    this->tileSizes->Add(Microsoft::Xna::Framework::Rectangle(72, 0, 8, 52));
    this->tileSizes->Add(Microsoft::Xna::Framework::Rectangle(80, 0, 16, 52));
    this->tileSizes->Add(Microsoft::Xna::Framework::Rectangle(96, 0, 8, 52));
    Monocle::Entity::Add(this->collapseSfx = System::MakeObject<SoundSource>());
}

Bridge::Bridge(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Bridge(data->Position + offset, data->Width, data->Nodes[0].X, data->Nodes[1].X)
{
}

void Bridge::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    this->level = (System::AsCast<Celeste::Level>(scene));
    this->tiles = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<BridgeTile>>>();
    this->gapStartX += (float)this->level->get_Bounds().get_Left();
    this->gapEndX += (float)this->level->get_Bounds().get_Left();
    Calc::PushRandom(1);
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    int32_t num = 0;
    while (position.X < Monocle::Entity::get_X() + (float)this->width)
    {
        Microsoft::Xna::Framework::Rectangle rectangle;
        if (num >= 2 && num <= 7)
        {
            rectangle = this->tileSizes->idx_get(2 + Calc::Random->Next(6));
        }
        else
        {
            rectangle = this->tileSizes->idx_get(num);
        }
        if (position.X < this->gapStartX || position.X >= this->gapEndX)
        {
            System::SharedPtr<BridgeTile> bridgeTile = System::MakeObject<BridgeTile>(position, rectangle);
            this->tiles->Add(bridgeTile);
            this->level->Add(bridgeTile);
        }
        position.X += (float)rectangle.Width;
        num = (num + 1) % this->tileSizes->get_Count();
    }
    Calc::PopRandom();
}

void Bridge::Update()
{
    Monocle::Entity::Update();
    System::SharedPtr<Player> entity = this->level->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    if (entity == nullptr || entity->get_Dead())
    {
        this->collapseSfx->Stop(true);
    }
    if (!this->canCollapse)
    {
        if (entity != nullptr && entity->get_X() >= Monocle::Entity::get_X() + 112.f)
        {
            Audio::SetMusic(u"event:/music/lvl0/bridge", true, true);
            this->collapseSfx->Play(u"event:/game/00_prologue/bridge_rumble_loop", nullptr, 0.f);
            this->canCollapse = true;
            this->canEndCollapseA = true;
            this->canEndCollapseB = true;
            for (int32_t i = 0; i < 11; i++)
            {
                this->tiles->idx_get(0)->Fall(Calc::Range(Calc::Random, 0.1f, 0.5f));
                this->tiles->RemoveAt(0);
            }
            return;
        }
    }
    else if (this->tiles->get_Count() > 0)
    {
        if (entity != nullptr)
        {
            if (this->canEndCollapseA && entity->get_X() > Monocle::Entity::get_X() + (float)this->width - 216.f)
            {
                this->canEndCollapseA = false;
                for (int32_t j = 0; j < 5; j++)
                {
                    this->tiles->idx_get(this->tiles->get_Count() - 8)->Fall(Calc::Range(Calc::Random, 0.1f, 0.5f));
                    this->tiles->RemoveAt(this->tiles->get_Count() - 8);
                }
                return;
            }
            if (this->canEndCollapseB && entity->get_X() > Monocle::Entity::get_X() + (float)this->width - 104.f)
            {
                this->canEndCollapseB = false;
                int32_t num = 0;
                while (num < 7 && this->tiles->get_Count() > 0)
                {
                    this->tiles->idx_get(this->tiles->get_Count() - 1)->Fall(Calc::Range(Calc::Random, 0.1f, 0.3f));
                    this->tiles->RemoveAt(this->tiles->get_Count() - 1);
                    num++;
                }
                return;
            }
            if (this->collapseTimer <= 0.f)
            {
                this->tiles->idx_get(0)->Fall(0.2f);
                this->tiles->RemoveAt(0);
                this->collapseTimer = 0.2f;
                return;
            }
            this->collapseTimer -= Engine::get_DeltaTime();
            if (this->tiles->get_Count() >= 5 && entity->get_X() >= this->tiles->idx_get(4)->get_X())
            {
                int32_t index = 0;
                this->tiles->idx_get(index)->Fall(0.2f);
                this->tiles->RemoveAt(index);
                return;
            }
        }
    }
    else if (!this->ending)
    {
        this->ending = true;
        this->StopCollapseLoop();
    }
}

void Bridge::StopCollapseLoop()
{
    this->collapseSfx->Stop(true);
}

Bridge::~Bridge()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Bridge::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::Bridge::tiles", this->tiles);
    result.Add("Celeste::Bridge::level", this->level);
    result.Add("Celeste::Bridge::tileSizes", this->tileSizes);
    result.Add("Celeste::Bridge::collapseSfx", this->collapseSfx);
}
#endif

} // namespace Celeste
