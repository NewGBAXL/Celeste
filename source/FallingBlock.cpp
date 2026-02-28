#include "FallingBlock.h"

#include <system/string.h>
#include <system/scope_guard.h>
#include <system/random.h>
#include <system/collections/ienumerator_ng.h>
#include <system/collections/dictionary.h>
#include <system/action.h>

#include "TileInterceptor.h"
#include "SurfaceIndex.h"
#include "SolidTiles.h"
#include "RumbleStrength.h"
#include "RumbleLength.h"
#include "Player.h"
#include "Platform.h"
#include "Monocle/TileGrid.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Coroutine.h"
#include "Monocle/Calc.h"
#include "LightOcclude.h"
#include "Level.h"
#include "Input.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "Autotiler.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2596243727u, ::Celeste::FallingBlock, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> FallingBlock::P_FallDustA;
System::SharedPtr<Monocle::ParticleType> FallingBlock::P_FallDustB;
System::SharedPtr<Monocle::ParticleType> FallingBlock::P_LandDust;

bool FallingBlock::get_HasStartedFalling()
{
    return pr_HasStartedFalling;
}

void FallingBlock::set_HasStartedFalling(bool value)
{
    pr_HasStartedFalling = value;
}

FallingBlock::FallingBlock(Microsoft::Xna::Framework::Vector2 position, char16_t tile, int32_t width, int32_t height, bool finalBoss, bool behind, bool climbFall)
    : Solid(position, (float)width, (float)height, false), pr_HasStartedFalling(false), Triggered(false), FallDelay(0)
    , TileType(0), finalBoss(false), climbFall(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->finalBoss = finalBoss;
    this->climbFall = climbFall;
    int32_t newSeed = Calc::Random->Next();
    Calc::PushRandom(newSeed);
    Monocle::Entity::Add(this->tiles = GFX::FGAutotiler->GenerateBox(tile, width / 8, height / 8).TileGrid);
    Calc::PopRandom();
    if (finalBoss)
    {
        Calc::PushRandom(newSeed);
        Monocle::Entity::Add(this->highlight = GFX::FGAutotiler->GenerateBox(u'G', width / 8, height / 8).TileGrid);
        Calc::PopRandom();
        this->highlight->Alpha = 0.f;
    }
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Sequence(), true));
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(1.f));
    Monocle::Entity::Add(System::MakeObject<TileInterceptor>(this->tiles, false));
    this->TileType = tile;
    this->SurfaceSoundIndex = SurfaceIndex::TileToIndex->idx_get(tile);
    if (behind)
    {
        Celeste::Solid::set_Depth(5000);
    }
}

FallingBlock::FallingBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : FallingBlock(data->Position + offset, data->Char(u"tiletype", u'3'), data->Width, data->Height, false, data->Bool(u"behind", false), data->Bool(u"climbFall", true))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

System::SharedPtr<FallingBlock> FallingBlock::CreateFinalBossBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
{
    return System::MakeObject<FallingBlock>(data->Position + offset, u'g', data->Width, data->Height, true, false, false);
}

void FallingBlock::OnShake(Microsoft::Xna::Framework::Vector2 amount)
{
    Celeste::Platform::OnShake(amount);
    this->tiles->Position += amount;
    if (this->highlight != nullptr)
    {
        this->highlight->Position += amount;
    }
}

void FallingBlock::OnStaticMoverTrigger(System::SharedPtr<StaticMover> sm)
{
    if (!this->finalBoss)
    {
        this->Triggered = true;
    }
}

bool FallingBlock::PlayerFallCheck()
{
    if (this->climbFall)
    {
        return Celeste::Solid::HasPlayerRider();
    }
    return Celeste::Solid::HasPlayerOnTop();
}

bool FallingBlock::PlayerWaitCheck()
{
    return this->Triggered || this->PlayerFallCheck() || (this->climbFall && (Monocle::Entity::CollideCheck<System::SharedPtr<Player> >(this->Position - Microsoft::Xna::Framework::Vector2::get_UnitX()) || Monocle::Entity::CollideCheck<System::SharedPtr<Player> >(this->Position + Microsoft::Xna::Framework::Vector2::get_UnitX())));
}

System::SharedPtr<System::Collections::IEnumerator> FallingBlock::Sequence()
{
    while (!this->Triggered && (this->finalBoss || !this->PlayerFallCheck()))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    while (this->FallDelay > 0.f)
    {
        this->FallDelay -= Engine::get_DeltaTime();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->set_HasStartedFalling(true);
    System::SharedPtr<Level> level;
    for (; ; )
    {
        this->ShakeSfx();
        Celeste::Platform::StartShaking(0.f);
        Input::Rumble(Celeste::RumbleStrength::Medium, Celeste::RumbleLength::Medium);
        if (this->finalBoss)
        {
            Monocle::Entity::Add(System::MakeObject<Coroutine>(this->HighlightFade(1.f), true));
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
        float timer = 0.4f;
        if (this->finalBoss)
        {
            timer = 0.2f;
        }
        while (timer > 0.f && this->PlayerWaitCheck())
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
            timer -= Engine::get_DeltaTime();
        }
        Celeste::Platform::StopShaking();
        int32_t num = 2;
        while ((float)num < Celeste::Solid::get_Width())
        {
            if (Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Celeste::Solid::get_TopLeft() + Microsoft::Xna::Framework::Vector2((float)num, -2.f)))
            {
                Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(FallingBlock::P_FallDustA, 2, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)num, Celeste::Solid::get_Y()), Microsoft::Xna::Framework::Vector2::get_One() * 4.f, 1.5707964f);
            }
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(FallingBlock::P_FallDustB, 2, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)num, Celeste::Solid::get_Y()), Microsoft::Xna::Framework::Vector2::get_One() * 4.f);
            num += 4;
        }
        float speed = 0.f;
        float maxSpeed = this->finalBoss ? 130.f : 160.f;
        for (; ; )
        {
            level = Monocle::Entity::SceneAs<System::SharedPtr<Level> >();
            speed = Calc::Approach(speed, maxSpeed, 500.f * Engine::get_DeltaTime());
            if (Celeste::Platform::MoveVCollideSolids(speed * Engine::get_DeltaTime(), true, static_cast<System::Action<Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Vector2, System::SharedPtr<Platform>>>(nullptr)))
            {
                break;
            }
            if (Celeste::Solid::get_Top() > (float)(level->get_Bounds().get_Bottom() + 16) || (Celeste::Solid::get_Top() > (float)(level->get_Bounds().get_Bottom() - 1) && Monocle::Entity::CollideCheck<System::SharedPtr<Solid> >(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 1.f))))
            {
                goto IL_37E;
            }
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return null;
            
            level.reset();
        }
        this->ImpactSfx();
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->DirectionalShake(Microsoft::Xna::Framework::Vector2::get_UnitY(), this->finalBoss ? 0.2f : 0.3f);
        if (this->finalBoss)
        {
            Monocle::Entity::Add(System::MakeObject<Coroutine>(this->HighlightFade(0.f), true));
        }
        Celeste::Platform::StartShaking(0.f);
        this->LandParticles();
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
        Celeste::Platform::StopShaking();
        if (Monocle::Entity::CollideCheck<System::SharedPtr<SolidTiles> >(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 1.f)))
        {
            goto Block_15;
        }
        while (Monocle::Entity::CollideCheck<System::SharedPtr<Platform> >(this->Position + Microsoft::Xna::Framework::Vector2(0.f, 1.f)))
        {
            // CSPORTCPP: Unsupported statement type YieldReturnStatement
            //yield return 0.1f;
            
        }
    }
    IL_37E:
    this->Collidable = (this->Visible = false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.2f;
    
    if (level->Session->MapData->CanTransitionTo(level, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_Center().X, Celeste::Solid::get_Bottom() + 12.f)))
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 0.2f;
        
        Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Shake(0.3f);
        Input::Rumble(Celeste::RumbleStrength::Strong, Celeste::RumbleLength::Medium);
    }
    Monocle::Entity::RemoveSelf();
    Celeste::Platform::DestroyStaticMovers();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
    Block_15:
    this->Safe = true;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

System::SharedPtr<System::Collections::IEnumerator> FallingBlock::HighlightFade(float to)
{
    float from = this->highlight->Alpha;
    for (float p = 0.f; p < 1.f; p += Engine::get_DeltaTime() / 0.5f)
    {
        this->highlight->Alpha = Microsoft::Xna::Framework::MathHelper::Lerp(from, to, Ease::CubeInOut(p));
        this->tiles->Alpha = 1.f - this->highlight->Alpha;
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->highlight->Alpha = to;
    this->tiles->Alpha = 1.f - to;
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void FallingBlock::LandParticles()
{
    int32_t num = 2;
    while ((float)num <= Celeste::Solid::get_Width())
    {
        if (Celeste::Solid::get_Scene()->CollideCheck<System::SharedPtr<Solid> >(Celeste::Solid::get_BottomLeft() + Microsoft::Xna::Framework::Vector2((float)num, 3.f)))
        {
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(FallingBlock::P_FallDustA, 1, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)num, Celeste::Solid::get_Bottom()), Microsoft::Xna::Framework::Vector2::get_One() * 4.f, -1.5707964f);
            float direction;
            if ((float)num < Celeste::Solid::get_Width() / 2.f)
            {
                direction = 3.1415927f;
            }
            else
            {
                direction = 0.f;
            }
            Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->ParticlesFG->Emit(FallingBlock::P_LandDust, 1, Microsoft::Xna::Framework::Vector2(Celeste::Solid::get_X() + (float)num, Celeste::Solid::get_Bottom()), Microsoft::Xna::Framework::Vector2::get_One() * 4.f, direction);
        }
        num += 4;
    }
}

void FallingBlock::ShakeSfx()
{
    if (this->TileType == u'3')
    {
        Audio::Play(u"event:/game/01_forsaken_city/fallblock_ice_shake", Celeste::Solid::get_Center());
        return;
    }
    if (this->TileType == u'9')
    {
        Audio::Play(u"event:/game/03_resort/fallblock_wood_shake", Celeste::Solid::get_Center());
        return;
    }
    if (this->TileType == u'g')
    {
        Audio::Play(u"event:/game/06_reflection/fallblock_boss_shake", Celeste::Solid::get_Center());
        return;
    }
    Audio::Play(u"event:/game/general/fallblock_shake", Celeste::Solid::get_Center());
}

void FallingBlock::ImpactSfx()
{
    if (this->TileType == u'3')
    {
        Audio::Play(u"event:/game/01_forsaken_city/fallblock_ice_impact", Celeste::Solid::get_BottomCenter());
        return;
    }
    if (this->TileType == u'9')
    {
        Audio::Play(u"event:/game/03_resort/fallblock_wood_impact", Celeste::Solid::get_BottomCenter());
        return;
    }
    if (this->TileType == u'g')
    {
        Audio::Play(u"event:/game/06_reflection/fallblock_boss_impact", Celeste::Solid::get_BottomCenter());
        return;
    }
    Audio::Play(u"event:/game/general/fallblock_impact", Celeste::Solid::get_BottomCenter());
}

FallingBlock::~FallingBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void FallingBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::FallingBlock::tiles", this->tiles);
    result.Add("Celeste::FallingBlock::highlight", this->highlight);
}
#endif

} // namespace Celeste
