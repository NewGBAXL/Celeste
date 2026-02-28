#include "ResortRoofEnding.h"

#include <system/scope_guard.h>
#include <system/random.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>

#include "PlayerSprite.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Pooler.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "EntityData.h"
#include "Dust.h"
#include "Debris.h"
#include "CS03_Ending.h"
#include "AngryOshiro.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3311625173u, ::Celeste::ResortRoofEnding, ThisTypeBaseTypesInfo);

ResortRoofEnding::ResortRoofEnding(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Solid(data->Position + offset, (float)data->Width, 2.f, true), BeginFalling(false)
    , images(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>())
    , wobbleRoutines(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Coroutine>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->roofCenters = System::MakeArray<System::SharedPtr<Monocle::MTexture>>({GFX::Game->idx_get(u"decals/3-resort/roofCenter"), GFX::Game->idx_get(u"decals/3-resort/roofCenter_b"), GFX::Game->idx_get(u"decals/3-resort/roofCenter_c"), GFX::Game->idx_get(u"decals/3-resort/roofCenter_d")});
    
    this->EnableAssistModeChecks = false;
    System::SharedPtr<Image> image = System::MakeObject<Image>(GFX::Game->idx_get(u"decals/3-resort/roofEdge_d"));
    image->CenterOrigin();
    image->set_X(8.f);
    image->set_Y(4.f);
    Monocle::Entity::Add(image);
    int32_t num = 0;
    while ((float)num < Celeste::Solid::get_Width())
    {
        System::SharedPtr<Image> image2 = System::MakeObject<Image>(Calc::Choose(Calc::Random, this->roofCenters));
        image2->CenterOrigin();
        image2->set_X((float)(num + 8));
        image2->set_Y(4.f);
        Monocle::Entity::Add(image2);
        this->images->Add(image2);
        num += 16;
    }
    System::SharedPtr<Image> image3 = System::MakeObject<Image>(GFX::Game->idx_get(u"decals/3-resort/roofEdge"));
    image3->CenterOrigin();
    image3->set_X((float)(num + 8));
    image3->set_Y(4.f);
    Monocle::Entity::Add(image3);
    this->images->Add(image3);
}

void ResortRoofEnding::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    if (!(System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene()))->Session->GetFlag(u"oshiroEnding"))
    {
        System::SharedPtr<Player> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr)
        {
            Celeste::Solid::get_Scene()->Add(System::MakeObject<CS03_Ending>(System::MakeSharedPtr(this), entity));
        }
    }
}

void ResortRoofEnding::Render()
{
    this->Position += Celeste::Solid::get_Shake();
    Monocle::Entity::Render();
    this->Position -= Celeste::Solid::get_Shake();
}

void ResortRoofEnding::Wobble(System::SharedPtr<AngryOshiro> ghost, bool fall /* = false*/)
{
    
    {
        auto coroutine_enumerator = (this->wobbleRoutines)->GetEnumerator();
        while (coroutine_enumerator->MoveNext())
        {
            auto&& coroutine = coroutine_enumerator->get_Current();
            
            coroutine->RemoveSelf();
        }
    }
    this->wobbleRoutines->Clear();
    System::SharedPtr<Player> entity = Celeste::Solid::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    
    {
        auto image_enumerator = (this->images)->GetEnumerator();
        while (image_enumerator->MoveNext())
        {
            auto&& image = image_enumerator->get_Current();
            
            System::SharedPtr<Coroutine> coroutine2 = System::MakeObject<Coroutine>(this->WobbleImage(image, System::Math::Abs(Celeste::Solid::get_X() + image->get_X() - ghost->get_X()) * 0.001f, entity, fall), true);
            Monocle::Entity::Add(coroutine2);
            this->wobbleRoutines->Add(coroutine2);
        }
    }
}

System::SharedPtr<System::Collections::IEnumerator> ResortRoofEnding::WobbleImage(System::SharedPtr<Monocle::Image> img, float delay, System::SharedPtr<Player> player, bool fall)
{
    float orig = img->get_Y();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return delay;
    
    for (int32_t i = 0; i < 2; i++)
    {
        Celeste::Solid::get_Scene()->Add(Engine::get_Pooler()->Create<System::SharedPtr<Debris> >()->Init(this->Position + img->Position + Microsoft::Xna::Framework::Vector2((float)(-4 + i * 8), (float)Calc::Range(Calc::Random, 0, 8)), u'9', true));
    }
    float amount;
    float p;
    if (fall)
    {
        if (fall)
        {
            while (!this->BeginFalling)
            {
                int32_t num = Calc::Range(Calc::Random, 0, 2);
                img->set_Y(orig + (float)num);
                if (player != nullptr && System::Math::Abs(Celeste::Solid::get_X() + img->get_X() - player->get_X()) < 16.f)
                {
                    player->Sprite->set_Y((float)num);
                }
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return 0.01f;
                
            }
            img->Texture = GFX::Game->idx_get(System::String(u"decals/3-resort/roofCenter_snapped_") + Calc::Choose(Calc::Random, u"a", u"b", u"c"));
            this->Collidable = false;
            amount = Calc::NextFloat(Calc::Random);
            p = -24.f + Calc::NextFloat(Calc::Random, 48.f);
            float speedY = -(80.f + Calc::NextFloat(Calc::Random, 80.f));
            float up = Calc::Angle(Microsoft::Xna::Framework::Vector2(0.f, -1.f));
            float off = Calc::NextFloat(Calc::Random);
            for (float p2 = 0.f; p2 < 4.f; p2 += Engine::get_DeltaTime())
            {
                img->Position += Microsoft::Xna::Framework::Vector2(p, speedY) * Engine::get_DeltaTime();
                img->Rotation += amount * Ease::CubeIn(p2);
                p = Calc::Approach(p, 0.f, Engine::get_DeltaTime() * 200.f);
                speedY += 600.f * Engine::get_DeltaTime();
                if (Celeste::Solid::get_Scene()->OnInterval(0.1f, off))
                {
                    Dust::Burst(this->Position + img->Position, up, 1, nullptr);
                }
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
        }
        player->Sprite->set_Y(0.f);
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    p = 0.f;
    amount = 5.f;
    for (; ; )
    {
        p += Engine::get_DeltaTime() * 16.f;
        amount = Calc::Approach(amount, 1.f, Engine::get_DeltaTime() * 5.f);
        float num2 = (float)System::Math::Sin((double)p) * amount;
        img->set_Y(orig + num2);
        if (player != nullptr && System::Math::Abs(Celeste::Solid::get_X() + img->get_X() - player->get_X()) < 16.f)
        {
            player->Sprite->set_Y(num2);
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
}

ResortRoofEnding::~ResortRoofEnding()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ResortRoofEnding::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::ResortRoofEnding::roofCenters", this->roofCenters);
    result.Add("Celeste::ResortRoofEnding::images", this->images);
    result.Add("Celeste::ResortRoofEnding::wobbleRoutines", this->wobbleRoutines);
}
#endif

} // namespace Celeste
