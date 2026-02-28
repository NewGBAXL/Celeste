#include "PlaybackBillboard.h"

#include <system/scope_guard.h>
#include <system/multi_array.h>

#include "Monocle/VirtualTexture.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Hitbox.h"
#include "Monocle/Draw.h"
#include "Monocle/Collider.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "EntityData.h"
#include "CustomBloom.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3426022044u, ::Celeste::PlaybackBillboard::FG, ThisTypeBaseTypesInfo);

PlaybackBillboard::FG::FG(System::SharedPtr<PlaybackBillboard> parent)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Parent = parent;
    Monocle::Entity::set_Depth(this->Parent->get_Depth() - 5);
}

void PlaybackBillboard::FG::Render()
{
    uint32_t seed = this->Parent->Seed;
    PlaybackBillboard::DrawNoise(this->Parent->get_Collider()->get_Bounds(), System::Ref(seed), Microsoft::Xna::Framework::Color::get_White() * 0.1f);
    int32_t num = (int32_t)this->Parent->get_Y();
    while ((float)num < this->Parent->get_Bottom())
    {
        float scale = 0.05f + (1.f + (float)System::Math::Sin((double)((float)num / 16.f + Monocle::Entity::get_Scene()->TimeActive * 2.f))) / 2.f * 0.2f;
        Draw::Line(this->Parent->get_X(), (float)num, this->Parent->get_X() + this->Parent->get_Width(), (float)num, Microsoft::Xna::Framework::Color::get_Teal() * scale);
        num += 2;
    }
}

PlaybackBillboard::FG::~FG()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PlaybackBillboard::FG::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::PlaybackBillboard::FG::Parent", this->Parent);
}
#endif


RTTI_INFO_IMPL_HASH(392400283u, ::Celeste::PlaybackBillboard, ThisTypeBaseTypesInfo);

const int32_t PlaybackBillboard::BGDepth = 9010;
Microsoft::Xna::Framework::Color PlaybackBillboard::BackgroundColor;

PlaybackBillboard::__StaticConstructor__ PlaybackBillboard::s_constructor__;

PlaybackBillboard::PlaybackBillboard(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset)
    : Seed(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Position = e->Position + offset;
    Monocle::Entity::set_Collider(System::MakeObject<Hitbox>((float)e->Width, (float)e->Height, 0.f, 0.f));
    Monocle::Entity::set_Depth(9010);
    Monocle::Entity::Add(System::MakeObject<CustomBloom>(static_cast<System::Action<>>(System::Delegate<void()>(&PlaybackBillboard::RenderBloom, this))));
}

void PlaybackBillboard::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    scene->Add(System::MakeObject<PlaybackBillboard::FG>(System::MakeSharedPtr(this)));
}

void PlaybackBillboard::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"scenery/tvSlices");
    this->tiles = System::MakeArray<std::vector<System::SharedPtr<MTexture>>>(mtexture->get_Width() / 8);
    RESIZE_MARRAY(i1, this->tiles->data(), mtexture->get_Height() / 8)
    RESIZE_MARRAY_END()
    
    for (int32_t i = 0; i < mtexture->get_Width() / 8; i++)
    {
        for (int32_t j = 0; j < mtexture->get_Height() / 8; j++)
        {
            this->tiles[i][j] = mtexture->GetSubtexture(Microsoft::Xna::Framework::Rectangle(i * 8, j * 8, 8, 8));
        }
    }
    int32_t num = (int32_t)(Monocle::Entity::get_Width() / 8.f);
    int32_t num2 = (int32_t)(Monocle::Entity::get_Height() / 8.f);
    for (int32_t k = -1; k <= num; k++)
    {
        this->AutoTile(k, -1);
        this->AutoTile(k, num2);
    }
    for (int32_t l = 0; l < num2; l++)
    {
        this->AutoTile(-1, l);
        this->AutoTile(num, l);
    }
}

void PlaybackBillboard::AutoTile(int32_t x, int32_t y)
{
    if (this->Empty(x, y))
    {
        bool flag = !this->Empty(x - 1, y);
        bool flag2 = !this->Empty(x + 1, y);
        bool flag3 = !this->Empty(x, y - 1);
        bool flag4 = !this->Empty(x, y + 1);
        bool flag5 = !this->Empty(x - 1, y - 1);
        bool flag6 = !this->Empty(x + 1, y - 1);
        bool flag7 = !this->Empty(x - 1, y + 1);
        bool flag8 = !this->Empty(x + 1, y + 1);
        if (!flag2 && !flag4 && flag8)
        {
            this->Tile(x, y, this->tiles[0][0]);
            return;
        }
        if (!flag && !flag4 && flag7)
        {
            this->Tile(x, y, this->tiles[2][0]);
            return;
        }
        if (!flag3 && !flag2 && flag6)
        {
            this->Tile(x, y, this->tiles[0][2]);
            return;
        }
        if (!flag3 && !flag && flag5)
        {
            this->Tile(x, y, this->tiles[2][2]);
            return;
        }
        if (flag2 && flag4)
        {
            this->Tile(x, y, this->tiles[3][0]);
            return;
        }
        if (flag && flag4)
        {
            this->Tile(x, y, this->tiles[4][0]);
            return;
        }
        if (flag2 && flag3)
        {
            this->Tile(x, y, this->tiles[3][2]);
            return;
        }
        if (flag && flag3)
        {
            this->Tile(x, y, this->tiles[4][2]);
            return;
        }
        if (flag4)
        {
            this->Tile(x, y, this->tiles[1][0]);
            return;
        }
        if (flag2)
        {
            this->Tile(x, y, this->tiles[0][1]);
            return;
        }
        if (flag)
        {
            this->Tile(x, y, this->tiles[2][1]);
            return;
        }
        if (flag3)
        {
            this->Tile(x, y, this->tiles[1][2]);
        }
    }
}

void PlaybackBillboard::Tile(int32_t x, int32_t y, System::SharedPtr<Monocle::MTexture> tile)
{
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<Image>(tile); tmp_0->Position = Microsoft::Xna::Framework::Vector2((float)x, (float)y) * 8.f; return tmp_0; }());
}

bool PlaybackBillboard::Empty(int32_t x, int32_t y)
{
    return !Monocle::Entity::get_Scene()->CollideCheck<System::SharedPtr<PlaybackBillboard> >(Microsoft::Xna::Framework::Rectangle((int32_t)Monocle::Entity::get_X() + x * 8, (int32_t)Monocle::Entity::get_Y() + y * 8, 8, 8));
}

void PlaybackBillboard::Update()
{
    Monocle::Entity::Update();
    if (Monocle::Entity::get_Scene()->OnInterval(0.1f))
    {
        this->Seed += 1U;
    }
}

void PlaybackBillboard::RenderBloom()
{
    Draw::Rect(Monocle::Entity::get_Collider(), Microsoft::Xna::Framework::Color::get_White() * 0.4f);
}

void PlaybackBillboard::Render()
{
    Monocle::Entity::Render();
    uint32_t seed = this->Seed;
    Draw::Rect(Monocle::Entity::get_Collider(), PlaybackBillboard::BackgroundColor);
    PlaybackBillboard::DrawNoise(Monocle::Entity::get_Collider()->get_Bounds(), System::Ref(seed), Microsoft::Xna::Framework::Color::get_White() * 0.1f);
}

void PlaybackBillboard::DrawNoise(Microsoft::Xna::Framework::Rectangle bounds, uint32_t& seed, Microsoft::Xna::Framework::Color color)
{
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"util/noise");
    Microsoft::Xna::Framework::Vector2 vector(PlaybackBillboard::PseudoRandRange(System::Ref(seed), 0.f, (float)(mtexture->get_Width() / 2)), PlaybackBillboard::PseudoRandRange(System::Ref(seed), 0.f, (float)(mtexture->get_Height() / 2)));
    Microsoft::Xna::Framework::Vector2 vector2 = Microsoft::Xna::Framework::Vector2((float)mtexture->get_Width(), (float)mtexture->get_Height()) / 2.f;
    for (float num = 0.f; num < (float)bounds.Width; num += vector2.X)
    {
        float num2 = System::Math::Min((float)bounds.Width - num, vector2.X);
        for (float num3 = 0.f; num3 < (float)bounds.Height; num3 += vector2.Y)
        {
            float num4 = System::Math::Min((float)bounds.Height - num3, vector2.Y);
            int32_t x = (int32_t)((float)mtexture->get_ClipRect().X + vector.X);
            int32_t y = (int32_t)((float)mtexture->get_ClipRect().Y + vector.Y);
            Microsoft::Xna::Framework::Rectangle value(x, y, (int32_t)num2, (int32_t)num4);
            Draw::get_SpriteBatch()->Draw(mtexture->get_Texture()->Texture, Microsoft::Xna::Framework::Vector2((float)bounds.X + num, (float)bounds.Y + num3), System::Nullable<Microsoft::Xna::Framework::Rectangle>(value), color);
        }
    }
}

uint32_t PlaybackBillboard::PseudoRand(uint32_t& seed)
{
    seed ^= static_cast<uint32_t>(seed << 13);
    seed ^= static_cast<uint32_t>(seed >> 17);
    return seed;
}

float PlaybackBillboard::PseudoRandRange(uint32_t& seed, float min, float max)
{
    return min + PlaybackBillboard::PseudoRand(System::Ref(seed)) % 1000U / 1000.f * (max - min);
}

PlaybackBillboard::__StaticConstructor__::__StaticConstructor__()
{
    BackgroundColor = Microsoft::Xna::Framework::Color::Lerp(Microsoft::Xna::Framework::Color::get_DarkSlateBlue(), Microsoft::Xna::Framework::Color::get_Black(), 0.6f);
}

PlaybackBillboard::~PlaybackBillboard()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PlaybackBillboard::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::PlaybackBillboard::tiles", this->tiles);
}
#endif

} // namespace Celeste
