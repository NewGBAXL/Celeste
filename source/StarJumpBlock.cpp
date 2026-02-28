#include "StarJumpBlock.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "StarJumpController.h"
#include "Platform.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LightOcclude.h"
#include "Level.h"
#include "GFX.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4118571876u, ::Celeste::StarJumpBlock, ThisTypeBaseTypesInfo);

StarJumpBlock::StarJumpBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, bool sinks)
    : Solid(position, width, height, false), sinks(false), startY(0), yLerp(0), sinkTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Celeste::Solid::set_Depth(-10000);
    this->sinks = sinks;
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(1.f));
    this->startY = Celeste::Solid::get_Y();
    this->SurfaceSoundIndex = 32;
}

StarJumpBlock::StarJumpBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : StarJumpBlock(data->Position + offset, (float)data->Width, (float)data->Height, data->Bool(u"sinks", false))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void StarJumpBlock::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    this->level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures = GFX::Game->GetAtlasSubtextures(u"objects/starjumpBlock/leftrailing");
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures2 = GFX::Game->GetAtlasSubtextures(u"objects/starjumpBlock/railing");
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures3 = GFX::Game->GetAtlasSubtextures(u"objects/starjumpBlock/rightrailing");
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures4 = GFX::Game->GetAtlasSubtextures(u"objects/starjumpBlock/edgeH");
    int32_t num = 8;
    while ((float)num < Celeste::Solid::get_Width() - 8.f)
    {
        if (this->Open((float)num, -8.f))
        {
            System::SharedPtr<Image> image = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures4));
            image->CenterOrigin();
            image->Position = Microsoft::Xna::Framework::Vector2((float)(num + 4), 4.f);
            Monocle::Entity::Add(image);
            Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<Image>(atlasSubtextures2->idx_get(this->mod((int32_t)(Celeste::Solid::get_X() + (float)num) / 8, atlasSubtextures2->get_Count()))); tmp_0->Position = Microsoft::Xna::Framework::Vector2((float)num, -8.f); return tmp_0; }());
        }
        if (this->Open((float)num, Celeste::Solid::get_Height()))
        {
            System::SharedPtr<Image> image2 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures4));
            image2->CenterOrigin();
            image2->Scale.Y = -1.f;
            image2->Position = Microsoft::Xna::Framework::Vector2((float)(num + 4), Celeste::Solid::get_Height() - 4.f);
            Monocle::Entity::Add(image2);
        }
        num += 8;
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures5 = GFX::Game->GetAtlasSubtextures(u"objects/starjumpBlock/edgeV");
    int32_t num2 = 8;
    while ((float)num2 < Celeste::Solid::get_Height() - 8.f)
    {
        if (this->Open(-8.f, (float)num2))
        {
            System::SharedPtr<Image> image3 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures5));
            image3->CenterOrigin();
            image3->Scale.X = -1.f;
            image3->Position = Microsoft::Xna::Framework::Vector2(4.f, (float)(num2 + 4));
            Monocle::Entity::Add(image3);
        }
        if (this->Open(Celeste::Solid::get_Width(), (float)num2))
        {
            System::SharedPtr<Image> image4 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures5));
            image4->CenterOrigin();
            image4->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width() - 4.f, (float)(num2 + 4));
            Monocle::Entity::Add(image4);
        }
        num2 += 8;
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> atlasSubtextures6 = GFX::Game->GetAtlasSubtextures(u"objects/starjumpBlock/corner");
    System::SharedPtr<Image> image5;
    if (this->Open(-8.f, 0.f) && this->Open(0.f, -8.f))
    {
        image5 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures6));
        image5->Scale.X = -1.f;
        Monocle::Entity::Add([&]{ auto tmp_1 = System::MakeObject<Image>(atlasSubtextures->idx_get(this->mod((int32_t)Celeste::Solid::get_X() / 8, atlasSubtextures->get_Count()))); tmp_1->Position = Microsoft::Xna::Framework::Vector2(0.f, -8.f); return tmp_1; }());
    }
    else if (this->Open(-8.f, 0.f))
    {
        image5 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures5));
        image5->Scale.X = -1.f;
    }
    else if (this->Open(0.f, -8.f))
    {
        image5 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures4));
        Monocle::Entity::Add([&]{ auto tmp_2 = System::MakeObject<Image>(atlasSubtextures2->idx_get(this->mod((int32_t)Celeste::Solid::get_X() / 8, atlasSubtextures2->get_Count()))); tmp_2->Position = Microsoft::Xna::Framework::Vector2(0.f, -8.f); return tmp_2; }());
    }
    image5->CenterOrigin();
    image5->Position = Microsoft::Xna::Framework::Vector2(4.f, 4.f);
    Monocle::Entity::Add(image5);
    System::SharedPtr<Image> image6;
    if (this->Open(Celeste::Solid::get_Width(), 0.f) && this->Open(Celeste::Solid::get_Width() - 8.f, -8.f))
    {
        image6 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures6));
        Monocle::Entity::Add([&]{ auto tmp_3 = System::MakeObject<Image>(atlasSubtextures3->idx_get(this->mod((int32_t)(Celeste::Solid::get_X() + Celeste::Solid::get_Width()) / 8 - 1, atlasSubtextures3->get_Count()))); tmp_3->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width() - 8.f, -8.f); return tmp_3; }());
    }
    else if (this->Open(Celeste::Solid::get_Width(), 0.f))
    {
        image6 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures5));
    }
    else if (this->Open(Celeste::Solid::get_Width() - 8.f, -8.f))
    {
        image6 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures4));
        Monocle::Entity::Add([&]{ auto tmp_4 = System::MakeObject<Image>(atlasSubtextures2->idx_get(this->mod((int32_t)(Celeste::Solid::get_X() + Celeste::Solid::get_Width()) / 8 - 1, atlasSubtextures2->get_Count()))); tmp_4->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width() - 8.f, -8.f); return tmp_4; }());
    }
    image6->CenterOrigin();
    image6->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width() - 4.f, 4.f);
    Monocle::Entity::Add(image6);
    System::SharedPtr<Image> image7;
    if (this->Open(-8.f, Celeste::Solid::get_Height() - 8.f) && this->Open(0.f, Celeste::Solid::get_Height()))
    {
        image7 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures6));
        image7->Scale.X = -1.f;
    }
    else if (this->Open(-8.f, Celeste::Solid::get_Height() - 8.f))
    {
        image7 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures5));
        image7->Scale.X = -1.f;
    }
    else if (this->Open(0.f, Celeste::Solid::get_Height()))
    {
        image7 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures4));
    }
    image7->Scale.Y = -1.f;
    image7->CenterOrigin();
    image7->Position = Microsoft::Xna::Framework::Vector2(4.f, Celeste::Solid::get_Height() - 4.f);
    Monocle::Entity::Add(image7);
    System::SharedPtr<Image> image8;
    if (this->Open(Celeste::Solid::get_Width(), Celeste::Solid::get_Height() - 8.f) && this->Open(Celeste::Solid::get_Width() - 8.f, Celeste::Solid::get_Height()))
    {
        image8 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures6));
    }
    else if (this->Open(Celeste::Solid::get_Width(), Celeste::Solid::get_Height() - 8.f))
    {
        image8 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures5));
    }
    else if (this->Open(Celeste::Solid::get_Width() - 8.f, Celeste::Solid::get_Height()))
    {
        image8 = System::MakeObject<Image>(Calc::Choose(Calc::Random, atlasSubtextures4));
    }
    image8->Scale.Y = -1.f;
    image8->CenterOrigin();
    image8->Position = Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Width() - 4.f, Celeste::Solid::get_Height() - 4.f);
    Monocle::Entity::Add(image8);
}

int32_t StarJumpBlock::mod(int32_t x, int32_t m)
{
    return (x % m + m) % m;
}

bool StarJumpBlock::Open(float x, float y)
{
    return !Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<StarJumpBlock> >(Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + x + 4.f, Celeste::Solid::get_Y() + y + 4.f));
}

void StarJumpBlock::Update()
{
    Celeste::Solid::Update();
    if (this->sinks)
    {
        if (Celeste::Solid::HasPlayerRider())
        {
            this->sinkTimer = 0.1f;
        }
        else if (this->sinkTimer > 0.f)
        {
            this->sinkTimer -= Engine::get_DeltaTime();
        }
        if (this->sinkTimer > 0.f)
        {
            this->yLerp = Calc::Approach(this->yLerp, 1.f, 1.f * Engine::get_DeltaTime());
        }
        else
        {
            this->yLerp = Calc::Approach(this->yLerp, 0.f, 1.f * Engine::get_DeltaTime());
        }
        float y = Microsoft::Xna::Framework::MathHelper::Lerp(this->startY, this->startY + 12.f, Ease::SineInOut(this->yLerp));
        Celeste::Platform::MoveToY(y);
    }
}

void StarJumpBlock::Render()
{
    System::SharedPtr<StarJumpController> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<StarJumpController> >();
    if (entity != nullptr)
    {
        Microsoft::Xna::Framework::Vector2 vector = Calc::Floor(this->level->Camera->Position);
        System::SharedPtr<VirtualRenderTarget> blockFill = entity->BlockFill;
        Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(blockFill)), this->Position, System::Nullable<Microsoft::Xna::Framework::Rectangle>(Microsoft::Xna::Framework::Rectangle((int32_t)(Celeste::Solid::get_X() - vector.X), (int32_t)(Celeste::Solid::get_Y() - vector.Y), (int32_t)Celeste::Solid::get_Width(), (int32_t)Celeste::Solid::get_Height())), Microsoft::Xna::Framework::Color::get_White());
    }
    Monocle::Entity::Render();
}

StarJumpBlock::~StarJumpBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void StarJumpBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::StarJumpBlock::level", this->level);
}
#endif

} // namespace Celeste
