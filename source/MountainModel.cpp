#include "MountainModel.h"

#include <system/scope_guard.h>
#include <system/collections/list.h>

#include "Skybox.h"
#include "Ring.h"
#include "ObjModel.h"
#include "MTN.h"
#include "MountainState.h"
#include "Monocle/VirtualTexture.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualContent.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/QuaternionExt.h"
#include "Monocle/MTexture.h"
#include "Monocle/Entity.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Draw.h"
#include "Monocle/Component.h"
#include "Monocle/Calc.h"
#include "GFX.h"
#include "GaussianBlur.h"
#include "Billboard.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4168978099u, ::Celeste::MountainModel, ThisTypeBaseTypesInfo);

System::SharedPtr<Microsoft::Xna::Framework::Graphics::RasterizerState> MountainModel::MountainRasterizer;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::RasterizerState> MountainModel::CullNoneRasterizer;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::RasterizerState> MountainModel::CullCCRasterizer;
System::SharedPtr<Microsoft::Xna::Framework::Graphics::RasterizerState> MountainModel::CullCRasterizer;

MountainModel::__StaticConstructor__ MountainModel::s_constructor__;

MountainModel::MountainModel() : SkyboxOffset(0), LockBufferResizing(false)
    , CoreWallPosition(Microsoft::Xna::Framework::Vector3::get_Zero()), NearFogAlpha(0), StarEase(0), SnowStretch(0)
    , SnowSpeedAddition(1.f), SnowForceFloat(0)
    , DebugPoints(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Graphics::VertexPositionColor>>())
    , DrawDebugPoints(false), currState(0), nextState(0), targetState(0), easeState(1.f), ignoreCameraRotation(false)
    , starCenter(Microsoft::Xna::Framework::Vector3(0.f, 32.f, 0.f)), birdTimer(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->mountainStates = System::MakeArray<System::SharedPtr<Celeste::MountainState>>(4);
    this->billboardInfo = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(2048);
    this->billboardTextures = System::MakeArray<System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D>>(512);
    
    this->mountainStates[0] = System::MakeObject<MountainState>(MTN::MountainTerrainTextures[0], MTN::MountainBuildingTextures[0], MTN::MountainSkyboxTextures[0], Calc::HexToColor(u"010817"));
    this->mountainStates[1] = System::MakeObject<MountainState>(MTN::MountainTerrainTextures[1], MTN::MountainBuildingTextures[1], MTN::MountainSkyboxTextures[1], Calc::HexToColor(u"13203E"));
    this->mountainStates[2] = System::MakeObject<MountainState>(MTN::MountainTerrainTextures[2], MTN::MountainBuildingTextures[2], MTN::MountainSkyboxTextures[2], Calc::HexToColor(u"281A35"));
    this->mountainStates[3] = System::MakeObject<MountainState>(MTN::MountainTerrainTextures[0], MTN::MountainBuildingTextures[0], MTN::MountainSkyboxTextures[0], Calc::HexToColor(u"010817"));
    this->fog = System::MakeObject<Ring>(6.f, -1.f, 20.f, 0.f, 24, Microsoft::Xna::Framework::Color::get_White(), MTN::MountainFogTexture, 1.f);
    this->fog2 = System::MakeObject<Ring>(6.f, -4.f, 10.f, 0.f, 24, Microsoft::Xna::Framework::Color::get_White(), MTN::MountainFogTexture, 1.f);
    this->starsky = System::MakeObject<Ring>(18.f, -18.f, 20.f, 0.f, 24, Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Color::get_Transparent(), MTN::MountainStarSky, 1.f);
    this->starfog = System::MakeObject<Ring>(10.f, -18.f, 19.5f, 0.f, 24, Calc::HexToColor(u"020915"), Microsoft::Xna::Framework::Color::get_Transparent(), MTN::MountainFogTexture, 1.f);
    this->stardots0 = System::MakeObject<Ring>(16.f, -18.f, 19.f, 0.f, 24, Microsoft::Xna::Framework::Color::get_White(), Microsoft::Xna::Framework::Color::get_Transparent(), MTN::MountainStars, 4.f);
    this->starstream0 = System::MakeObject<Ring>(5.f, -8.f, 18.5f, 0.2f, 80, Microsoft::Xna::Framework::Color::get_Black(), MTN::MountainStarStream, 1.f);
    this->starstream1 = System::MakeObject<Ring>(4.f, -6.f, 18.f, 1.f, 80, Calc::HexToColor(u"9228e2") * 0.5f, MTN::MountainStarStream, 1.f);
    this->starstream2 = System::MakeObject<Ring>(3.f, -4.f, 17.9f, 1.4f, 80, Calc::HexToColor(u"30ffff") * 0.5f, MTN::MountainStarStream, 1.f);
    this->ResetRenderTargets();
    this->ResetBillboardBuffers();
}

void MountainModel::SnapState(int32_t state)
{
    this->currState = (this->nextState = (this->targetState = state % this->mountainStates->get_Length()));
    this->easeState = 1.f;
    if (state == 3)
    {
        this->StarEase = 1.f;
    }
}

void MountainModel::EaseState(int32_t state)
{
    this->targetState = state % this->mountainStates->get_Length();
    this->lastCameraRotation = this->Camera.Rotation;
}

void MountainModel::Update()
{
    if (this->currState != this->nextState)
    {
        this->easeState = Calc::Approach(this->easeState, 1.f, (float)((this->nextState == this->targetState) ? 1 : 4) * Engine::get_DeltaTime());
        if (this->easeState >= 1.f)
        {
            this->currState = this->nextState;
        }
    }
    else if (this->nextState != this->targetState)
    {
        this->nextState = this->targetState;
        this->easeState = 0.f;
    }
    this->StarEase = Calc::Approach(this->StarEase, (this->nextState == 3) ? 1.f : 0.f, ((this->nextState == 3) ? 1.5f : 1.f) * Engine::get_DeltaTime());
    this->SnowForceFloat = Calc::ClampedMap(this->StarEase, 0.95f, 1.f, 0.f, 1.f);
    this->ignoreCameraRotation = ((this->nextState == 3 && this->currState != 3 && this->StarEase < 0.5f) || (this->nextState != 3 && this->currState == 3 && this->StarEase > 0.5f));
    if (this->nextState == 3)
    {
        this->SnowStretch = Calc::ClampedMap(this->StarEase, 0.f, 0.25f, 0.f, 1.f) * 50.f;
        this->SnowSpeedAddition = this->SnowStretch * 4.f;
    }
    else
    {
        this->SnowStretch = Calc::ClampedMap(this->StarEase, 0.25f, 1.f, 0.f, 1.f) * 50.f;
        this->SnowSpeedAddition = -this->SnowStretch * 4.f;
    }
    this->starfog->Rotate(-Engine::get_DeltaTime() * 0.01f);
    this->fog->Rotate(-Engine::get_DeltaTime() * 0.01f);
    this->fog->TopColor = (this->fog->BotColor = Microsoft::Xna::Framework::Color::Lerp(this->mountainStates[this->currState]->FogColor, this->mountainStates[this->nextState]->FogColor, this->easeState));
    this->fog2->Rotate(-Engine::get_DeltaTime() * 0.01f);
    this->fog2->TopColor = (this->fog2->BotColor = Microsoft::Xna::Framework::Color::get_White() * 0.3f * this->NearFogAlpha);
    this->starstream1->Rotate(Engine::get_DeltaTime() * 0.01f);
    this->starstream2->Rotate(Engine::get_DeltaTime() * 0.02f);
    this->birdTimer += Engine::get_DeltaTime();
}

void MountainModel::ResetRenderTargets()
{
    int32_t num = System::Math::Min(1920, Engine::get_ViewWidth());
    int32_t num2 = System::Math::Min(1080, Engine::get_ViewHeight());
    if (this->buffer == nullptr || this->buffer->get_IsDisposed() || (this->buffer->get_Width() != num && !this->LockBufferResizing))
    {
        this->DisposeTargets();
        this->buffer = VirtualContent::CreateRenderTarget(u"mountain-a", num, num2, true, false, 0);
        this->blurA = VirtualContent::CreateRenderTarget(u"mountain-blur-a", num / 2, num2 / 2, false, true, 0);
        this->blurB = VirtualContent::CreateRenderTarget(u"mountain-blur-b", num / 2, num2 / 2, false, true, 0);
    }
}

void MountainModel::ResetBillboardBuffers()
{
    if (this->billboardVertices == nullptr || this->billboardIndices->get_IsDisposed() || this->billboardIndices->get_GraphicsDevice()->get_IsDisposed() || this->billboardVertices->get_IsDisposed() || this->billboardVertices->get_GraphicsDevice()->get_IsDisposed() || this->billboardInfo->get_Length() > this->billboardVertices->get_VertexCount())
    {
        this->DisposeBillboardBuffers();
        this->billboardVertices = System::MakeObject<Microsoft::Xna::Framework::Graphics::VertexBuffer>(Engine::get_Graphics()->get_GraphicsDevice(), System::ObjectExt::GetType<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(), this->billboardInfo->get_Length(), Microsoft::Xna::Framework::Graphics::BufferUsage::None);
        this->billboardIndices = System::MakeObject<Microsoft::Xna::Framework::Graphics::IndexBuffer>(Engine::get_Graphics()->get_GraphicsDevice(), System::ObjectExt::GetType<int16_t>(), this->billboardInfo->get_Length() / 4 * 6, Microsoft::Xna::Framework::Graphics::BufferUsage::None);
        System::ArrayPtr<int16_t> array = System::MakeArray<int16_t>(this->billboardIndices->get_IndexCount(), 0);
        int32_t i = 0;
        int32_t num = 0;
        while (i < array->get_Length())
        {
            array[i] = (int16_t)num;
            array[i + 1] = (int16_t)(num + 1);
            array[i + 2] = (int16_t)(num + 2);
            array[i + 3] = (int16_t)num;
            array[i + 4] = (int16_t)(num + 2);
            array[i + 5] = (int16_t)(num + 3);
            i += 6;
            num += 4;
        }
        this->billboardIndices->SetData<int16_t>(array);
    }
}

void MountainModel::Dispose()
{
    this->DisposeTargets();
    this->DisposeBillboardBuffers();
}

void MountainModel::DisposeTargets()
{
    if (this->buffer != nullptr && !this->buffer->get_IsDisposed())
    {
        this->buffer->Dispose();
        this->blurA->Dispose();
        this->blurB->Dispose();
    }
}

void MountainModel::DisposeBillboardBuffers()
{
    if (this->billboardVertices != nullptr && !this->billboardVertices->get_IsDisposed())
    {
        this->billboardVertices->Dispose();
    }
    if (this->billboardIndices != nullptr && !this->billboardIndices->get_IsDisposed())
    {
        this->billboardIndices->Dispose();
    }
}

void MountainModel::BeforeRender(System::SharedPtr<Monocle::Scene> scene)
{
    this->ResetRenderTargets();
    Microsoft::Xna::Framework::Quaternion rotation = this->Camera.Rotation;
    if (this->ignoreCameraRotation)
    {
        rotation = this->lastCameraRotation;
    }
    Microsoft::Xna::Framework::Matrix matrix = Microsoft::Xna::Framework::Matrix::CreatePerspectiveFieldOfView(0.7853982f, (float)Engine::get_Width() / (float)Engine::get_Height(), 0.25f, 50.f);
    Microsoft::Xna::Framework::Matrix matrix2 = Microsoft::Xna::Framework::Matrix::CreateTranslation(-this->Camera.Position) * Microsoft::Xna::Framework::Matrix::CreateFromQuaternion(rotation);
    Microsoft::Xna::Framework::Matrix matrix3 = matrix2 * matrix;
    this->Forward = Microsoft::Xna::Framework::Vector3::Transform(Microsoft::Xna::Framework::Vector3::get_Forward(), QuaternionExt::Conjugated(this->Camera.Rotation));
    Engine::get_Graphics()->get_GraphicsDevice()->SetRenderTarget(VirtualRenderTarget::to_RenderTarget2D(this->buffer));
    if (this->StarEase < 1.f)
    {
        Microsoft::Xna::Framework::Matrix matrix4 = Microsoft::Xna::Framework::Matrix::CreateTranslation(0.f, 5.f - this->Camera.Position.Y * 1.1f, 0.f) * Microsoft::Xna::Framework::Matrix::CreateFromQuaternion(rotation) * matrix;
        if (this->currState == this->nextState)
        {
            this->mountainStates[this->currState]->Skybox->Draw(matrix4, Microsoft::Xna::Framework::Color::get_White());
        }
        else
        {
            this->mountainStates[this->currState]->Skybox->Draw(matrix4, Microsoft::Xna::Framework::Color::get_White());
            this->mountainStates[this->nextState]->Skybox->Draw(matrix4, Microsoft::Xna::Framework::Color::get_White() * this->easeState);
        }
        if (this->currState != this->nextState)
        {
            GFX::FxMountain->get_Parameters()->idx_get(u"ease")->SetValue(this->easeState);
            GFX::FxMountain->set_CurrentTechnique(GFX::FxMountain->get_Techniques()->idx_get(u"Easing"));
        }
        else
        {
            GFX::FxMountain->set_CurrentTechnique(GFX::FxMountain->get_Techniques()->idx_get(u"Single"));
        }
        Engine::get_Graphics()->get_GraphicsDevice()->set_DepthStencilState(Microsoft::Xna::Framework::Graphics::DepthStencilState::Default);
        Engine::get_Graphics()->get_GraphicsDevice()->set_BlendState(Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend);
        Engine::get_Graphics()->get_GraphicsDevice()->set_RasterizerState(MountainModel::MountainRasterizer);
        GFX::FxMountain->get_Parameters()->idx_get(u"WorldViewProj")->SetValue(matrix3);
        GFX::FxMountain->get_Parameters()->idx_get(u"fog")->SetValue(this->fog->TopColor.ToVector3());
        Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(0, this->mountainStates[this->currState]->TerrainTexture->Texture);
        Engine::get_Graphics()->get_GraphicsDevice()->get_SamplerStates()->idx_set(0, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp);
        if (this->currState != this->nextState)
        {
            Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(1, this->mountainStates[this->nextState]->TerrainTexture->Texture);
            Engine::get_Graphics()->get_GraphicsDevice()->get_SamplerStates()->idx_set(1, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp);
        }
        MTN::MountainTerrain->Draw(GFX::FxMountain);
        GFX::FxMountain->get_Parameters()->idx_get(u"WorldViewProj")->SetValue(Microsoft::Xna::Framework::Matrix::CreateTranslation(this->CoreWallPosition) * matrix3);
        MTN::MountainCoreWall->Draw(GFX::FxMountain);
        GFX::FxMountain->get_Parameters()->idx_get(u"WorldViewProj")->SetValue(matrix3);
        Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(0, this->mountainStates[this->currState]->BuildingsTexture->Texture);
        Engine::get_Graphics()->get_GraphicsDevice()->get_SamplerStates()->idx_set(0, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp);
        if (this->currState != this->nextState)
        {
            Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(1, this->mountainStates[this->nextState]->BuildingsTexture->Texture);
            Engine::get_Graphics()->get_GraphicsDevice()->get_SamplerStates()->idx_set(1, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp);
        }
        MTN::MountainBuildings->Draw(GFX::FxMountain);
        this->fog->Draw(matrix3, nullptr, 1.f);
    }
    if (this->StarEase > 0.f)
    {
        Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr);
        Draw::Rect(0.f, 0.f, (float)this->buffer->get_Width(), (float)this->buffer->get_Height(), Microsoft::Xna::Framework::Color::get_Black() * Ease::CubeInOut(Calc::ClampedMap(this->StarEase, 0.f, 0.6f, 0.f, 1.f)));
        Draw::get_SpriteBatch()->End();
        Microsoft::Xna::Framework::Matrix matrix5 = Microsoft::Xna::Framework::Matrix::CreateTranslation(this->starCenter - this->Camera.Position) * Microsoft::Xna::Framework::Matrix::CreateFromQuaternion(rotation) * matrix;
        float alpha = Calc::ClampedMap(this->StarEase, 0.8f, 1.f, 0.f, 1.f);
        this->starsky->Draw(matrix5, MountainModel::CullCCRasterizer, alpha);
        this->starfog->Draw(matrix5, MountainModel::CullCCRasterizer, alpha);
        this->stardots0->Draw(matrix5, MountainModel::CullCCRasterizer, alpha);
        this->starstream0->Draw(matrix5, MountainModel::CullCCRasterizer, alpha);
        this->starstream1->Draw(matrix5, MountainModel::CullCCRasterizer, alpha);
        this->starstream2->Draw(matrix5, MountainModel::CullCCRasterizer, alpha);
        Engine::get_Graphics()->get_GraphicsDevice()->set_DepthStencilState(Microsoft::Xna::Framework::Graphics::DepthStencilState::Default);
        Engine::get_Graphics()->get_GraphicsDevice()->set_BlendState(Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend);
        Engine::get_Graphics()->get_GraphicsDevice()->set_RasterizerState(MountainModel::CullCRasterizer);
        Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(0, MTN::MountainMoonTexture->Texture);
        Engine::get_Graphics()->get_GraphicsDevice()->get_SamplerStates()->idx_set(0, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp);
        GFX::FxMountain->set_CurrentTechnique(GFX::FxMountain->get_Techniques()->idx_get(u"Single"));
        GFX::FxMountain->get_Parameters()->idx_get(u"WorldViewProj")->SetValue(matrix3);
        GFX::FxMountain->get_Parameters()->idx_get(u"fog")->SetValue(this->fog->TopColor.ToVector3());
        MTN::MountainMoon->Draw(GFX::FxMountain);
        float num = this->birdTimer * 0.2f;
        Microsoft::Xna::Framework::Matrix matrix6 = Microsoft::Xna::Framework::Matrix::CreateScale(0.25f) * Microsoft::Xna::Framework::Matrix::CreateRotationZ((float)System::Math::Cos((double)(num * 2.f)) * 0.5f) * Microsoft::Xna::Framework::Matrix::CreateRotationX(0.4f + (float)System::Math::Sin((double)num) * 0.05f) * Microsoft::Xna::Framework::Matrix::CreateRotationY(-num - 1.5707964f) * Microsoft::Xna::Framework::Matrix::CreateTranslation((float)System::Math::Cos((double)num) * 2.2f, 31.f + (float)System::Math::Sin((double)(num * 2.f)) * 0.8f, (float)System::Math::Sin((double)num) * 2.2f);
        GFX::FxMountain->get_Parameters()->idx_get(u"WorldViewProj")->SetValue(matrix6 * matrix3);
        GFX::FxMountain->get_Parameters()->idx_get(u"fog")->SetValue(this->fog->TopColor.ToVector3());
        MTN::MountainBird->Draw(GFX::FxMountain);
    }
    this->DrawBillboards(matrix3, scene->get_Tracker()->GetComponents<System::SharedPtr<Billboard> >());
    if (this->StarEase < 1.f)
    {
        this->fog2->Draw(matrix3, MountainModel::CullCRasterizer, 1.f);
    }
    if (this->DrawDebugPoints && this->DebugPoints->get_Count() > 0)
    {
        GFX::FxDebug->set_World(Microsoft::Xna::Framework::Matrix::get_Identity());
        GFX::FxDebug->set_View(matrix2);
        GFX::FxDebug->set_Projection(matrix);
        GFX::FxDebug->set_TextureEnabled(false);
        GFX::FxDebug->set_VertexColorEnabled(true);
        System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> array = this->DebugPoints->ToArray();
        
        {
            auto effectPass_enumerator = (GFX::FxDebug->get_CurrentTechnique()->get_Passes())->GetEnumerator();
            while (effectPass_enumerator->MoveNext())
            {
                auto&& effectPass = effectPass_enumerator->get_Current();
                
                effectPass->Apply();
                Engine::get_Graphics()->get_GraphicsDevice()->DrawUserPrimitives<Microsoft::Xna::Framework::Graphics::VertexPositionColor>(Microsoft::Xna::Framework::Graphics::PrimitiveType::TriangleList, array, 0, array->get_Length() / 3);
            }
        }
    }
    GaussianBlur::Blur(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->buffer)), this->blurA, this->blurB, 0.75f, true, Celeste::GaussianBlur::Samples::Five, 1.f, Celeste::GaussianBlur::Direction::Both, 1.f);
}

void MountainModel::DrawBillboards(Microsoft::Xna::Framework::Matrix matrix, System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Component>>> billboards)
{
    int32_t num = 0;
    int32_t num2 = this->billboardInfo->get_Length() / 4;
    Microsoft::Xna::Framework::Vector3 value = Microsoft::Xna::Framework::Vector3::Transform(Microsoft::Xna::Framework::Vector3::get_Left(), QuaternionExt::Conjugated(QuaternionExt::LookAt(this->Camera.Rotation, Microsoft::Xna::Framework::Vector3::get_Zero(), this->Forward, Microsoft::Xna::Framework::Vector3::get_Up())));
    Microsoft::Xna::Framework::Vector3 value2 = Microsoft::Xna::Framework::Vector3::Transform(Microsoft::Xna::Framework::Vector3::get_Up(), QuaternionExt::Conjugated(QuaternionExt::LookAt(this->Camera.Rotation, Microsoft::Xna::Framework::Vector3::get_Zero(), this->Forward, Microsoft::Xna::Framework::Vector3::get_Up())));
    
    {
        auto component_enumerator = (billboards)->GetEnumerator();
        while (component_enumerator->MoveNext())
        {
            auto&& component = component_enumerator->get_Current();
            
            System::SharedPtr<Billboard> billboard = System::ExplicitCast<Celeste::Billboard>(component);
            if (billboard->get_Entity()->Visible && billboard->Visible)
            {
                if (billboard->BeforeRender != nullptr)
                {
                    billboard->BeforeRender();
                }
                if (billboard->Color.get_A() >= 0 && billboard->Size.X != 0.f && billboard->Size.Y != 0.f && billboard->Scale.X != 0.f && billboard->Scale.Y != 0.f && billboard->Texture != nullptr)
                {
                    if (num < num2)
                    {
                        Microsoft::Xna::Framework::Vector3 position = billboard->Position;
                        Microsoft::Xna::Framework::Vector3 vector = value * billboard->Size.X * billboard->Scale.X;
                        Microsoft::Xna::Framework::Vector3 vector2 = value2 * billboard->Size.Y * billboard->Scale.Y;
                        Microsoft::Xna::Framework::Vector3 value3 = -vector;
                        Microsoft::Xna::Framework::Vector3 value4 = -vector2;
                        int32_t num3 = num * 4;
                        int32_t num4 = num * 4 + 1;
                        int32_t num5 = num * 4 + 2;
                        int32_t num6 = num * 4 + 3;
                        this->billboardInfo[num3].Color = billboard->Color;
                        this->billboardInfo[num3].TextureCoordinate.X = billboard->Texture->get_LeftUV();
                        this->billboardInfo[num3].TextureCoordinate.Y = billboard->Texture->get_BottomUV();
                        this->billboardInfo[num3].Position = position + vector + value4;
                        this->billboardInfo[num4].Color = billboard->Color;
                        this->billboardInfo[num4].TextureCoordinate.X = billboard->Texture->get_LeftUV();
                        this->billboardInfo[num4].TextureCoordinate.Y = billboard->Texture->get_TopUV();
                        this->billboardInfo[num4].Position = position + vector + vector2;
                        this->billboardInfo[num5].Color = billboard->Color;
                        this->billboardInfo[num5].TextureCoordinate.X = billboard->Texture->get_RightUV();
                        this->billboardInfo[num5].TextureCoordinate.Y = billboard->Texture->get_TopUV();
                        this->billboardInfo[num5].Position = position + value3 + vector2;
                        this->billboardInfo[num6].Color = billboard->Color;
                        this->billboardInfo[num6].TextureCoordinate.X = billboard->Texture->get_RightUV();
                        this->billboardInfo[num6].TextureCoordinate.Y = billboard->Texture->get_BottomUV();
                        this->billboardInfo[num6].Position = position + value3 + value4;
                        this->billboardTextures[num] = billboard->Texture->get_Texture()->Texture;
                    }
                    num++;
                }
            }
        }
    }
    this->ResetBillboardBuffers();
    if (num > 0)
    {
        this->billboardVertices->SetData<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(this->billboardInfo);
        Engine::get_Graphics()->get_GraphicsDevice()->SetVertexBuffer(this->billboardVertices);
        Engine::get_Graphics()->get_GraphicsDevice()->set_Indices(this->billboardIndices);
        Engine::get_Graphics()->get_GraphicsDevice()->set_RasterizerState(MountainModel::CullNoneRasterizer);
        Engine::get_Graphics()->get_GraphicsDevice()->get_SamplerStates()->idx_set(0, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp);
        Engine::get_Graphics()->get_GraphicsDevice()->set_BlendState(Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend);
        Engine::get_Graphics()->get_GraphicsDevice()->set_DepthStencilState(Microsoft::Xna::Framework::Graphics::DepthStencilState::DepthRead);
        GFX::FxTexture->get_Parameters()->idx_get(u"World")->SetValue(matrix);
        int32_t num7 = System::Math::Min(num, this->billboardInfo->get_Length() / 4);
        System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> texture2D = this->billboardTextures[0];
        int32_t num8 = 0;
        for (int32_t i = 1; i < num7; i++)
        {
            if (this->billboardTextures[i] != texture2D)
            {
                this->DrawBillboardBatch(texture2D, num8, i - num8);
                texture2D = this->billboardTextures[i];
                num8 = i;
            }
        }
        this->DrawBillboardBatch(texture2D, num8, num7 - num8);
        if (num * 4 > this->billboardInfo->get_Length())
        {
            this->billboardInfo = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(this->billboardInfo->get_Length() * 2);
            this->billboardTextures = System::MakeArray<System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D>>(this->billboardInfo->get_Length() / 4);
        }
    }
}

void MountainModel::DrawBillboardBatch(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> texture, int32_t offset, int32_t sprites)
{
    Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(0, texture);
    
    {
        auto effectPass_enumerator = (GFX::FxTexture->get_CurrentTechnique()->get_Passes())->GetEnumerator();
        while (effectPass_enumerator->MoveNext())
        {
            auto&& effectPass = effectPass_enumerator->get_Current();
            
            effectPass->Apply();
            Engine::get_Graphics()->get_GraphicsDevice()->DrawIndexedPrimitives(Microsoft::Xna::Framework::Graphics::PrimitiveType::TriangleList, offset * 4, 0, sprites * 4, 0, sprites * 2);
        }
    }
}

void MountainModel::Render()
{
    float num = (float)Engine::get_ViewWidth() / (float)this->buffer->get_Width();
    Draw::get_SpriteBatch()->Begin(Microsoft::Xna::Framework::Graphics::SpriteSortMode::Deferred, Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, nullptr, nullptr);
    Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->buffer)), Microsoft::Xna::Framework::Vector2::get_Zero(), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->buffer->get_Bounds()), Microsoft::Xna::Framework::Color::get_White() * 1.f, 0.f, Microsoft::Xna::Framework::Vector2::get_Zero(), num, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
    Draw::get_SpriteBatch()->Draw(System::ExplicitCast<Microsoft::Xna::Framework::Graphics::Texture2D>(VirtualRenderTarget::to_RenderTarget2D(this->blurB)), Microsoft::Xna::Framework::Vector2::get_Zero(), System::Nullable<Microsoft::Xna::Framework::Rectangle>(this->blurB->get_Bounds()), Microsoft::Xna::Framework::Color::get_White(), 0.f, Microsoft::Xna::Framework::Vector2::get_Zero(), num * 2.f, Microsoft::Xna::Framework::Graphics::SpriteEffects::None, 0.f);
    Draw::get_SpriteBatch()->End();
}

MountainModel::__StaticConstructor__::__StaticConstructor__()
{
    MountainRasterizer = [&]{ auto tmp_0 = System::MakeObject<Microsoft::Xna::Framework::Graphics::RasterizerState>(); tmp_0->set_CullMode(Microsoft::Xna::Framework::Graphics::CullMode::CullClockwiseFace); tmp_0->set_MultiSampleAntiAlias(true); return tmp_0; }();
    CullNoneRasterizer = [&]{ auto tmp_1 = System::MakeObject<Microsoft::Xna::Framework::Graphics::RasterizerState>(); tmp_1->set_CullMode(Microsoft::Xna::Framework::Graphics::CullMode::None); tmp_1->set_MultiSampleAntiAlias(false); return tmp_1; }();
    CullCCRasterizer = [&]{ auto tmp_2 = System::MakeObject<Microsoft::Xna::Framework::Graphics::RasterizerState>(); tmp_2->set_CullMode(Microsoft::Xna::Framework::Graphics::CullMode::CullCounterClockwiseFace); tmp_2->set_MultiSampleAntiAlias(false); return tmp_2; }();
    CullCRasterizer = [&]{ auto tmp_3 = System::MakeObject<Microsoft::Xna::Framework::Graphics::RasterizerState>(); tmp_3->set_CullMode(Microsoft::Xna::Framework::Graphics::CullMode::CullClockwiseFace); tmp_3->set_MultiSampleAntiAlias(false); return tmp_3; }();
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MountainModel::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::MountainModel::Camera", this->Camera);
    result.Add("Celeste::MountainModel::Forward", this->Forward);
    result.Add("Celeste::MountainModel::CoreWallPosition", this->CoreWallPosition);
    result.Add("Celeste::MountainModel::DebugPoints", this->DebugPoints);
    result.Add("Celeste::MountainModel::buffer", this->buffer);
    result.Add("Celeste::MountainModel::blurA", this->blurA);
    result.Add("Celeste::MountainModel::blurB", this->blurB);
    result.Add("Celeste::MountainModel::mountainStates", this->mountainStates);
    result.Add("Celeste::MountainModel::billboardVertices", this->billboardVertices);
    result.Add("Celeste::MountainModel::billboardIndices", this->billboardIndices);
    result.Add("Celeste::MountainModel::billboardInfo", this->billboardInfo);
    result.Add("Celeste::MountainModel::billboardTextures", this->billboardTextures);
    result.Add("Celeste::MountainModel::fog", this->fog);
    result.Add("Celeste::MountainModel::fog2", this->fog2);
    result.Add("Celeste::MountainModel::starsky", this->starsky);
    result.Add("Celeste::MountainModel::starfog", this->starfog);
    result.Add("Celeste::MountainModel::stardots0", this->stardots0);
    result.Add("Celeste::MountainModel::starstream0", this->starstream0);
    result.Add("Celeste::MountainModel::starstream1", this->starstream1);
    result.Add("Celeste::MountainModel::starstream2", this->starstream2);
    result.Add("Celeste::MountainModel::lastCameraRotation", this->lastCameraRotation);
    result.Add("Celeste::MountainModel::starCenter", this->starCenter);
}
#endif

} // namespace Celeste
