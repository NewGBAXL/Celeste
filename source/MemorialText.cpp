#include "MemorialText.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>

#include "Tags.h"
#include "SoundSource.h"
#include "SaveData.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Ease.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Memorial.h"
#include "Level.h"
#include "Language.h"
#include "Dialog.h"
#include "Assists.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2257747122u, ::Celeste::MemorialText, ThisTypeBaseTypesInfo);

MemorialText::MemorialText(System::SharedPtr<Celeste::Memorial> memorial, bool dreamy) : Show(false), Dreamy(false)
    , index(0), alpha(0), timer(0), widestCharacter(0), firstLineLength(0), textSfxPlaying(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::AddTag(BitTag::to_Int32(Tags::HUD));
    Monocle::Entity::AddTag(BitTag::to_Int32(Tags::PauseUpdate));
    Monocle::Entity::Add(this->textSfx = System::MakeObject<SoundSource>());
    this->Dreamy = dreamy;
    this->Memorial = memorial;
    this->message = Dialog::Clean(u"memorial", nullptr);
    this->firstLineLength = this->CountToNewline(0);
    for (int32_t i = 0; i < this->message.get_Length(); i++)
    {
        float x = ActiveFont::Measure(this->message[i]).X;
        if (x > this->widestCharacter)
        {
            this->widestCharacter = x;
        }
    }
    this->widestCharacter *= 0.9f;
}

void MemorialText::Update()
{
    Monocle::Entity::Update();
    if ((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Paused)
    {
        this->textSfx->Pause();
        return;
    }
    this->timer += Engine::get_DeltaTime();
    if (!this->Show)
    {
        this->alpha = Calc::Approach(this->alpha, 0.f, Engine::get_DeltaTime());
        if (this->alpha <= 0.f)
        {
            this->index = (float)this->firstLineLength;
        }
    }
    else
    {
        this->alpha = Calc::Approach(this->alpha, 1.f, Engine::get_DeltaTime() * 2.f);
        if (this->alpha >= 1.f)
        {
            this->index = Calc::Approach(this->index, (float)this->message.get_Length(), 32.f * Engine::get_DeltaTime());
        }
    }
    if (this->Show && this->alpha >= 1.f && this->index < (float)this->message.get_Length())
    {
        if (!this->textSfxPlaying)
        {
            this->textSfxPlaying = true;
            this->textSfx->Play(this->Dreamy ? System::String(u"event:/ui/game/memorial_dream_text_loop") : System::String(u"event:/ui/game/memorial_text_loop"), nullptr, 0.f);
            this->textSfx->Param(u"end", 0.f);
        }
    }
    else if (this->textSfxPlaying)
    {
        this->textSfxPlaying = false;
        this->textSfx->Stop(true);
        this->textSfx->Param(u"end", 1.f);
    }
    this->textSfx->Resume();
}

int32_t MemorialText::CountToNewline(int32_t start)
{
    int32_t num = start;
    while (num < this->message.get_Length() && this->message[num] != u'\n')
    {
        num++;
    }
    return num - start;
}

void MemorialText::Render()
{
    if ((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->get_FrozenOrPaused() || (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Completed)
    {
        return;
    }
    if (this->index > 0.f && this->alpha > 0.f)
    {
        System::SharedPtr<Camera> camera = Monocle::Entity::SceneAs<System::SharedPtr<Level> >()->Camera;
        Microsoft::Xna::Framework::Vector2 vector((this->Memorial->get_X() - camera->get_X()) * 6.f, (this->Memorial->get_Y() - camera->get_Y()) * 6.f - 350.f - ActiveFont::get_LineHeight() * 3.3f);
        if (SaveData::Instance != nullptr && SaveData::Instance->Assists.MirrorMode)
        {
            vector.X = 1920.f - vector.X;
        }
        float num = Ease::CubeInOut(this->alpha);
        int32_t num2 = (int32_t)System::Math::Min((float)this->message.get_Length(), this->index);
        int32_t num3 = 0;
        float num4 = 64.f * (1.f - num);
        int32_t num5 = this->CountToNewline(0);
        for (int32_t i = 0; i < num2; i++)
        {
            char16_t c = this->message[i];
            if (c == u'\n')
            {
                num3 = 0;
                num5 = this->CountToNewline(i + 1);
                num4 += ActiveFont::get_LineHeight() * 1.1f;
            }
            else
            {
                float x = 1.f;
                float x2 = (float)(-(float)num5) * this->widestCharacter / 2.f + ((float)num3 + 0.5f) * this->widestCharacter;
                float num6 = 0.f;
                if (this->Dreamy && c != u' ' && c != u'-' && c != u'\n')
                {
                    c = this->message[(i + (int32_t)(System::Math::Sin((double)(this->timer * 2.f + (float)i / 8.f)) * 4.0) + this->message.get_Length()) % this->message.get_Length()];
                    num6 = (float)System::Math::Sin((double)(this->timer * 2.f + (float)i / 8.f)) * 8.f;
                    x = (float)((System::Math::Sin((double)(this->timer * 4.f + (float)i / 16.f)) < 0.0) ? -1 : 1);
                }
                ActiveFont::Draw(c, vector + Microsoft::Xna::Framework::Vector2(x2, num4 + num6), Microsoft::Xna::Framework::Vector2(0.5f, 1.f), Microsoft::Xna::Framework::Vector2(x, 1.f), Microsoft::Xna::Framework::Color::get_White() * num);
                num3++;
            }
        }
    }
}

MemorialText::~MemorialText()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void MemorialText::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::MemorialText::Memorial", this->Memorial);
    result.Add("Celeste::MemorialText::textSfx", this->textSfx);
}
#endif

} // namespace Celeste
