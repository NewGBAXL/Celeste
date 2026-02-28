#include "JumpthruPlatform.h"

#include <system/scope_guard.h>
#include <system/random.h>

#include "SwapBlock.h"
#include "Solid.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Entity.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"
#include "ExitBlock.h"
#include "EntityData.h"
#include "AreaData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2500461601u, ::Celeste::JumpthruPlatform, ThisTypeBaseTypesInfo);

JumpthruPlatform::JumpthruPlatform(Microsoft::Xna::Framework::Vector2 position, int32_t width, System::String overrideTexture, int32_t overrideSoundIndex /* = -1*/)
    : JumpThru(position, width, true), columns(0), overrideSoundIndex(-1)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->columns = width / 8;
    Celeste::JumpThru::set_Depth(-60);
    this->overrideTexture = overrideTexture;
    this->overrideSoundIndex = overrideSoundIndex;
}

JumpthruPlatform::JumpthruPlatform(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : JumpthruPlatform(data->Position + offset, data->Width, data->Attr(u"texture", u"default"), data->Int(u"surfaceIndex", -1))
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
}

void JumpthruPlatform::Awake(System::SharedPtr<Monocle::Scene> scene)
{
    System::String jumpthru = AreaData::Get(scene)->Jumpthru;
    if (!System::String::IsNullOrEmpty(this->overrideTexture) && !System::ObjectExt::Equals(this->overrideTexture, u"default"))
    {
        jumpthru = this->overrideTexture;
    }
    if (this->overrideSoundIndex > 0)
    {
        this->SurfaceSoundIndex = this->overrideSoundIndex;
    }
    else
    {
        System::String a = jumpthru.ToLower();
        if (!(a == u"dream"))
        {
            if (!(a == u"temple") && !(a == u"templeb"))
            {
                if (!(a == u"core"))
                {
                    if (!(a == u"wood") && !(a == u"cliffside"))
                    {
                    }
                    this->SurfaceSoundIndex = 5;
                }
                else
                {
                    this->SurfaceSoundIndex = 3;
                }
            }
            else
            {
                this->SurfaceSoundIndex = 8;
            }
        }
        else
        {
            this->SurfaceSoundIndex = 32;
        }
    }
    System::SharedPtr<MTexture> mtexture = GFX::Game->idx_get(System::String(u"objects/jumpthru/") + jumpthru);
    int32_t num = mtexture->get_Width() / 8;
    for (int32_t i = 0; i < this->columns; i++)
    {
        int32_t num2;
        int32_t num3;
        if (i == 0)
        {
            num2 = 0;
            num3 = (Monocle::Entity::CollideCheck<System::SharedPtr<Solid>,System::SharedPtr<SwapBlock>,System::SharedPtr<ExitBlock> >(this->Position + Microsoft::Xna::Framework::Vector2(-1.f, 0.f)) ? 0 : 1);
        }
        else if (i == this->columns - 1)
        {
            num2 = num - 1;
            num3 = (Monocle::Entity::CollideCheck<System::SharedPtr<Solid>,System::SharedPtr<SwapBlock>,System::SharedPtr<ExitBlock> >(this->Position + Microsoft::Xna::Framework::Vector2(1.f, 0.f)) ? 0 : 1);
        }
        else
        {
            num2 = 1 + Calc::Random->Next(num - 2);
            num3 = Calc::Choose(Calc::Random, 0, 1);
        }
        Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<Image>(mtexture->GetSubtexture(num2 * 8, num3 * 8, 8, 8, nullptr)); tmp_0->set_X((float)(i * 8)); return tmp_0; }());
    }
}

JumpthruPlatform::~JumpthruPlatform()
{
}

} // namespace Celeste
