#include "CrumblePlatform.h"

#include <system/math.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/ienumerator.h>
#include <functional>

#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Monocle/ShakerList.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LightOcclude.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Audio.h"
#include "AreaData.h"
#include "Actor.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(416560222u, ::Celeste::CrumblePlatform, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> CrumblePlatform::P_Crumble;

CrumblePlatform::CrumblePlatform(Microsoft::Xna::Framework::Vector2 position, float width)
    : Solid(position, width, 8.f, false)
{
    this->EnableAssistModeChecks = false;
}

CrumblePlatform::CrumblePlatform(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : CrumblePlatform(data->Position + offset, (float)data->Width)
{
}

void CrumblePlatform::_anonymous_method_0(System::SharedPtr<CrumblePlatform> self, System::ArrayPtr<Microsoft::Xna::Framework::Vector2> v)
{
    for (int32_t i = 0; i < this->images->get_Count(); i++)
    {
        this->images->idx_get(i)->Position = Microsoft::Xna::Framework::Vector2((float)(4 + i * 8), 4.f) + v[i];
    }
}

void CrumblePlatform::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(u"objects/crumbleBlock/outline");
    this->outline = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>();
    if (Celeste::Solid::get_Width() <= 8.f)
    {
        System::SharedPtr<Image> image = System::MakeObject<Image>(mtexture->GetSubtexture(24, 0, 8, 8, nullptr));
        image->Color = Microsoft::Xna::Framework::Color::get_White() * 0.f;
        Monocle::Entity::Add(image);
        this->outline->Add(image);
    }
    else
    {
        int32_t num = 0;
        while ((float)num < Celeste::Solid::get_Width())
        {
            int32_t num2;
            if (num == 0)
            {
                num2 = 0;
            }
            else if (num > 0 && (float)num < Celeste::Solid::get_Width() - 8.f)
            {
                num2 = 1;
            }
            else
            {
                num2 = 2;
            }
            System::SharedPtr<Image> image2 = System::MakeObject<Image>(mtexture->GetSubtexture(num2 * 8, 0, 8, 8, nullptr));
            image2->Position = Microsoft::Xna::Framework::Vector2((float)num, 0.f);
            image2->Color = Microsoft::Xna::Framework::Color::get_White() * 0.f;
            Monocle::Entity::Add(image2);
            this->outline->Add(image2);
            num += 8;
        }
    }
    Monocle::Entity::Add(this->outlineFader = System::MakeObject<Coroutine>(true));
    this->outlineFader->RemoveOnComplete = false;
    this->images = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Image>>>();
    this->falls = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Coroutine>>>();
    this->fallOrder = System::MakeObject<System::Collections::Generic::List<int32_t>>();
    System::SharedPtr<MTexture> mtexture2 = GFX::Game->idx_get(System::String(u"objects/crumbleBlock/") + AreaData::Get(scene)->CrumbleBlock);
    int32_t num3 = 0;
    while ((float)num3 < Celeste::Solid::get_Width())
    {
        int32_t num4 = (int32_t)((System::Math::Abs(Celeste::Solid::get_X()) + (float)num3) / 8.f) % 4;
        System::SharedPtr<Image> image3 = System::MakeObject<Image>(mtexture2->GetSubtexture(num4 * 8, 0, 8, 8, nullptr));
        image3->Position = Microsoft::Xna::Framework::Vector2((float)(4 + num3), 4.f);
        image3->CenterOrigin();
        Monocle::Entity::Add(image3);
        this->images->Add(image3);
        System::SharedPtr<Coroutine> coroutine = System::MakeObject<Coroutine>(true);
        coroutine->RemoveOnComplete = false;
        this->falls->Add(coroutine);
        Monocle::Entity::Add(coroutine);
        this->fallOrder->Add(num3 / 8);
        num3 += 8;
    }
    Calc::Shuffle<int32_t>(this->fallOrder);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Sequence(), true));
    Monocle::Entity::Add(this->shaker = System::MakeObject<ShakerList>(this->images->get_Count(), false, static_cast<System::Action<System::ArrayPtr<Microsoft::Xna::Framework::Vector2>>>(std::bind(&CrumblePlatform::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1))));
    Monocle::Entity::Add(this->occluder = System::MakeObject<LightOcclude>(0.2f));
}

System::SharedPtr<System::Collections::IEnumerator> CrumblePlatform::Sequence()
{
    for (; ; )
    {
        IL_39:
        bool onTop = false;
        while (Celeste::Solid::GetPlayerOnTop() == nullptr)
        {
            if (Celeste::Solid::GetPlayerClimbing() != nullptr)
            {
                onTop = false;
                Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
                IL_89:
                Audio::Play(u"event:/game/general/platform_disintegrate", Celeste::Solid::get_Center());
                this->shaker->ShakeFor(onTop ? 0.6f : 1.f, false);
                
                {
                    auto image_enumerator = (this->images)->GetEnumerator();
                    while (image_enumerator->MoveNext())
                    {
                        auto&& image = image_enumerator->get_Current();
                        
                        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(CrumblePlatform::P_Crumble, 2, this->Position + image->Position + Microsoft::Xna::Framework::Vector2(0.f, 2.f), Microsoft::Xna::Framework::Vector2::get_One() * 3.f);
                    }
                }
                int32_t num;
                for (int32_t i = 0; i < (onTop ? 1 : 3); i = num + 1)
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return 0.2f;
                    
                    
                    {
                        auto image2_enumerator = (this->images)->GetEnumerator();
                        while (image2_enumerator->MoveNext())
                        {
                            auto&& image2 = image2_enumerator->get_Current();
                            
                            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(CrumblePlatform::P_Crumble, 2, this->Position + image2->Position + Microsoft::Xna::Framework::Vector2(0.f, 2.f), Microsoft::Xna::Framework::Vector2::get_One() * 3.f);
                        }
                    }
                    num = i;
                }
                float timer = 0.4f;
                if (onTop)
                {
                    while (timer > 0.f)
                    {
                        if (Celeste::Solid::GetPlayerOnTop() == nullptr)
                        {
                            break;
                        }
                        // CSPORTCPP: Unsupported statement type YieldReturnStatement
                        //yield return null;
                        
                        timer -= Engine::get_DeltaTime();
                    }
                }
                else
                {
                    while (timer > 0.f)
                    {
                        // CSPORTCPP: Unsupported statement type YieldReturnStatement
                        //yield return null;
                        
                        timer -= Engine::get_DeltaTime();
                    }
                }
                this->outlineFader->Replace(this->OutlineFade(1.f));
                this->occluder->Visible = false;
                this->Collidable = false;
                float num2 = 0.05f;
                for (int32_t j = 0; j < 4; j++)
                {
                    for (int32_t k = 0; k < this->images->get_Count(); k++)
                    {
                        if (k % 4 - j == 0)
                        {
                            this->falls->idx_get(k)->Replace(this->TileOut(this->images->idx_get(this->fallOrder->idx_get(k)), num2 * (float)j));
                        }
                    }
                }
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return 2f;
                
                while (Monocle::Entity::CollideCheck<System::SharedPtr<Actor> >() || Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >())
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return null;
                    
                }
                this->outlineFader->Replace(this->OutlineFade(0.f));
                this->occluder->Visible = true;
                this->Collidable = true;
                for (int32_t l = 0; l < 4; l++)
                {
                    for (int32_t m = 0; m < this->images->get_Count(); m++)
                    {
                        if (m % 4 - l == 0)
                        {
                            this->falls->idx_get(m)->Replace(this->TileIn(m, this->images->idx_get(this->fallOrder->idx_get(m)), 0.05f * (float)l));
                        }
                    }
                }
                goto IL_39;
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
        }
        onTop = true;
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
        goto IL_89;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CrumblePlatform::OutlineFade(float to)
{
    float from = 1.f - to;
    for (float t = 0.f; t < 1.f; t += Engine::get_DeltaTime() * 2.f)
    {
        Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White() * (from + (to - from) * Ease::CubeInOut(t));
        
        {
            auto image_enumerator = (this->outline)->GetEnumerator();
            while (image_enumerator->MoveNext())
            {
                auto&& image = image_enumerator->get_Current();
                
                image->Color = color;
            }
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CrumblePlatform::TileOut(System::SharedPtr<Monocle::Image> img, float delay)
{
    img->Color = Microsoft::Xna::Framework::Color::get_Gray();
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return delay;
    
    float distance = (System::Math::Modulus(img->get_X() * 7.f,3.f) + 1.f) * 12.f;
    Microsoft::Xna::Framework::Vector2 from = img->Position;
    for (float time = 0.f; time < 1.f; time += Engine::get_DeltaTime() / 0.4f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        img->Position = from + Microsoft::Xna::Framework::Vector2::get_UnitY() * Ease::CubeIn(time) * distance;
        img->Color = Microsoft::Xna::Framework::Color::get_Gray() * (1.f - time);
        img->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f - time * 0.5f);
    }
    img->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> CrumblePlatform::TileIn(int32_t index, System::SharedPtr<Monocle::Image> img, float delay)
{
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return delay;
    
    Audio::Play(u"event:/game/general/platform_return", Celeste::Solid::get_Center());
    img->Visible = true;
    img->Color = Microsoft::Xna::Framework::Color::get_White();
    img->Position = Microsoft::Xna::Framework::Vector2((float)(index * 8 + 4), 4.f);
    for (float time = 0.f; time < 1.f; time += Engine::get_DeltaTime() / 0.25f)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
        img->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + Ease::BounceOut(1.f - time) * 0.2f);
    }
    img->Scale = Microsoft::Xna::Framework::Vector2::get_One();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

CrumblePlatform::~CrumblePlatform()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CrumblePlatform::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::CrumblePlatform::images", this->images);
    result.Add("Celeste::CrumblePlatform::outline", this->outline);
    result.Add("Celeste::CrumblePlatform::falls", this->falls);
    result.Add("Celeste::CrumblePlatform::fallOrder", this->fallOrder);
    result.Add("Celeste::CrumblePlatform::shaker", this->shaker);
    result.Add("Celeste::CrumblePlatform::occluder", this->occluder);
    result.Add("Celeste::CrumblePlatform::outlineFader", this->outlineFader);
}
#endif

} // namespace Celeste
