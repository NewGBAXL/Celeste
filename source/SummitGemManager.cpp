#include "SummitGemManager.h"

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>

#include "SummitGem.h"
#include "SaveData.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Monocle/Tracker.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/GraphicsComponent.h"
#include "Monocle/EntityList.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "Input.h"
#include "HeartGem.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "BloomPoint.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3087616635u, ::Celeste::SummitGemManager::Gem, ThisTypeBaseTypesInfo);

SummitGemManager::Gem::Gem(int32_t index, Microsoft::Xna::Framework::Vector2 position) : Entity(position)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-10010);
    Monocle::Entity::Add(this->Bg = System::MakeObject<Image>(GFX::Game->idx_get(System::String(u"collectables/summitgems/") + index + u"/bg")));
    Monocle::Entity::Add(this->Sprite = System::MakeObject<Monocle::Sprite>(GFX::Game, System::String(u"collectables/summitgems/") + index + u"/gem"));
    Monocle::Entity::Add(this->Bloom = System::MakeObject<BloomPoint>(0.f, 20.f));
    this->Sprite->AddLoop(u"idle", u"", 0.05f, System::MakeArray<int32_t>(1, 0));
    this->Sprite->Add(u"spin", u"", 0.05f, u"idle");
    this->Sprite->Play(u"idle", false, false);
    this->Sprite->CenterOrigin();
    this->Bg->CenterOrigin();
}

void SummitGemManager::Gem::Update()
{
    this->Bloom->Position = this->Sprite->Position;
    Monocle::Entity::Update();
}

void SummitGemManager::Gem::Render()
{
    Microsoft::Xna::Framework::Vector2 position = this->Sprite->Position;
    this->Sprite->Position += this->Shake;
    Monocle::Entity::Render();
    this->Sprite->Position = position;
}

SummitGemManager::Gem::~Gem()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SummitGemManager::Gem::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SummitGemManager::Gem::Shake", this->Shake);
    result.Add("Celeste::SummitGemManager::Gem::Sprite", this->Sprite);
    result.Add("Celeste::SummitGemManager::Gem::Bg", this->Bg);
    result.Add("Celeste::SummitGemManager::Gem::Bloom", this->Bloom);
}
#endif


RTTI_INFO_IMPL_HASH(1940522516u, ::Celeste::SummitGemManager, ThisTypeBaseTypesInfo);

SummitGemManager::SummitGemManager(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset)
    , gems(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<SummitGemManager::Gem>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-10010);
    int32_t num = 0;
    
    {
        for (Microsoft::Xna::Framework::Vector2 position : data->NodesOffset(offset))
        {
            System::SharedPtr<SummitGemManager::Gem> item = System::MakeObject<SummitGemManager::Gem>(num, position);
            this->gems->Add(item);
            num++;
        }
        
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(), true));
}

void SummitGemManager::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    
    {
        auto entity_enumerator = (this->gems)->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            scene->Add(entity);
        }
    }
    Monocle::Entity::Awake(scene);
}

System::SharedPtr<System::Collections::IEnumerator> SummitGemManager::Routine()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    if (level->Session->HeartGem)
    {
        
        {
            auto gem2_enumerator = (this->gems)->GetEnumerator();
            while (gem2_enumerator->MoveNext())
            {
                auto&& gem2 = gem2_enumerator->get_Current();
                
                gem2->Sprite->RemoveSelf();
            }
        }
        this->gems->Clear();
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    for (; ; )
    {
        System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (entity != nullptr && (entity->Position - this->Position).Length() < 64.f)
        {
            break;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    bool alreadyHasHeart = level->Session->OldStats->Modes->idx_get(0)->HeartGem;
    int32_t broken = 0;
    int32_t index = 0;
    
    {
        auto gem_enumerator = (this->gems)->GetEnumerator();
        while (gem_enumerator->MoveNext())
        {
            auto&& gem = gem_enumerator->get_Current();
            
            bool flag = level->Session->SummitGems->idx_get(index);
            if (!alreadyHasHeart)
            {
                flag |= (SaveData::Instance->SummitGems != nullptr && SaveData::Instance->SummitGems[index]);
            }
            int32_t num;
            if (flag)
            {
                if (index == 0)
                {
                    Audio::Play(u"event:/game/07_summit/gem_unlock_1", gem->Position);
                }
                else if (index == 1)
                {
                    Audio::Play(u"event:/game/07_summit/gem_unlock_2", gem->Position);
                }
                else if (index == 2)
                {
                    Audio::Play(u"event:/game/07_summit/gem_unlock_3", gem->Position);
                }
                else if (index == 3)
                {
                    Audio::Play(u"event:/game/07_summit/gem_unlock_4", gem->Position);
                }
                else if (index == 4)
                {
                    Audio::Play(u"event:/game/07_summit/gem_unlock_5", gem->Position);
                }
                else if (index == 5)
                {
                    Audio::Play(u"event:/game/07_summit/gem_unlock_6", gem->Position);
                }
                gem->Sprite->Play(u"spin", false, false);
                while (gem->Sprite->get_CurrentAnimationID() == u"spin")
                {
                    gem->Bloom->Alpha = Calc::Approach(gem->Bloom->Alpha, 1.f, Engine::get_DeltaTime() * 3.f);
                    if (gem->Bloom->Alpha > 0.5f)
                    {
                        gem->Shake = Calc::ShakeVector(Calc::Random);
                    }
                    System::setter_sub_wrap(gem->Sprite.GetPointer(), &GraphicsComponent::get_Y, &GraphicsComponent::set_Y, Engine::get_DeltaTime() * 8.f);
                    gem->Sprite->Scale = Microsoft::Xna::Framework::Vector2::get_One() * (1.f + gem->Bloom->Alpha * 0.1f);
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return null;
                    
                }
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return 0.2f;
                
                level->Shake(0.3f);
                Input::Rumble(Celeste::RumbleStrength::Light, Celeste::RumbleLength::Short);
                for (int32_t i = 0; i < 20; i++)
                {
                    level->ParticlesFG->Emit(SummitGem::P_Shatter, gem->Position + Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, -8, 8), (float)Calc::Range(Calc::Random, -8, 8)), SummitGem::GemColors[index], Calc::NextFloat(Calc::Random, 6.2831855f));
                }
                num = broken;
                broken = num + 1;
                gem->Bloom->RemoveSelf();
                gem->Sprite->RemoveSelf();
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return 0.25f;
                
            }
            num = index;
            index = num + 1;
            gem.reset();
        }
    }
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<SummitGemManager::Gem>>::Enumerator> enumerator2 = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<SummitGemManager::Gem>>::Enumerator>>();
    if (broken >= 6)
    {
        System::SharedPtr<HeartGem> heart = Monocle::Entity::get_Scene()->get_Entities()->FindFirst<System::SharedPtr<HeartGem> >();
        if (heart != nullptr)
        {
            Audio::Play(u"event:/game/07_summit/gem_unlock_complete", heart->Position);
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.1f;
            
            Microsoft::Xna::Framework::Vector2 from = heart->Position;
            float p = 0.f;
            while (p < 1.f && heart->get_Scene() != nullptr)
            {
                heart->Position = Microsoft::Xna::Framework::Vector2::Lerp(from, this->Position + Microsoft::Xna::Framework::Vector2(0.f, -16.f), Ease::CubeOut(p));
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
                p += Engine::get_DeltaTime();
            }
            from = System::Default<Microsoft::Xna::Framework::Vector2>();
        }
        heart.reset();
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

SummitGemManager::~SummitGemManager()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SummitGemManager::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SummitGemManager::gems", this->gems);
}
#endif

} // namespace Celeste
