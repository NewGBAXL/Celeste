#include "TempleCrackedBlock.h"

#include <system/scope_guard.h>
#include <system/multi_array.h>
#include <system/collections/list.h>

#include "Player.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Atlas.h"
#include "LightOcclude.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Debris.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4102730026u, ::Celeste::TempleCrackedBlock, ThisTypeBaseTypesInfo);

TempleCrackedBlock::TempleCrackedBlock(EntityID eid, Microsoft::Xna::Framework::Vector2 position, float width, float height, bool persistent)
    : Solid(position, width, height, true), persistent(false), frame(0), broken(false), frames(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->eid = eid;
    this->persistent = persistent;
    this->Collidable = (this->Visible = false);
    int32_t num = (int32_t)(width / 8.f);
    int32_t num2 = (int32_t)(height / 8.f);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(u"objects/temple/breakBlock");
    this->tiles = System::MakeArray<std::vector<std::vector<System::SharedPtr<MTexture>>>>(num);
    RESIZE_MARRAY(i1, this->tiles->data(), num2)
    RESIZE_MARRAY(i2, this->tiles[i1], atlasSubtextures->get_Count())
    RESIZE_MARRAY_END()
    RESIZE_MARRAY_END()
    
    this->frames = atlasSubtextures->get_Count();
    for (int32_t i = 0; i < num; i++)
    {
        for (int32_t j = 0; j < num2; j++)
        {
            int32_t num3;
            if (i < num / 2 && i < 2)
            {
                num3 = i;
            }
            else if (i >= num / 2 && i >= num - 2)
            {
                num3 = 5 - (num - i - 1);
            }
            else
            {
                num3 = 2 + i % 2;
            }
            int32_t num4;
            if (j < num2 / 2 && j < 2)
            {
                num4 = j;
            }
            else if (j >= num2 / 2 && j >= num2 - 2)
            {
                num4 = 5 - (num2 - j - 1);
            }
            else
            {
                num4 = 2 + j % 2;
            }
            for (int32_t k = 0; k < atlasSubtextures->get_Count(); k++)
            {
                this->tiles[i][j][k] = atlasSubtextures->idx_get(k)->GetSubtexture(num3 * 8, num4 * 8, 8, 8, nullptr);
            }
        }
    }
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(0.5f));
}

TempleCrackedBlock::TempleCrackedBlock(EntityID eid, System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : TempleCrackedBlock(eid, data->Position + offset, (float)data->Width, (float)data->Height, data->Bool(u"persistent", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void TempleCrackedBlock::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (Monocle::Entity::CollideCheck<System::SharedPtr<Player> >())
    {
        if (this->persistent)
        {
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->DoNotLoad->Add(this->eid);
        }
        Monocle::Entity::RemoveSelf();
        return;
    }
    this->Collidable = (this->Visible = true);
}

void TempleCrackedBlock::Update()
{
    Celeste::Solid::Update();
    if (this->broken)
    {
        this->frame += Engine::get_DeltaTime() * 15.f;
        if (this->frame >= (float)this->frames)
        {
            Monocle::Entity::RemoveSelf();
        }
    }
}

void TempleCrackedBlock::Render()
{
    int32_t num = (int32_t)this->frame;
    if (num < this->frames)
    {
        int32_t num2 = 0;
        while ((float)num2 < Celeste::Solid::get_Width() / 8.f)
        {
            int32_t num3 = 0;
            while ((float)num3 < Celeste::Solid::get_Height() / 8.f)
            {
                this->tiles[num2][num3][num]->Draw(this->Position + Microsoft::Xna::Framework::Vector2((float)num2, (float)num3) * 8.f);
                num3++;
            }
            num2++;
        }
    }
}

void TempleCrackedBlock::Break(Microsoft::Xna::Framework::Vector2 from)
{
    if (this->persistent)
    {
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Session->DoNotLoad->Add(this->eid);
    }
    Audio::Play(u"event:/game/05_mirror_temple/crackedwall_vanish", Celeste::Solid::get_Center());
    this->broken = true;
    this->Collidable = false;
    int32_t num = 0;
    while ((float)num < Celeste::Solid::get_Width() / 8.f)
    {
        int32_t num2 = 0;
        while ((float)num2 < Celeste::Solid::get_Height() / 8.f)
        {
            Celeste::Solid::get_Scene()->Add(Engine::get_Pooler()->Create<System::SharedPtr<Debris> >()->Init(this->Position + Microsoft::Xna::Framework::Vector2((float)(num * 8 + 4), (float)(num2 * 8 + 4)), u'1', true)->BlastFrom(from));
            num2++;
        }
        num++;
    }
}

TempleCrackedBlock::~TempleCrackedBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TempleCrackedBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::TempleCrackedBlock::eid", this->eid);
    result.Add("Celeste::TempleCrackedBlock::tiles", this->tiles);
}
#endif

} // namespace Celeste
