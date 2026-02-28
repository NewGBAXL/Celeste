#include "Monocle/Sprite.h"

#include <system/text/string_builder.h>
#include <system/string_extra.h>
#include <system/string_comparer.h>
#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator_ng.h>

#include "Monocle/VirtualTexture.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Draw.h"
#include "Monocle/Chooser.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(1622030886u, ::Monocle::Sprite::Animation, ThisTypeBaseTypesInfo);

Sprite::Animation::Animation() : Delay(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Sprite::Animation::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::Sprite::Animation::Frames", this->Frames);
    result.Add("Monocle::Sprite::Animation::Goto", this->Goto);
}
#endif


RTTI_INFO_IMPL_HASH(2510518398u, ::Monocle::Sprite, ThisTypeBaseTypesInfo);

Microsoft::Xna::Framework::Vector2 Sprite::get_Center()
{
    return Microsoft::Xna::Framework::Vector2(this->get_Width() / 2.f, this->get_Height() / 2.f);
}

bool Sprite::get_Animating()
{
    return pr_Animating;
}

void Sprite::set_Animating(bool value)
{
    pr_Animating = value;
}

System::String Sprite::get_CurrentAnimationID()
{
    return pr_CurrentAnimationID;
}

void Sprite::set_CurrentAnimationID(System::String value)
{
    pr_CurrentAnimationID = value;
}

System::String Sprite::get_LastAnimationID()
{
    return pr_LastAnimationID;
}

void Sprite::set_LastAnimationID(System::String value)
{
    pr_LastAnimationID = value;
}

int32_t Sprite::get_CurrentAnimationFrame()
{
    return pr_CurrentAnimationFrame;
}

void Sprite::set_CurrentAnimationFrame(int32_t value)
{
    pr_CurrentAnimationFrame = value;
}

int32_t Sprite::get_CurrentAnimationTotalFrames()
{
    if (this->currentAnimation != nullptr)
    {
        return this->currentAnimation->Frames->get_Length();
    }
    return 0;
}

float Sprite::get_Width()
{
    return (float)this->width;
}

float Sprite::get_Height()
{
    return (float)this->height;
}

Sprite::Sprite(System::SharedPtr<Atlas> atlas, System::String path) : Image(nullptr, true), pr_Animating(false)
    , pr_CurrentAnimationFrame(0), Rate(1.f), UseRawDeltaTime(false), animationTimer(0), width(0), height(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->atlas = atlas;
    this->Path = path;
    this->animations = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Sprite::Animation>>>(System::StringComparer::get_OrdinalIgnoreCase());
    this->set_CurrentAnimationID(u"");
}

void Sprite::Reset(System::SharedPtr<Atlas> atlas, System::String path)
{
    this->atlas = atlas;
    this->Path = path;
    this->animations = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Sprite::Animation>>>(System::StringComparer::get_OrdinalIgnoreCase());
    this->currentAnimation.reset();
    this->set_CurrentAnimationID(u"");
    this->OnFinish = nullptr;
    this->OnLoop = nullptr;
    this->OnFrameChange = nullptr;
    this->OnChange = nullptr;
    this->set_Animating(false);
}

System::SharedPtr<MTexture> Sprite::GetFrame(System::String animation, int32_t frame)
{
    return this->animations->idx_get(animation)->Frames[frame];
}

void Sprite::Update()
{
    if (this->get_Animating())
    {
        if (this->UseRawDeltaTime)
        {
            this->animationTimer += Engine::get_RawDeltaTime() * this->Rate;
        }
        else
        {
            this->animationTimer += Engine::get_DeltaTime() * this->Rate;
        }
        if (System::Math::Abs(this->animationTimer) >= this->currentAnimation->Delay)
        {
            System::setter_add_wrap(static_cast<Sprite*>(this), &Sprite::get_CurrentAnimationFrame, &Sprite::set_CurrentAnimationFrame, System::Math::Sign(this->animationTimer));
            this->animationTimer -= (float)System::Math::Sign(this->animationTimer) * this->currentAnimation->Delay;
            if (this->get_CurrentAnimationFrame() < 0 || this->get_CurrentAnimationFrame() >= this->currentAnimation->Frames->get_Length())
            {
                System::String currentAnimationID = this->get_CurrentAnimationID();
                if (this->OnLastFrame != nullptr)
                {
                    this->OnLastFrame(this->get_CurrentAnimationID());
                }
                if (currentAnimationID == this->get_CurrentAnimationID())
                {
                    if (this->currentAnimation->Goto != nullptr)
                    {
                        this->set_CurrentAnimationID(this->currentAnimation->Goto->Choose());
                        if (this->OnChange != nullptr)
                        {
                            this->OnChange(this->get_LastAnimationID(), this->get_CurrentAnimationID());
                        }
                        this->set_LastAnimationID(this->get_CurrentAnimationID());
                        this->currentAnimation = this->animations->idx_get(this->get_LastAnimationID());
                        if (this->get_CurrentAnimationFrame() < 0)
                        {
                            this->set_CurrentAnimationFrame(this->currentAnimation->Frames->get_Length() - 1);
                        }
                        else
                        {
                            this->set_CurrentAnimationFrame(0);
                        }
                        this->SetFrame(this->currentAnimation->Frames[this->get_CurrentAnimationFrame()]);
                        if (this->OnLoop != nullptr)
                        {
                            this->OnLoop(this->get_CurrentAnimationID());
                            return;
                        }
                    }
                    else
                    {
                        if (this->get_CurrentAnimationFrame() < 0)
                        {
                            this->set_CurrentAnimationFrame(0);
                        }
                        else
                        {
                            this->set_CurrentAnimationFrame(this->currentAnimation->Frames->get_Length() - 1);
                        }
                        this->set_Animating(false);
                        System::String currentAnimationID2 = this->get_CurrentAnimationID();
                        this->set_CurrentAnimationID(u"");
                        this->currentAnimation.reset();
                        this->animationTimer = 0.f;
                        if (this->OnFinish != nullptr)
                        {
                            this->OnFinish(currentAnimationID2);
                            return;
                        }
                    }
                }
            }
            else
            {
                this->SetFrame(this->currentAnimation->Frames[this->get_CurrentAnimationFrame()]);
            }
        }
    }
}

void Sprite::SetFrame(System::SharedPtr<MTexture> texture)
{
    if (texture == this->Texture)
    {
        return;
    }
    this->Texture = texture;
    if (this->width == 0)
    {
        this->width = texture->get_Width();
    }
    if (this->height == 0)
    {
        this->height = texture->get_Height();
    }
    if (this->Justify != nullptr)
    {
        this->Origin = Microsoft::Xna::Framework::Vector2((float)this->Texture->get_Width() * this->Justify.get_Value().X, (float)this->Texture->get_Height() * this->Justify.get_Value().Y);
    }
    if (this->OnFrameChange != nullptr)
    {
        this->OnFrameChange(this->get_CurrentAnimationID());
    }
}

void Sprite::SetAnimationFrame(int32_t frame)
{
    this->animationTimer = 0.f;
    this->set_CurrentAnimationFrame(frame % this->currentAnimation->Frames->get_Length());
    this->SetFrame(this->currentAnimation->Frames[this->get_CurrentAnimationFrame()]);
}

void Sprite::AddLoop(System::String id, System::String path, float delay)
{
    this->animations->idx_set(id, [&]{ auto tmp_0 = System::MakeObject<Sprite::Animation>(); tmp_0->Delay = delay; tmp_0->Frames = this->GetFrames(path, nullptr); tmp_0->Goto = System::MakeObject<Chooser<System::String>>(id, 1.f); return tmp_0; }());
}

void Sprite::AddLoop(System::String id, System::String path, float delay, const System::ArrayPtr<int32_t>& frames)
{
    this->animations->idx_set(id, [&]{ auto tmp_1 = System::MakeObject<Sprite::Animation>(); tmp_1->Delay = delay; tmp_1->Frames = this->GetFrames(path, frames); tmp_1->Goto = System::MakeObject<Chooser<System::String>>(id, 1.f); return tmp_1; }());
}

void Sprite::AddLoop(System::String id, float delay, const System::ArrayPtr<System::SharedPtr<MTexture>>& frames)
{
    this->animations->idx_set(id, [&]{ auto tmp_2 = System::MakeObject<Sprite::Animation>(); tmp_2->Delay = delay; tmp_2->Frames = frames; tmp_2->Goto = System::MakeObject<Chooser<System::String>>(id, 1.f); return tmp_2; }());
}

void Sprite::Add(System::String id, System::String path)
{
    this->animations->idx_set(id, [&]{ auto tmp_3 = System::MakeObject<Sprite::Animation>(); tmp_3->Delay = 0.f; tmp_3->Frames = this->GetFrames(path, nullptr); tmp_3->Goto = nullptr; return tmp_3; }());
}

void Sprite::Add(System::String id, System::String path, float delay)
{
    this->animations->idx_set(id, [&]{ auto tmp_4 = System::MakeObject<Sprite::Animation>(); tmp_4->Delay = delay; tmp_4->Frames = this->GetFrames(path, nullptr); tmp_4->Goto = nullptr; return tmp_4; }());
}

void Sprite::Add(System::String id, System::String path, float delay, const System::ArrayPtr<int32_t>& frames)
{
    this->animations->idx_set(id, [&]{ auto tmp_5 = System::MakeObject<Sprite::Animation>(); tmp_5->Delay = delay; tmp_5->Frames = this->GetFrames(path, frames); tmp_5->Goto = nullptr; return tmp_5; }());
}

void Sprite::Add(System::String id, System::String path, float delay, System::String into)
{
    this->animations->idx_set(id, [&]{ auto tmp_6 = System::MakeObject<Sprite::Animation>(); tmp_6->Delay = delay; tmp_6->Frames = this->GetFrames(path, nullptr); tmp_6->Goto = Chooser<System::String>::FromString<System::String>(into); return tmp_6; }());
}

void Sprite::Add(System::String id, System::String path, float delay, System::SharedPtr<Chooser<System::String>> into)
{
    this->animations->idx_set(id, [&]{ auto tmp_7 = System::MakeObject<Sprite::Animation>(); tmp_7->Delay = delay; tmp_7->Frames = this->GetFrames(path, nullptr); tmp_7->Goto = into; return tmp_7; }());
}

void Sprite::Add(System::String id, System::String path, float delay, System::String into, const System::ArrayPtr<int32_t>& frames)
{
    this->animations->idx_set(id, [&]{ auto tmp_8 = System::MakeObject<Sprite::Animation>(); tmp_8->Delay = delay; tmp_8->Frames = this->GetFrames(path, frames); tmp_8->Goto = Chooser<System::String>::FromString<System::String>(into); return tmp_8; }());
}

void Sprite::Add(System::String id, float delay, System::String into, const System::ArrayPtr<System::SharedPtr<MTexture>>& frames)
{
    this->animations->idx_set(id, [&]{ auto tmp_9 = System::MakeObject<Sprite::Animation>(); tmp_9->Delay = delay; tmp_9->Frames = frames; tmp_9->Goto = Chooser<System::String>::FromString<System::String>(into); return tmp_9; }());
}

void Sprite::Add(System::String id, System::String path, float delay, System::SharedPtr<Chooser<System::String>> into, const System::ArrayPtr<int32_t>& frames)
{
    this->animations->idx_set(id, [&]{ auto tmp_10 = System::MakeObject<Sprite::Animation>(); tmp_10->Delay = delay; tmp_10->Frames = this->GetFrames(path, frames); tmp_10->Goto = into; return tmp_10; }());
}

System::ArrayPtr<System::SharedPtr<MTexture>> Sprite::GetFrames(System::String path, System::ArrayPtr<int32_t> frames /* = nullptr*/)
{
    System::ArrayPtr<System::SharedPtr<MTexture>> array;
    if (frames == nullptr || frames->get_Length() == 0)
    {
        array = this->atlas->GetAtlasSubtextures(this->Path + path)->ToArray();
    }
    else
    {
        System::String text = this->Path + path;
        System::ArrayPtr<System::SharedPtr<MTexture>> array2 = System::MakeArray<System::SharedPtr<Monocle::MTexture>>(frames->get_Length());
        for (int32_t i = 0; i < frames->get_Length(); i++)
        {
            System::SharedPtr<MTexture> atlasSubtexturesAt = this->atlas->GetAtlasSubtexturesAt(text, frames[i]);
            if (atlasSubtexturesAt == nullptr)
            {
                throw System::Exception(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(u"Can't find sprite "), System::ExplicitCast<System::Object>(text), System::ExplicitCast<System::Object>(u" with index "), System::ExplicitCast<System::Object>(frames[i])})));
            }
            array2[i] = atlasSubtexturesAt;
        }
        array = array2;
    }
    this->width = System::Math::Max(array[0]->get_Width(), this->width);
    this->height = System::Math::Max(array[0]->get_Height(), this->height);
    return array;
}

void Sprite::ClearAnimations()
{
    this->animations->Clear();
}

void Sprite::Play(System::String id, bool restart /* = false*/, bool randomizeFrame /* = false*/)
{
    if (this->get_CurrentAnimationID() != id || restart)
    {
        if (this->OnChange != nullptr)
        {
            this->OnChange(this->get_LastAnimationID(), id);
        }
        this->set_CurrentAnimationID(id);
        this->set_LastAnimationID(id);
        this->currentAnimation = this->animations->idx_get(id);
        this->set_Animating((this->currentAnimation->Delay > 0.f));
        if (randomizeFrame)
        {
            this->animationTimer = Calc::NextFloat(Calc::Random, this->currentAnimation->Delay);
            this->set_CurrentAnimationFrame(Calc::Random->Next(this->currentAnimation->Frames->get_Length()));
        }
        else
        {
            this->animationTimer = 0.f;
            this->set_CurrentAnimationFrame(0);
        }
        this->SetFrame(this->currentAnimation->Frames[this->get_CurrentAnimationFrame()]);
    }
}

void Sprite::PlayOffset(System::String id, float offset, bool restart /* = false*/)
{
    if (this->get_CurrentAnimationID() != id || restart)
    {
        if (this->OnChange != nullptr)
        {
            this->OnChange(this->get_LastAnimationID(), id);
        }
        this->set_CurrentAnimationID(id);
        this->set_LastAnimationID(id);
        this->currentAnimation = this->animations->idx_get(id);
        if (this->currentAnimation->Delay > 0.f)
        {
            this->set_Animating(true);
            float num = this->currentAnimation->Delay * (float)this->currentAnimation->Frames->get_Length() * offset;
            this->set_CurrentAnimationFrame(0);
            while (num >= this->currentAnimation->Delay)
            {
                int32_t currentAnimationFrame = this->get_CurrentAnimationFrame();
                this->set_CurrentAnimationFrame(currentAnimationFrame + 1);
                num -= this->currentAnimation->Delay;
            }
            System::setter_mod_wrap(static_cast<Sprite*>(this), &Sprite::get_CurrentAnimationFrame, &Sprite::set_CurrentAnimationFrame, this->currentAnimation->Frames->get_Length());
            this->animationTimer = num;
            this->SetFrame(this->currentAnimation->Frames[this->get_CurrentAnimationFrame()]);
            return;
        }
        this->animationTimer = 0.f;
        this->set_Animating(false);
        this->set_CurrentAnimationFrame(0);
        this->SetFrame(this->currentAnimation->Frames[0]);
    }
}

System::SharedPtr<System::Collections::IEnumerator> Sprite::PlayRoutine(System::String id, bool restart /* = false*/)
{
    this->Play(id, restart, false);
    return this->PlayUtil();
}

System::SharedPtr<System::Collections::IEnumerator> Sprite::ReverseRoutine(System::String id, bool restart /* = false*/)
{
    this->Reverse(id, restart);
    return this->PlayUtil();
}

System::SharedPtr<System::Collections::IEnumerator> Sprite::PlayUtil()
{
    while (this->get_Animating())
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void Sprite::Reverse(System::String id, bool restart /* = false*/)
{
    this->Play(id, restart, false);
    if (this->Rate > 0.f)
    {
        this->Rate *= -1.f;
    }
}

bool Sprite::Has(System::String id)
{
    return id != nullptr && this->animations->ContainsKey(id);
}

void Sprite::Stop()
{
    this->set_Animating(false);
    this->currentAnimation.reset();
    this->set_CurrentAnimationID(u"");
}

Sprite::Sprite() : Image(nullptr, true), pr_Animating(false), pr_CurrentAnimationFrame(0), Rate(1.f)
    , UseRawDeltaTime(false), animationTimer(0), width(0), height(0)
{
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(Sprite, CODEPORTING_ARGS(), CODEPORTING_ARGS());

System::SharedPtr<Sprite> Sprite::CreateClone()
{
    return this->CloneInto(Sprite::MakeObject());
}

System::SharedPtr<Sprite> Sprite::CloneInto(System::SharedPtr<Sprite> clone)
{
    clone->Texture = this->Texture;
    clone->Position = this->Position;
    clone->Justify = this->Justify;
    clone->Origin = this->Origin;
    clone->animations = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Sprite::Animation>>>(this->animations, System::StringComparer::get_OrdinalIgnoreCase());
    clone->currentAnimation = this->currentAnimation;
    clone->animationTimer = this->animationTimer;
    clone->width = this->width;
    clone->height = this->height;
    clone->set_Animating(this->get_Animating());
    clone->set_CurrentAnimationID(this->get_CurrentAnimationID());
    clone->set_LastAnimationID(this->get_LastAnimationID());
    clone->set_CurrentAnimationFrame(this->get_CurrentAnimationFrame());
    return clone;
}

void Sprite::DrawSubrect(Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Rectangle rectangle)
{
    if (this->Texture != nullptr)
    {
        Microsoft::Xna::Framework::Rectangle relativeRect = this->Texture->GetRelativeRect(rectangle);
        Microsoft::Xna::Framework::Vector2 value(-System::Math::Min((float)rectangle.X - this->Texture->get_DrawOffset().X, 0.f), -System::Math::Min((float)rectangle.Y - this->Texture->get_DrawOffset().Y, 0.f));
        Draw::get_SpriteBatch()->Draw(this->Texture->get_Texture()->Texture, Monocle::Image::get_RenderPosition() + offset, System::Nullable<Microsoft::Xna::Framework::Rectangle>(relativeRect), this->Color, this->Rotation, this->Origin - value, this->Scale, this->Effects, 0.f);
    }
}

void Sprite::LogAnimations()
{
    System::SharedPtr<System::Text::StringBuilder> stringBuilder = System::MakeObject<System::Text::StringBuilder>();
    
    {
        auto keyValuePair_enumerator = (this->animations)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            System::SharedPtr<Sprite::Animation> value = keyValuePair.get_Value();
            stringBuilder->Append(keyValuePair.get_Key());
            stringBuilder->Append(u"\n{\n\t");
            System::SharedPtr<System::Text::StringBuilder> stringBuilder2 = stringBuilder;
            System::String separator = u"\n\t";
            System::ArrayPtr<System::SharedPtr<System::Object>> frames = System::ExplicitCast<System::Array<System::SharedPtr<System::Object>>>(value->Frames);
            stringBuilder2->Append(System::String::Join(separator, frames));
            stringBuilder->Append(u"\n}\n");
        }
    }
    Calc::Log(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(stringBuilder->ToString())}));
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Sprite::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Image::GetSharedMembers(result);
    
    result.Add("Monocle::Sprite::Justify", this->Justify);
    result.Add("Monocle::Sprite::OnFinish", this->OnFinish);
    result.Add("Monocle::Sprite::OnLoop", this->OnLoop);
    result.Add("Monocle::Sprite::OnFrameChange", this->OnFrameChange);
    result.Add("Monocle::Sprite::OnLastFrame", this->OnLastFrame);
    result.Add("Monocle::Sprite::OnChange", this->OnChange);
    result.Add("Monocle::Sprite::atlas", this->atlas);
    result.Add("Monocle::Sprite::animations", this->animations);
    result.Add("Monocle::Sprite::currentAnimation", this->currentAnimation);
}
#endif

} // namespace Monocle
