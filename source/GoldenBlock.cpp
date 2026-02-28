#include "GoldenBlock.h"

#include <system/scope_guard.h>
#include <system/multi_array.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <system/action.h>

#include "Strawberry.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/EntityList.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Collider.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "MirrorSurface.h"
#include "LightOcclude.h"
#include "Level.h"
#include "Leader.h"
#include "GFX.h"
#include "Follower.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3592479515u, ::Celeste::GoldenBlock, ThisTypeBaseTypesInfo);

GoldenBlock::GoldenBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height)
    : Solid(position, width, height, false), startY(0), yLerp(0), sinkTimer(0), renderLerp(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->startY = Celeste::Solid::get_Y();
    this->berry = System::MakeObject<Image>(GFX::Game->idx_get(u"collectables/goldberry/idle00"));
    this->berry->CenterOrigin();
    this->berry->Position = Microsoft::Xna::Framework::Vector2(width / 2.f, height / 2.f);
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"objects/goldblock");
    this->nineSlice = System::MakeArray<std::vector<System::SharedPtr<MTexture>>>(3);
    RESIZE_MARRAY(i1, this->nineSlice->data(), 3)
    RESIZE_MARRAY_END()
    
    for (int32_t i = 0; i < 3; i++)
    {
        for (int32_t j = 0; j < 3; j++)
        {
            this->nineSlice[i][j] = mtexture->GetSubtexture(Microsoft::Xna::Framework::Rectangle(i * 8, j * 8, 8, 8));
        }
    }
    Celeste::Solid::set_Depth(-10000);
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(1.f));
    Monocle::Entity::Add(System::MakeObject<MirrorSurface>(static_cast<System::Action<>>(nullptr)));
    this->SurfaceSoundIndex = 32;
}

GoldenBlock::GoldenBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : GoldenBlock(data->Position + offset, (float)data->Width, (float)data->Height)
{
}

void GoldenBlock::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    this->Visible = false;
    this->Collidable = false;
    this->renderLerp = 1.f;
    bool flag = false;
    
    {
        auto strawberry_enumerator = (scene->get_Entities()->FindAll<System::SharedPtr<Strawberry> >())->GetEnumerator();
        while (strawberry_enumerator->MoveNext())
        {
            auto&& strawberry = strawberry_enumerator->get_Current();
            
            if (strawberry->get_Golden() && strawberry->Follower->Leader != nullptr)
            {
                flag = true;
                break;
            }
        }
    }
    if (!flag)
    {
        Monocle::Entity::RemoveSelf();
    }
}

void GoldenBlock::Update()
{
    Celeste::Solid::Update();
    if (!this->Visible)
    {
        System::SharedPtr<Player> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && entity->get_X() > Celeste::Solid::get_X() - 80.f)
        {
            this->Visible = true;
            this->Collidable = true;
            this->renderLerp = 1.f;
        }
    }
    if (this->Visible)
    {
        this->renderLerp = Calc::Approach(this->renderLerp, 0.f, Engine::get_DeltaTime() * 3.f);
    }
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

void GoldenBlock::DrawBlock(Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Color color)
{
    float num = Celeste::Solid::get_Collider()->get_Width() / 8.f - 1.f;
    float num2 = Celeste::Solid::get_Collider()->get_Height() / 8.f - 1.f;
    int32_t num3 = 0;
    while ((float)num3 <= num)
    {
        int32_t num4 = 0;
        while ((float)num4 <= num2)
        {
            int32_t num5 = ((float)num3 < num) ? System::Math::Min(num3, 1) : 2;
            int32_t num6 = ((float)num4 < num2) ? System::Math::Min(num4, 1) : 2;
            this->nineSlice[num5][num6]->Draw(this->Position + offset + Celeste::Solid::get_Shake() + Microsoft::Xna::Framework::Vector2((float)(num3 * 8), (float)(num4 * 8)), Microsoft::Xna::Framework::Vector2::get_Zero(), color);
            num4++;
        }
        num3++;
    }
}

void GoldenBlock::Render()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene());
    Microsoft::Xna::Framework::Vector2 value(0.f, ((float)level->get_Bounds().get_Bottom() - this->startY + 32.f) * Ease::CubeIn(this->renderLerp));
    Microsoft::Xna::Framework::Vector2 position = this->Position;
    this->Position += value;
    this->DrawBlock(Microsoft::Xna::Framework::Vector2(-1.f, 0.f), Microsoft::Xna::Framework::Color::get_Black());
    this->DrawBlock(Microsoft::Xna::Framework::Vector2(1.f, 0.f), Microsoft::Xna::Framework::Color::get_Black());
    this->DrawBlock(Microsoft::Xna::Framework::Vector2(0.f, -1.f), Microsoft::Xna::Framework::Color::get_Black());
    this->DrawBlock(Microsoft::Xna::Framework::Vector2(0.f, 1.f), Microsoft::Xna::Framework::Color::get_Black());
    this->DrawBlock(Microsoft::Xna::Framework::Vector2::get_Zero(), Microsoft::Xna::Framework::Color::get_White());
    this->berry->Color = Microsoft::Xna::Framework::Color::get_White();
    this->berry->set_RenderPosition(Celeste::Solid::get_Center());
    this->berry->Render();
    this->Position = position;
}

GoldenBlock::~GoldenBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void GoldenBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::GoldenBlock::nineSlice", this->nineSlice);
    result.Add("Celeste::GoldenBlock::berry", this->berry);
}
#endif

} // namespace Celeste
