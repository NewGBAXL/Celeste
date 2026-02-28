#include "SwapBlock.h"

#include <system/scope_guard.h>
#include <system/multi_array.h>

#include "Platform.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/ParticleType.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "LightOcclude.h"
#include "Level.h"
#include "GFX.h"
#include "FMOD/Studio/EventInstance.h"
#include "EntityData.h"
#include "DashListener.h"
#include "Audio.h"


using namespace FMOD::Studio;
using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3772095801u, ::Celeste::SwapBlock::PathRenderer, ThisTypeBaseTypesInfo);

SwapBlock::PathRenderer::PathRenderer(System::SharedPtr<SwapBlock> block) : Entity(block->Position)
    , clipTexture(System::MakeObject<MTexture>()), timer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->block = block;
    Monocle::Entity::set_Depth(8999);
    this->pathTexture = GFX::Game->idx_get(System::String(u"objects/swapblock/path") + ((block->start.X == block->end.X) ? System::String(u"V") : System::String(u"H")));
    this->timer = Calc::NextFloat(Calc::Random);
}

void SwapBlock::PathRenderer::Update()
{
    Monocle::Entity::Update();
    this->timer += Engine::get_DeltaTime() * 4.f;
}

void SwapBlock::PathRenderer::Render()
{
    if (this->block->Theme != Celeste::SwapBlock::Themes::Moon)
    {
        for (int32_t i = this->block->moveRect.get_Left(); i < this->block->moveRect.get_Right(); i += this->pathTexture->get_Width())
        {
            for (int32_t j = this->block->moveRect.get_Top(); j < this->block->moveRect.get_Bottom(); j += this->pathTexture->get_Height())
            {
                this->pathTexture->GetSubtexture(0, 0, System::Math::Min(this->pathTexture->get_Width(), this->block->moveRect.get_Right() - i), System::Math::Min(this->pathTexture->get_Height(), this->block->moveRect.get_Bottom() - j), this->clipTexture);
                this->clipTexture->DrawCentered(Microsoft::Xna::Framework::Vector2((float)(i + this->clipTexture->get_Width() / 2), (float)(j + this->clipTexture->get_Height() / 2)), Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
    float scale = 0.5f * (0.5f + ((float)System::Math::Sin((double)this->timer) + 1.f) * 0.25f);
    this->block->DrawBlockStyle(Microsoft::Xna::Framework::Vector2((float)this->block->moveRect.X, (float)this->block->moveRect.Y), (float)this->block->moveRect.Width, (float)this->block->moveRect.Height, this->block->nineSliceTarget, nullptr, Microsoft::Xna::Framework::Color::get_White() * scale);
}

SwapBlock::PathRenderer::~PathRenderer()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SwapBlock::PathRenderer::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SwapBlock::PathRenderer::block", this->block);
    result.Add("Celeste::SwapBlock::PathRenderer::pathTexture", this->pathTexture);
    result.Add("Celeste::SwapBlock::PathRenderer::clipTexture", this->clipTexture);
}
#endif


RTTI_INFO_IMPL_HASH(2745721361u, ::Celeste::SwapBlock, ThisTypeBaseTypesInfo);

System::SharedPtr<Monocle::ParticleType> SwapBlock::P_Move;
const float SwapBlock::ReturnTime = 0.8f;

SwapBlock::SwapBlock(Microsoft::Xna::Framework::Vector2 position, float width, float height, Microsoft::Xna::Framework::Vector2 node, SwapBlock::Themes theme)
    : Solid(position, width, height, false), Swapping(false), Theme(((Celeste::SwapBlock::Themes)0)), lerp(0)
    , target(0), speed(0), maxForwardSpeed(0), maxBackwardSpeed(0), returnTimer(0), redAlpha(1.f)
    , particlesRemainder(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Theme = theme;
    this->start = this->Position;
    this->end = node;
    this->maxForwardSpeed = 360.f / Microsoft::Xna::Framework::Vector2::Distance(this->start, this->end);
    this->maxBackwardSpeed = this->maxForwardSpeed * 0.4f;
    this->Direction.X = (float)System::Math::Sign(this->end.X - this->start.X);
    this->Direction.Y = (float)System::Math::Sign(this->end.Y - this->start.Y);
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<DashListener>(); tmp_0->OnDash = System::Delegate<void(Microsoft::Xna::Framework::Vector2)>(&SwapBlock::OnDash, this); return tmp_0; }());
    int32_t num = (int32_t)Microsoft::Xna::Framework::MathHelper::Min(Celeste::Solid::get_X(), node.X);
    int32_t num2 = (int32_t)Microsoft::Xna::Framework::MathHelper::Min(Celeste::Solid::get_Y(), node.Y);
    int32_t num3 = (int32_t)Microsoft::Xna::Framework::MathHelper::Max(Celeste::Solid::get_X() + Celeste::Solid::get_Width(), node.X + Celeste::Solid::get_Width());
    int32_t num4 = (int32_t)Microsoft::Xna::Framework::MathHelper::Max(Celeste::Solid::get_Y() + Celeste::Solid::get_Height(), node.Y + Celeste::Solid::get_Height());
    this->moveRect = Microsoft::Xna::Framework::Rectangle(num, num2, num3 - num, num4 - num2);
    System::SharedPtr<MTexture> mtexture;
    System::SharedPtr<MTexture> mtexture2;
    System::SharedPtr<MTexture> mtexture3;
    if (this->Theme == Celeste::SwapBlock::Themes::Moon)
    {
        mtexture = GFX::Game->idx_get(u"objects/swapblock/moon/block");
        mtexture2 = GFX::Game->idx_get(u"objects/swapblock/moon/blockRed");
        mtexture3 = GFX::Game->idx_get(u"objects/swapblock/moon/target");
    }
    else
    {
        mtexture = GFX::Game->idx_get(u"objects/swapblock/block");
        mtexture2 = GFX::Game->idx_get(u"objects/swapblock/blockRed");
        mtexture3 = GFX::Game->idx_get(u"objects/swapblock/target");
    }
    this->nineSliceGreen = System::MakeArray<std::vector<System::SharedPtr<MTexture>>>(3);
    RESIZE_MARRAY(i1, this->nineSliceGreen->data(), 3)
    RESIZE_MARRAY_END()
    
    this->nineSliceRed = System::MakeArray<std::vector<System::SharedPtr<MTexture>>>(3);
    RESIZE_MARRAY(i1, this->nineSliceRed->data(), 3)
    RESIZE_MARRAY_END()
    
    this->nineSliceTarget = System::MakeArray<std::vector<System::SharedPtr<MTexture>>>(3);
    RESIZE_MARRAY(i1, this->nineSliceTarget->data(), 3)
    RESIZE_MARRAY_END()
    
    for (int32_t i = 0; i < 3; i++)
    {
        for (int32_t j = 0; j < 3; j++)
        {
            this->nineSliceGreen[i][j] = mtexture->GetSubtexture(Microsoft::Xna::Framework::Rectangle(i * 8, j * 8, 8, 8));
            this->nineSliceRed[i][j] = mtexture2->GetSubtexture(Microsoft::Xna::Framework::Rectangle(i * 8, j * 8, 8, 8));
            this->nineSliceTarget[i][j] = mtexture3->GetSubtexture(Microsoft::Xna::Framework::Rectangle(i * 8, j * 8, 8, 8));
        }
    }
    if (this->Theme == Celeste::SwapBlock::Themes::Normal)
    {
        Monocle::Entity::Add(this->middleGreen = GFX::SpriteBank->Create(u"swapBlockLight"));
        Monocle::Entity::Add(this->middleRed = GFX::SpriteBank->Create(u"swapBlockLightRed"));
    }
    else if (this->Theme == Celeste::SwapBlock::Themes::Moon)
    {
        Monocle::Entity::Add(this->middleGreen = GFX::SpriteBank->Create(u"swapBlockLightMoon"));
        Monocle::Entity::Add(this->middleRed = GFX::SpriteBank->Create(u"swapBlockLightRedMoon"));
    }
    Monocle::Entity::Add(System::MakeObject<LightOcclude>(0.2f));
    Celeste::Solid::set_Depth(-9999);
}

SwapBlock::SwapBlock(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : SwapBlock(data->Position + offset, (float)data->Width, (float)data->Height, data->Nodes[0] + offset, data->Enum<SwapBlock::Themes>(u"theme", Celeste::SwapBlock::Themes::Normal))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void SwapBlock::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Celeste::Solid::Awake(scene);
    scene->Add(this->path = System::MakeObject<SwapBlock::PathRenderer>(System::MakeSharedPtr(this)));
}

void SwapBlock::Removed(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Removed(scene);
    Audio::Stop(this->moveSfx, true);
    Audio::Stop(this->returnSfx, true);
}

void SwapBlock::SceneEnd(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::SceneEnd(scene);
    Audio::Stop(this->moveSfx, true);
    Audio::Stop(this->returnSfx, true);
}

void SwapBlock::OnDash(Microsoft::Xna::Framework::Vector2 direction)
{
    this->Swapping = (this->lerp < 1.f);
    this->target = 1;
    this->returnTimer = 0.8f;
    this->burst = (System::AsCast<Celeste::Level>(Celeste::Solid::get_Scene()))->Displacement->AddBurst(Celeste::Solid::get_Center(), 0.2f, 0.f, 16.f, 1.f, nullptr, nullptr);
    if (this->lerp >= 0.2f)
    {
        this->speed = this->maxForwardSpeed;
    }
    else
    {
        this->speed = Microsoft::Xna::Framework::MathHelper::Lerp(this->maxForwardSpeed * 0.333f, this->maxForwardSpeed, this->lerp / 0.2f);
    }
    Audio::Stop(this->returnSfx, true);
    Audio::Stop(this->moveSfx, true);
    if (!this->Swapping)
    {
        Audio::Play(u"event:/game/05_mirror_temple/swapblock_move_end", Celeste::Solid::get_Center());
        return;
    }
    this->moveSfx = Audio::Play(u"event:/game/05_mirror_temple/swapblock_move", Celeste::Solid::get_Center());
}

void SwapBlock::Update()
{
    Celeste::Solid::Update();
    if (this->returnTimer > 0.f)
    {
        this->returnTimer -= Engine::get_DeltaTime();
        if (this->returnTimer <= 0.f)
        {
            this->target = 0;
            this->speed = 0.f;
            this->returnSfx = Audio::Play(u"event:/game/05_mirror_temple/swapblock_return", Celeste::Solid::get_Center());
        }
    }
    if (this->burst != nullptr)
    {
        this->burst->Position = Celeste::Solid::get_Center();
    }
    this->redAlpha = Calc::Approach(this->redAlpha, (float)((this->target == 1) ? 0 : 1), Engine::get_DeltaTime() * 32.f);
    if (this->target == 0 && this->lerp == 0.f)
    {
        this->middleRed->SetAnimationFrame(0);
        this->middleGreen->SetAnimationFrame(0);
    }
    if (this->target == 1)
    {
        this->speed = Calc::Approach(this->speed, this->maxForwardSpeed, this->maxForwardSpeed / 0.2f * Engine::get_DeltaTime());
    }
    else
    {
        this->speed = Calc::Approach(this->speed, this->maxBackwardSpeed, this->maxBackwardSpeed / 1.5f * Engine::get_DeltaTime());
    }
    float num = this->lerp;
    this->lerp = Calc::Approach(this->lerp, (float)this->target, this->speed * Engine::get_DeltaTime());
    if (this->lerp != num)
    {
        Microsoft::Xna::Framework::Vector2 vector = (this->end - this->start) * this->speed;
        Microsoft::Xna::Framework::Vector2 position = this->Position;
        if (this->target == 1)
        {
            vector = (this->end - this->start) * this->maxForwardSpeed;
        }
        if (this->lerp < num)
        {
            vector *= -1.f;
        }
        if (this->target == 1 && Celeste::Solid::get_Scene()->OnInterval(0.02f))
        {
            this->MoveParticles(this->end - this->start);
        }
        Celeste::Platform::MoveTo(Microsoft::Xna::Framework::Vector2::Lerp(this->start, this->end, this->lerp), vector);
        if (position != this->Position)
        {
            Audio::Position(this->moveSfx, Celeste::Solid::get_Center());
            Audio::Position(this->returnSfx, Celeste::Solid::get_Center());
            if (this->Position == this->start && this->target == 0)
            {
                Audio::SetParameter(this->returnSfx, u"end", 1.f);
                Audio::Play(u"event:/game/05_mirror_temple/swapblock_return_end", Celeste::Solid::get_Center());
            }
            else if (this->Position == this->end && this->target == 1)
            {
                Audio::Play(u"event:/game/05_mirror_temple/swapblock_move_end", Celeste::Solid::get_Center());
            }
        }
    }
    if (this->Swapping && this->lerp >= 1.f)
    {
        this->Swapping = false;
    }
    this->StopPlayerRunIntoAnimation = (this->lerp <= 0.f || this->lerp >= 1.f);
}

void SwapBlock::MoveParticles(Microsoft::Xna::Framework::Vector2 normal)
{
    Microsoft::Xna::Framework::Vector2 position;
    Microsoft::Xna::Framework::Vector2 vector;
    float direction;
    float num;
    if (normal.X > 0.f)
    {
        position = Celeste::Solid::get_CenterLeft();
        vector = Microsoft::Xna::Framework::Vector2::get_UnitY() * (Celeste::Solid::get_Height() - 6.f);
        direction = 3.1415927f;
        num = System::Math::Max(2.f, Celeste::Solid::get_Height() / 14.f);
    }
    else if (normal.X < 0.f)
    {
        position = Celeste::Solid::get_CenterRight();
        vector = Microsoft::Xna::Framework::Vector2::get_UnitY() * (Celeste::Solid::get_Height() - 6.f);
        direction = 0.f;
        num = System::Math::Max(2.f, Celeste::Solid::get_Height() / 14.f);
    }
    else if (normal.Y > 0.f)
    {
        position = Celeste::Solid::get_TopCenter();
        vector = Microsoft::Xna::Framework::Vector2::get_UnitX() * (Celeste::Solid::get_Width() - 6.f);
        direction = -1.5707964f;
        num = System::Math::Max(2.f, Celeste::Solid::get_Width() / 14.f);
    }
    else
    {
        position = Celeste::Solid::get_BottomCenter();
        vector = Microsoft::Xna::Framework::Vector2::get_UnitX() * (Celeste::Solid::get_Width() - 6.f);
        direction = 1.5707964f;
        num = System::Math::Max(2.f, Celeste::Solid::get_Width() / 14.f);
    }
    this->particlesRemainder += num;
    int32_t num2 = (int32_t)this->particlesRemainder;
    this->particlesRemainder -= (float)num2;
    vector *= 0.5f;
    Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Particles->Emit(SwapBlock::P_Move, num2, position, vector, direction);
}

void SwapBlock::Render()
{
    Microsoft::Xna::Framework::Vector2 vector = this->Position + Celeste::Solid::get_Shake();
    if (this->lerp != (float)this->target && this->speed > 0.f)
    {
        Microsoft::Xna::Framework::Vector2 value = Calc::SafeNormalize((this->end - this->start));
        if (this->target == 1)
        {
            value *= -1.f;
        }
        float num = this->speed / this->maxForwardSpeed;
        float num2 = 16.f * num;
        int32_t num3 = 2;
        while ((float)num3 < num2)
        {
            this->DrawBlockStyle(vector + value * (float)num3, Celeste::Solid::get_Width(), Celeste::Solid::get_Height(), this->nineSliceGreen, this->middleGreen, Microsoft::Xna::Framework::Color::get_White() * (1.f - (float)num3 / num2));
            num3 += 2;
        }
    }
    if (this->redAlpha < 1.f)
    {
        this->DrawBlockStyle(vector, Celeste::Solid::get_Width(), Celeste::Solid::get_Height(), this->nineSliceGreen, this->middleGreen, Microsoft::Xna::Framework::Color::get_White());
    }
    if (this->redAlpha > 0.f)
    {
        this->DrawBlockStyle(vector, Celeste::Solid::get_Width(), Celeste::Solid::get_Height(), this->nineSliceRed, this->middleRed, Microsoft::Xna::Framework::Color::get_White() * this->redAlpha);
    }
}

void SwapBlock::DrawBlockStyle(Microsoft::Xna::Framework::Vector2 pos, float width, float height, System::ArrayPtr<std::vector<System::SharedPtr<Monocle::MTexture>>> ninSlice, System::SharedPtr<Monocle::Sprite> middle, Microsoft::Xna::Framework::Color color)
{
    int32_t num = (int32_t)(width / 8.f);
    int32_t num2 = (int32_t)(height / 8.f);
    ninSlice[0][0]->Draw(pos + Microsoft::Xna::Framework::Vector2(0.f, 0.f), Microsoft::Xna::Framework::Vector2::get_Zero(), color);
    ninSlice[2][0]->Draw(pos + Microsoft::Xna::Framework::Vector2(width - 8.f, 0.f), Microsoft::Xna::Framework::Vector2::get_Zero(), color);
    ninSlice[0][2]->Draw(pos + Microsoft::Xna::Framework::Vector2(0.f, height - 8.f), Microsoft::Xna::Framework::Vector2::get_Zero(), color);
    ninSlice[2][2]->Draw(pos + Microsoft::Xna::Framework::Vector2(width - 8.f, height - 8.f), Microsoft::Xna::Framework::Vector2::get_Zero(), color);
    for (int32_t i = 1; i < num - 1; i++)
    {
        ninSlice[1][0]->Draw(pos + Microsoft::Xna::Framework::Vector2((float)(i * 8), 0.f), Microsoft::Xna::Framework::Vector2::get_Zero(), color);
        ninSlice[1][2]->Draw(pos + Microsoft::Xna::Framework::Vector2((float)(i * 8), height - 8.f), Microsoft::Xna::Framework::Vector2::get_Zero(), color);
    }
    for (int32_t j = 1; j < num2 - 1; j++)
    {
        ninSlice[0][1]->Draw(pos + Microsoft::Xna::Framework::Vector2(0.f, (float)(j * 8)), Microsoft::Xna::Framework::Vector2::get_Zero(), color);
        ninSlice[2][1]->Draw(pos + Microsoft::Xna::Framework::Vector2(width - 8.f, (float)(j * 8)), Microsoft::Xna::Framework::Vector2::get_Zero(), color);
    }
    for (int32_t k = 1; k < num - 1; k++)
    {
        for (int32_t l = 1; l < num2 - 1; l++)
        {
            ninSlice[1][1]->Draw(pos + Microsoft::Xna::Framework::Vector2((float)k, (float)l) * 8.f, Microsoft::Xna::Framework::Vector2::get_Zero(), color);
        }
    }
    if (middle != nullptr)
    {
        middle->Color = color;
        middle->set_RenderPosition(pos + Microsoft::Xna::Framework::Vector2(width / 2.f, height / 2.f));
        middle->Render();
    }
}

SwapBlock::~SwapBlock()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SwapBlock::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Solid::GetSharedMembers(result);
    
    result.Add("Celeste::SwapBlock::Direction", this->Direction);
    result.Add("Celeste::SwapBlock::Theme", this->Theme);
    result.Add("Celeste::SwapBlock::start", this->start);
    result.Add("Celeste::SwapBlock::end", this->end);
    result.Add("Celeste::SwapBlock::moveRect", this->moveRect);
    result.Add("Celeste::SwapBlock::nineSliceGreen", this->nineSliceGreen);
    result.Add("Celeste::SwapBlock::nineSliceRed", this->nineSliceRed);
    result.Add("Celeste::SwapBlock::nineSliceTarget", this->nineSliceTarget);
    result.Add("Celeste::SwapBlock::middleGreen", this->middleGreen);
    result.Add("Celeste::SwapBlock::middleRed", this->middleRed);
    result.Add("Celeste::SwapBlock::path", this->path);
    result.Add("Celeste::SwapBlock::moveSfx", this->moveSfx);
    result.Add("Celeste::SwapBlock::returnSfx", this->returnSfx);
    result.Add("Celeste::SwapBlock::burst", this->burst);
}
#endif

} // namespace Celeste
