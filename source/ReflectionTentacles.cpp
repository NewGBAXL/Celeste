#include "ReflectionTentacles.h"

#include <system/scope_guard.h>

#include "Tags.h"
#include "Player.h"
#include "Monocle/VirtualTexture.h"
#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"
#include "GameplayRenderer.h"
#include "FMOD/Studio/EventInstance.h"
#include "FinalBoss.h"
#include "EntityData.h"
#include "Audio.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(832374431u, ::Celeste::ReflectionTentacles::Tentacle, ThisTypeBaseTypesInfo);

ReflectionTentacles::Tentacle::Tentacle() : Width(0), Length(0), Approach(0), WaveOffset(0), TexIndex(0)
    , FillerTexIndex(0), LerpPercent(0), LerpDuration(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ReflectionTentacles::Tentacle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::ReflectionTentacles::Tentacle::Position", this->Position);
    result.Add("Celeste::ReflectionTentacles::Tentacle::LerpPositionFrom", this->LerpPositionFrom);
}
#endif


RTTI_INFO_IMPL_HASH(2373072205u, ::Celeste::ReflectionTentacles, ThisTypeBaseTypesInfo);

const int32_t ReflectionTentacles::NodesPerTentacle = 10;

ReflectionTentacles::ReflectionTentacles() : Index(0)
    , Nodes(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>()), ease(0)
    , fearDistance(0), offset(0), createdFromLevel(false), slideUntilIndex(0), layer(0), tentacleCount(0)
    , vertexCount(0), color(Microsoft::Xna::Framework::Color::get_Purple()), soundDelay(0.25f)
    , arms(System::MakeObject<System::Collections::Generic::List<System::ArrayPtr<System::SharedPtr<MTexture>>>>())
{
}

ReflectionTentacles::ReflectionTentacles(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset), Index(0)
    , Nodes(System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>()), ease(0)
    , fearDistance(0), offset(0), createdFromLevel(false), slideUntilIndex(0), layer(0), tentacleCount(0)
    , vertexCount(0), color(Microsoft::Xna::Framework::Color::get_Purple()), soundDelay(0.25f)
    , arms(System::MakeObject<System::Collections::Generic::List<System::ArrayPtr<System::SharedPtr<MTexture>>>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Nodes->Add(this->Position);
    
    {
        for (Microsoft::Xna::Framework::Vector2 value : data->Nodes)
        {
            this->Nodes->Add(offset + value);
        }
        
    }
    System::String a = data->Attr(u"fear_distance", u"");
    if (a == u"close")
    {
        this->fearDistance = 16.f;
    }
    else if (a == u"medium")
    {
        this->fearDistance = 40.f;
    }
    else if (a == u"far")
    {
        this->fearDistance = 80.f;
    }
    int32_t num = data->Int(u"slide_until", 0);
    this->Create(this->fearDistance, num, 0, this->Nodes);
    this->createdFromLevel = true;
}

void ReflectionTentacles::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    if (this->createdFromLevel)
    {
        for (int32_t i = 1; i < 4; i++)
        {
            System::SharedPtr<ReflectionTentacles> reflectionTentacles = System::MakeObject<ReflectionTentacles>();
            reflectionTentacles->Create(this->fearDistance, this->slideUntilIndex, i, this->Nodes);
            scene->Add(reflectionTentacles);
        }
    }
}

void ReflectionTentacles::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Awake(scene);
    System::SharedPtr<Player> entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
    bool flag = false;
    while (entity != nullptr && this->Index < this->Nodes->get_Count() - 1)
    {
        Microsoft::Xna::Framework::Vector2 value = this->p = Calc::ClosestPointOnLine(this->Nodes->idx_get(this->Index), this->Nodes->idx_get(this->Index) + this->outwards * 10000.f, entity->get_Center());
        if ((this->Nodes->idx_get(this->Index) - value).Length() >= this->fearDistance)
        {
            break;
        }
        flag = true;
        this->Retreat();
    }
    if (flag)
    {
        this->ease = 1.f;
        this->SnapTentacles();
    }
}

void ReflectionTentacles::Create(float fearDistance, int32_t slideUntilIndex, int32_t layer, System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> startNodes)
{
    this->Nodes = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>();
    
    {
        auto value_enumerator = (startNodes)->GetEnumerator();
        while (value_enumerator->MoveNext())
        {
            auto&& value = value_enumerator->get_Current();
            
            this->Nodes->Add(value + Microsoft::Xna::Framework::Vector2((float)Calc::Range(Calc::Random, -8, 8), (float)Calc::Range(Calc::Random, -8, 8)));
        }
    }
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::TransitionUpdate));
    this->Position = this->Nodes->idx_get(0);
    this->outwards = Calc::SafeNormalize((this->Nodes->idx_get(0) - this->Nodes->idx_get(1)));
    this->fearDistance = fearDistance;
    this->slideUntilIndex = slideUntilIndex;
    this->layer = layer;
    switch (layer)
    {
        case 0:
            Monocle::Entity::set_Depth(-1000000);
            this->color = Calc::HexToColor(u"3f2a4f");
            this->offset = 110.f;
            break;
        
        case 1:
            Monocle::Entity::set_Depth(8990);
            this->color = Calc::HexToColor(u"7b3555");
            this->offset = 80.f;
            break;
        
        case 2:
            Monocle::Entity::set_Depth(10010);
            this->color = Calc::HexToColor(u"662847");
            this->offset = 50.f;
            break;
        
        case 3:
            Monocle::Entity::set_Depth(10011);
            this->color = Calc::HexToColor(u"492632");
            this->offset = 20.f;
            break;
        
    }
    
    {
        auto mtexture_enumerator = (GFX::Game->GetAtlasSubtextures(u"scenery/tentacles/arms"))->GetEnumerator();
        while (mtexture_enumerator->MoveNext())
        {
            auto&& mtexture = mtexture_enumerator->get_Current();
            
            System::ArrayPtr<System::SharedPtr<MTexture>> array = System::MakeArray<System::SharedPtr<Monocle::MTexture>>(10);
            int32_t num = mtexture->get_Width() / 10;
            for (int32_t i = 0; i < 10; i++)
            {
                array[i] = mtexture->GetSubtexture(num * (10 - i - 1), 0, num, mtexture->get_Height(), nullptr);
            }
            this->arms->Add(array);
        }
    }
    this->fillers = GFX::Game->GetAtlasSubtextures(u"scenery/tentacles/filler");
    this->tentacles = System::MakeArray<Celeste::ReflectionTentacles::Tentacle>(100);
    float num2 = 0.f;
    int32_t num3 = 0;
    while (num3 < this->tentacles->get_Length() && num2 < 440.f)
    {
        this->tentacles[num3].Approach = 0.25f + Calc::NextFloat(Calc::Random) * 0.75f;
        this->tentacles[num3].Length = 32.f + Calc::NextFloat(Calc::Random, 64.f);
        this->tentacles[num3].Width = 4.f + Calc::NextFloat(Calc::Random, 16.f);
        this->tentacles[num3].Position = this->TargetTentaclePosition(this->tentacles[num3], this->Nodes->idx_get(0), num2);
        this->tentacles[num3].WaveOffset = Calc::NextFloat(Calc::Random);
        this->tentacles[num3].TexIndex = Calc::Random->Next(this->arms->get_Count());
        this->tentacles[num3].FillerTexIndex = Calc::Random->Next(this->fillers->get_Count());
        this->tentacles[num3].LerpDuration = 0.5f + Calc::NextFloat(Calc::Random, 0.25f);
        num2 += this->tentacles[num3].Width;
        num3++;
        this->tentacleCount++;
    }
    this->vertices = System::MakeArray<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>(this->tentacleCount * 12 * 6);
    for (int32_t j = 0; j < this->vertices->get_Length(); j++)
    {
        this->vertices[j].Color = this->color;
    }
}

Microsoft::Xna::Framework::Vector2 ReflectionTentacles::TargetTentaclePosition(ReflectionTentacles::Tentacle tentacle, Microsoft::Xna::Framework::Vector2 position, float along)
{
    Microsoft::Xna::Framework::Vector2 value2;
    Microsoft::Xna::Framework::Vector2 value = value2 = position - this->outwards * this->offset;
    if (this->player != nullptr)
    {
        Microsoft::Xna::Framework::Vector2 value3 = Calc::Perpendicular(this->outwards);
        value2 = Calc::ClosestPointOnLine(value2 - value3 * 200.f, value2 + value3 * 200.f, this->player->Position);
    }
    Microsoft::Xna::Framework::Vector2 vector = value + Calc::Perpendicular(this->outwards) * (-220.f + along + tentacle.Width * 0.5f);
    float scaleFactor = (value2 - vector).Length();
    return vector + this->outwards * scaleFactor * 0.6f;
}

void ReflectionTentacles::Retreat()
{
    if (this->Index < this->Nodes->get_Count() - 1)
    {
        this->lastOutwards = this->outwards;
        this->ease = 0.f;
        this->Index++;
        if (this->layer == 0 && this->soundDelay <= 0.f)
        {
            Audio::Play(((this->Nodes->idx_get(this->Index - 1) - this->Nodes->idx_get(this->Index)).Length() > 180.f) ? System::String(u"event:/game/06_reflection/scaryhair_whoosh") : System::String(u"event:/game/06_reflection/scaryhair_move"));
        }
        for (int32_t i = 0; i < this->tentacleCount; i++)
        {
            this->tentacles[i].LerpPercent = 0.f;
            this->tentacles[i].LerpPositionFrom = this->tentacles[i].Position;
        }
    }
}

void ReflectionTentacles::Update()
{
    this->soundDelay -= Engine::get_DeltaTime();
    if (this->slideUntilIndex > this->Index)
    {
        this->player = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (this->player != nullptr)
        {
            Microsoft::Xna::Framework::Vector2 value = this->p = Calc::ClosestPointOnLine(this->Nodes->idx_get(this->Index) - this->outwards * 10000.f, this->Nodes->idx_get(this->Index) + this->outwards * 10000.f, this->player->get_Center());
            if ((value - this->Nodes->idx_get(this->Index)).Length() < 32.f)
            {
                this->Retreat();
                this->outwards = Calc::SafeNormalize((this->Nodes->idx_get(this->Index - 1) - this->Nodes->idx_get(this->Index)));
            }
            else
            {
                this->MoveTentacles(value - this->outwards * 190.f);
            }
        }
    }
    else
    {
        bool entity = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<FinalBoss> >() != nullptr;
        this->player = Monocle::Entity::get_Scene()->get_Tracker()->GetEntity<System::SharedPtr<Player> >();
        if (!entity && this->player != nullptr && this->Index < this->Nodes->get_Count() - 1)
        {
            Microsoft::Xna::Framework::Vector2 value2 = this->p = Calc::ClosestPointOnLine(this->Nodes->idx_get(this->Index), this->Nodes->idx_get(this->Index) + this->outwards * 10000.f, this->player->get_Center());
            if ((this->Nodes->idx_get(this->Index) - value2).Length() < this->fearDistance)
            {
                this->Retreat();
            }
        }
        if (this->Index > 0)
        {
            this->ease = Calc::Approach(this->ease, 1.f, (float)((this->Index == this->Nodes->get_Count() - 1) ? 2 : 1) * Engine::get_DeltaTime());
            this->outwards = Calc::AngleToVector(Calc::AngleLerp(Calc::Angle(this->lastOutwards), Calc::Angle((this->Nodes->idx_get(this->Index - 1) - this->Nodes->idx_get(this->Index))), Ease::QuadOut(this->ease)), 1.f);
            float num = 0.f;
            for (int32_t i = 0; i < this->tentacleCount; i++)
            {
                Microsoft::Xna::Framework::Vector2 vector = this->TargetTentaclePosition(this->tentacles[i], this->Nodes->idx_get(this->Index), num);
                if (this->tentacles[i].LerpPercent < 1.f)
                {
                    System::ArrayPtr<ReflectionTentacles::Tentacle> array = this->tentacles;
                    int32_t num2 = i;
                    array[num2].LerpPercent = array[num2].LerpPercent + Engine::get_DeltaTime() / this->tentacles[i].LerpDuration;
                    this->tentacles[i].Position = Microsoft::Xna::Framework::Vector2::Lerp(this->tentacles[i].LerpPositionFrom, vector, Ease::CubeInOut(this->tentacles[i].LerpPercent));
                }
                else
                {
                    System::ArrayPtr<ReflectionTentacles::Tentacle> array2 = this->tentacles;
                    int32_t num3 = i;
                    array2[num3].Position = array2[num3].Position + (vector - this->tentacles[i].Position) * (1.f - (float)System::Math::Pow((double)(0.1f * this->tentacles[i].Approach), (double)Engine::get_DeltaTime()));
                }
                num += this->tentacles[i].Width;
            }
        }
        else
        {
            this->MoveTentacles(this->Nodes->idx_get(this->Index));
        }
    }
    if (this->Index == this->Nodes->get_Count() - 1)
    {
        Microsoft::Xna::Framework::Color color = this->color * (1.f - this->ease);
        for (int32_t j = 0; j < this->vertices->get_Length(); j++)
        {
            this->vertices[j].Color = color;
        }
    }
    this->UpdateVertices();
}

void ReflectionTentacles::MoveTentacles(Microsoft::Xna::Framework::Vector2 pos)
{
    float num = 0.f;
    for (int32_t i = 0; i < this->tentacleCount; i++)
    {
        Microsoft::Xna::Framework::Vector2 value = this->TargetTentaclePosition(this->tentacles[i], pos, num);
        System::ArrayPtr<ReflectionTentacles::Tentacle> array = this->tentacles;
        int32_t num2 = i;
        array[num2].Position = array[num2].Position + (value - this->tentacles[i].Position) * (1.f - (float)System::Math::Pow((double)(0.1f * this->tentacles[i].Approach), (double)Engine::get_DeltaTime()));
        num += this->tentacles[i].Width;
    }
}

void ReflectionTentacles::SnapTentacles()
{
    float num = 0.f;
    for (int32_t i = 0; i < this->tentacleCount; i++)
    {
        this->tentacles[i].LerpPercent = 1.f;
        this->tentacles[i].Position = this->TargetTentaclePosition(this->tentacles[i], this->Nodes->idx_get(this->Index), num);
        num += this->tentacles[i].Width;
    }
}

void ReflectionTentacles::UpdateVertices()
{
    Microsoft::Xna::Framework::Vector2 value = -Calc::Perpendicular(this->outwards);
    int32_t num = 0;
    for (int32_t i = 0; i < this->tentacleCount; i++)
    {
        Microsoft::Xna::Framework::Vector2 position = this->tentacles[i].Position;
        Microsoft::Xna::Framework::Vector2 vector = value * (this->tentacles[i].Width * 0.5f + 2.f);
        System::ArrayPtr<System::SharedPtr<MTexture>> array = this->arms->idx_get(this->tentacles[i].TexIndex);
        this->Quad(System::Ref(num), position + vector, position + vector * 1.5f - this->outwards * 240.f, position - vector * 1.5f - this->outwards * 240.f, position - vector, this->fillers->idx_get(this->tentacles[i].FillerTexIndex));
        Microsoft::Xna::Framework::Vector2 value2 = position;
        Microsoft::Xna::Framework::Vector2 value3 = vector;
        float num2 = this->tentacles[i].Length / 10.f;
        num2 += Calc::YoYo(this->tentacles[i].LerpPercent) * 6.f;
        for (int32_t j = 1; j <= 10; j++)
        {
            float num3 = (float)j / 10.f;
            float num4 = Monocle::Entity::get_Scene()->TimeActive * this->tentacles[i].WaveOffset * (float)System::Math::Pow(1.100000023841858, (double)j) * 2.f;
            float num5 = this->tentacles[i].WaveOffset * 3.f + (float)j * 0.05f;
            float scaleFactor = 2.f + 4.f * num3;
            Microsoft::Xna::Framework::Vector2 value4 = value * (float)System::Math::Sin((double)(num4 + num5)) * scaleFactor;
            Microsoft::Xna::Framework::Vector2 vector2 = value2 + this->outwards * num2 + value4;
            Microsoft::Xna::Framework::Vector2 vector3 = vector * (1.f - num3);
            this->Quad(System::Ref(num), vector2 - vector3, value2 - value3, value2 + value3, vector2 + vector3, array[j - 1]);
            value2 = vector2;
            value3 = vector3;
        }
    }
    this->vertexCount = num;
}

void ReflectionTentacles::Quad(int32_t& n, Microsoft::Xna::Framework::Vector2 a, Microsoft::Xna::Framework::Vector2 b, Microsoft::Xna::Framework::Vector2 c, Microsoft::Xna::Framework::Vector2 d, System::SharedPtr<Monocle::MTexture> subtexture /* = nullptr*/)
{
    if (subtexture == nullptr)
    {
        subtexture = GFX::Game->idx_get(u"util/pixel");
    }
    float num = 1.f / (float)subtexture->get_Texture()->Texture->get_Width();
    float num2 = 1.f / (float)subtexture->get_Texture()->Texture->get_Height();
    Microsoft::Xna::Framework::Vector2 textureCoordinate((float)subtexture->get_ClipRect().get_Left() * num, (float)subtexture->get_ClipRect().get_Top() * num2);
    Microsoft::Xna::Framework::Vector2 textureCoordinate2((float)subtexture->get_ClipRect().get_Right() * num, (float)subtexture->get_ClipRect().get_Top() * num2);
    Microsoft::Xna::Framework::Vector2 textureCoordinate3((float)subtexture->get_ClipRect().get_Left() * num, (float)subtexture->get_ClipRect().get_Bottom() * num2);
    Microsoft::Xna::Framework::Vector2 textureCoordinate4((float)subtexture->get_ClipRect().get_Right() * num, (float)subtexture->get_ClipRect().get_Bottom() * num2);
    this->vertices[n].Position = Microsoft::Xna::Framework::Vector3(a, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> array = this->vertices;
    int32_t num3 = n;
    n = num3 + 1;
    array[num3].TextureCoordinate = textureCoordinate;
    this->vertices[n].Position = Microsoft::Xna::Framework::Vector3(b, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> array2 = this->vertices;
    num3 = n;
    n = num3 + 1;
    array2[num3].TextureCoordinate = textureCoordinate2;
    this->vertices[n].Position = Microsoft::Xna::Framework::Vector3(d, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> array3 = this->vertices;
    num3 = n;
    n = num3 + 1;
    array3[num3].TextureCoordinate = textureCoordinate3;
    this->vertices[n].Position = Microsoft::Xna::Framework::Vector3(d, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> array4 = this->vertices;
    num3 = n;
    n = num3 + 1;
    array4[num3].TextureCoordinate = textureCoordinate3;
    this->vertices[n].Position = Microsoft::Xna::Framework::Vector3(b, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> array5 = this->vertices;
    num3 = n;
    n = num3 + 1;
    array5[num3].TextureCoordinate = textureCoordinate2;
    this->vertices[n].Position = Microsoft::Xna::Framework::Vector3(c, 0.f);
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture> array6 = this->vertices;
    num3 = n;
    n = num3 + 1;
    array6[num3].TextureCoordinate = textureCoordinate4;
}

void ReflectionTentacles::Render()
{
    if (this->vertexCount > 0)
    {
        GameplayRenderer::End();
        Engine::get_Graphics()->get_GraphicsDevice()->get_Textures()->idx_set(0, this->arms->idx_get(0)[0]->get_Texture()->Texture);
        GFX::DrawVertices<Microsoft::Xna::Framework::Graphics::VertexPositionColorTexture>((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Camera->Matrix, this->vertices, this->vertexCount, GFX::FxTexture, nullptr);
        GameplayRenderer::Begin();
    }
}

ReflectionTentacles::~ReflectionTentacles()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ReflectionTentacles::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ReflectionTentacles::Nodes", this->Nodes);
    result.Add("Celeste::ReflectionTentacles::outwards", this->outwards);
    result.Add("Celeste::ReflectionTentacles::lastOutwards", this->lastOutwards);
    result.Add("Celeste::ReflectionTentacles::p", this->p);
    result.Add("Celeste::ReflectionTentacles::player", this->player);
    result.Add("Celeste::ReflectionTentacles::tentacles", this->tentacles);
    result.Add("Celeste::ReflectionTentacles::vertices", this->vertices);
    result.Add("Celeste::ReflectionTentacles::color", this->color);
    result.Add("Celeste::ReflectionTentacles::arms", this->arms);
    result.Add("Celeste::ReflectionTentacles::fillers", this->fillers);
}
#endif

} // namespace Celeste
