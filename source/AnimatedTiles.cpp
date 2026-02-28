#include "AnimatedTiles.h"

#include <system/random.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/dictionary.h>
#include <system/array.h>

#include "Monocle/VirtualMap.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "AnimatedTilesBank.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(425765735u, ::Celeste::AnimatedTiles::Tile, ThisTypeBaseTypesInfo);

AnimatedTiles::Tile::Tile() : AnimationID(0), Frame(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AnimatedTiles::Tile::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::AnimatedTiles::Tile::Scale", this->Scale);
}
#endif


RTTI_INFO_IMPL_HASH(3585998041u, ::Celeste::AnimatedTiles, ThisTypeBaseTypesInfo);

AnimatedTiles::AnimatedTiles(int32_t columns, int32_t rows, System::SharedPtr<AnimatedTilesBank> bank)
    : Component(true, true), Color(Microsoft::Xna::Framework::Color::get_White()), Alpha(1.f)
{
    this->tiles = System::MakeObject<VirtualMap<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AnimatedTiles::Tile>>>>>(columns, rows, nullptr);
    this->Bank = bank;
}

void AnimatedTiles::Set(int32_t x, int32_t y, System::String name, float scaleX /* = 1.f*/, float scaleY /* = 1.f*/)
{
    if (System::String::IsNullOrEmpty(name))
    {
        return;
    }
    AnimatedTilesBank::Animation animation = this->Bank->AnimationsByName->idx_get(name);
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AnimatedTiles::Tile>>> list = this->tiles->idx_get(x, y);
    if (list == nullptr)
    {
        list = (this->tiles->idx_set(x, y, System::MakeObject<System::Collections::Generic::List<System::SharedPtr<AnimatedTiles::Tile>>>()));
    }
    list->Add([&]{ auto tmp_0 = System::MakeObject<AnimatedTiles::Tile>(); tmp_0->AnimationID = animation.ID; tmp_0->Frame = (float)Calc::Random->Next(animation.Frames->get_Length()); tmp_0->Scale = Microsoft::Xna::Framework::Vector2(scaleX, scaleY); return tmp_0; }());
}

Microsoft::Xna::Framework::Rectangle AnimatedTiles::GetClippedRenderTiles(int32_t extend)
{
    Microsoft::Xna::Framework::Vector2 vector = Monocle::Component::get_Entity()->Position + this->Position;
    int32_t num;
    int32_t num2;
    int32_t num3;
    int32_t num4;
    if (this->ClipCamera == nullptr)
    {
        num = -extend;
        num2 = -extend;
        num3 = this->tiles->Columns + extend;
        num4 = this->tiles->Rows + extend;
    }
    else
    {
        System::SharedPtr<Camera> clipCamera = this->ClipCamera;
        num = (int32_t)System::Math::Max(0.0, System::Math::Floor((double)((clipCamera->get_Left() - vector.X) / 8.f)) - (double)extend);
        num2 = (int32_t)System::Math::Max(0.0, System::Math::Floor((double)((clipCamera->get_Top() - vector.Y) / 8.f)) - (double)extend);
        num3 = (int32_t)System::Math::Min((double)this->tiles->Columns, System::Math::Ceiling((double)((clipCamera->get_Right() - vector.X) / 8.f)) + (double)extend);
        num4 = (int32_t)System::Math::Min((double)this->tiles->Rows, System::Math::Ceiling((double)((clipCamera->get_Bottom() - vector.Y) / 8.f)) + (double)extend);
    }
    num = System::Math::Max(num, 0);
    num2 = System::Math::Max(num2, 0);
    num3 = System::Math::Min(num3, this->tiles->Columns);
    num4 = System::Math::Min(num4, this->tiles->Rows);
    return Microsoft::Xna::Framework::Rectangle(num, num2, num3 - num, num4 - num2);
}

void AnimatedTiles::Update()
{
    Microsoft::Xna::Framework::Rectangle clippedRenderTiles = this->GetClippedRenderTiles(1);
    for (int32_t i = clippedRenderTiles.get_Left(); i < clippedRenderTiles.get_Right(); i++)
    {
        for (int32_t j = clippedRenderTiles.get_Top(); j < clippedRenderTiles.get_Bottom(); j++)
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AnimatedTiles::Tile>>> list = this->tiles->idx_get(i, j);
            if (list != nullptr)
            {
                for (int32_t k = 0; k < list->get_Count(); k++)
                {
                    AnimatedTilesBank::Animation animation = this->Bank->Animations->idx_get(list->idx_get(k)->AnimationID);
                    list->idx_get(k)->Frame += Engine::get_DeltaTime() / animation.Delay;
                }
            }
        }
    }
}

void AnimatedTiles::Render()
{
    this->RenderAt(Monocle::Component::get_Entity()->Position + this->Position);
}

void AnimatedTiles::RenderAt(Microsoft::Xna::Framework::Vector2 position)
{
    Microsoft::Xna::Framework::Rectangle clippedRenderTiles = this->GetClippedRenderTiles(1);
    Microsoft::Xna::Framework::Color color = this->Color * this->Alpha;
    for (int32_t i = clippedRenderTiles.get_Left(); i < clippedRenderTiles.get_Right(); i++)
    {
        for (int32_t j = clippedRenderTiles.get_Top(); j < clippedRenderTiles.get_Bottom(); j++)
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<AnimatedTiles::Tile>>> list = this->tiles->idx_get(i, j);
            if (list != nullptr)
            {
                for (int32_t k = 0; k < list->get_Count(); k++)
                {
                    System::SharedPtr<AnimatedTiles::Tile> tile = list->idx_get(k);
                    AnimatedTilesBank::Animation animation = this->Bank->Animations->idx_get(tile->AnimationID);
                    animation.Frames[(int32_t)tile->Frame % animation.Frames->get_Length()]->Draw(position + animation.Offset + Microsoft::Xna::Framework::Vector2((float)i + 0.5f, (float)j + 0.5f) * 8.f, animation.Origin, color, tile->Scale);
                }
            }
        }
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void AnimatedTiles::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::AnimatedTiles::ClipCamera", this->ClipCamera);
    result.Add("Celeste::AnimatedTiles::Position", this->Position);
    result.Add("Celeste::AnimatedTiles::Color", this->Color);
    result.Add("Celeste::AnimatedTiles::Bank", this->Bank);
    result.Add("Celeste::AnimatedTiles::tiles", this->tiles);
}
#endif

} // namespace Celeste
