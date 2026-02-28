#pragma once

#include <system/setters_wrap.h>
#include <system/scope_guard.h>
#include <system/details/pointer_collection_helpers.h>

#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Engine.h"

namespace Monocle {

// Token: 0x020000F5 RID: 245
template<typename T>
class Spritesheet : public Image
{
    typedef Spritesheet<T> ThisType;
    typedef Image BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_TEMPLATE_CLASS(ThisType, ThisTypeBaseTypesInfo);
    
    template<typename FT0> friend class Spritesheet;
    
private:

    class Animation : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Animation ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_TEMPLATE_CLASS(ThisType, ThisTypeBaseTypesInfo);
        
        template<typename FT0> friend class Spritesheet;
        
    public:
    
        float Delay;
        System::ArrayPtr<int32_t> Frames;
        bool Loop;
        
        Animation() : Delay(0), Loop(false)
        {
        }
        
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override
        {
            System::Object::GetSharedMembers(result);
            
            result.Add("Monocle::Spritesheet::Animation::Frames", this->Frames);
        }
        #endif
        
        
        
    };
    
    
public:

    System::ArrayPtr<System::SharedPtr<MTexture>> get_Frames()
    {
        return pr_Frames;
    }
    
    bool get_Animating()
    {
        return pr_Animating;
    }
    
    T get_CurrentAnimationID()
    {
        return pr_CurrentAnimationID;
    }
    
    int32_t get_CurrentAnimationFrame()
    {
        return pr_CurrentAnimationFrame;
    }
    
    float get_Width() override
    {
        if (this->get_Frames()->get_Length() != 0)
        {
            return (float)this->get_Frames()[0]->get_Width();
        }
        return 0.f;
    }
    
    float get_Height() override
    {
        if (this->get_Frames()->get_Length() != 0)
        {
            return (float)this->get_Frames()[0]->get_Height();
        }
        return 0.f;
    }
    
    int32_t CurrentFrame;
    float Rate;
    bool UseRawDeltaTime;
    System::Action<T> OnFinish;
    System::Action<T> OnLoop;
    System::Action<T> OnAnimate;
    
    Spritesheet(System::SharedPtr<MTexture> texture, int32_t frameWidth, int32_t frameHeight, int32_t frameSep = 0)
        : Image(texture, true), pr_Animating(false), pr_CurrentAnimationID(T()), pr_CurrentAnimationFrame(0)
        , CurrentFrame(0), Rate(1.f), UseRawDeltaTime(false), animationTimer(0), played(false)
    {
        //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
        System::Details::ThisProtector __local_self_ref(this);
        //---------------------------------------------------------Self Reference
        
        this->SetFrames(texture, frameWidth, frameHeight, frameSep);
        this->animations = System::MakeObject<System::Collections::Generic::Dictionary<T, Animation>>();
    }
    
    void SetFrames(System::SharedPtr<MTexture> texture, int32_t frameWidth, int32_t frameHeight, int32_t frameSep = 0)
    {
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<MTexture>>> list = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<MTexture>>>();
        int32_t i = 0;
        int32_t j = 0;
        while (j <= texture->get_Height() - frameHeight)
        {
            while (i <= texture->get_Width() - frameWidth)
            {
                list->Add(texture->GetSubtexture(i, j, frameWidth, frameHeight, nullptr));
                i += frameWidth + frameSep;
            }
            j += frameHeight + frameSep;
            i = 0;
        }
        this->set_Frames(list->ToArray());
    }
    
    void Update() override
    {
        if (this->get_Animating() && this->currentAnimation.Delay > 0.f)
        {
            if (this->UseRawDeltaTime)
            {
                this->animationTimer += Engine::get_RawDeltaTime() * this->Rate;
            }
            else
            {
                this->animationTimer += Engine::get_DeltaTime() * this->Rate;
            }
            if (System::Math::Abs(this->animationTimer) >= this->currentAnimation.Delay)
            {
                System::setter_add_wrap(static_cast<Spritesheet<T>*>(this), &Spritesheet<T>::get_CurrentAnimationFrame, &Spritesheet<T>::set_CurrentAnimationFrame, System::Math::Sign(this->animationTimer));
                this->animationTimer -= (float)System::Math::Sign(this->animationTimer) * this->currentAnimation.Delay;
                if (this->get_CurrentAnimationFrame() < 0 || this->get_CurrentAnimationFrame() >= this->currentAnimation.Frames->get_Length())
                {
                    if (this->currentAnimation.Loop)
                    {
                        System::setter_sub_wrap(static_cast<Spritesheet<T>*>(this), &Spritesheet<T>::get_CurrentAnimationFrame, &Spritesheet<T>::set_CurrentAnimationFrame, System::Math::Sign(this->get_CurrentAnimationFrame()) * this->currentAnimation.Frames->get_Length());
                        this->CurrentFrame = this->currentAnimation.Frames[this->get_CurrentAnimationFrame()];
                        if (this->OnAnimate != nullptr)
                        {
                            this->OnAnimate(this->get_CurrentAnimationID());
                        }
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
                            this->set_CurrentAnimationFrame(this->currentAnimation.Frames->get_Length() - 1);
                        }
                        this->set_Animating(false);
                        this->animationTimer = 0.f;
                        if (this->OnFinish != nullptr)
                        {
                            this->OnFinish(this->get_CurrentAnimationID());
                            return;
                        }
                    }
                }
                else
                {
                    this->CurrentFrame = this->currentAnimation.Frames[this->get_CurrentAnimationFrame()];
                    if (this->OnAnimate != nullptr)
                    {
                        this->OnAnimate(this->get_CurrentAnimationID());
                    }
                }
            }
        }
    }
    
    void Render() override
    {
        this->Texture = this->get_Frames()[this->CurrentFrame];
        Monocle::Image::Render();
    }
    
    void Add(T id, bool loop, float delay, const System::ArrayPtr<int32_t>& frames)
    {
        this->animations->idx_set(id, [&]{ auto tmp_0 = Animation(); tmp_0.Delay = delay; tmp_0.Frames = frames; tmp_0.Loop = loop; return tmp_0; }());
    }
    
    void Add(T id, float delay, const System::ArrayPtr<int32_t>& frames)
    {
        this->Add(id, true, delay, frames);
    }
    
    void Add(T id, int32_t frame)
    {
        this->Add(id, false, 0.f, System::MakeArray<int32_t>({frame}));
    }
    
    void ClearAnimations()
    {
        this->animations->Clear();
    }
    
    bool IsPlaying(T id)
    {
        if (!this->played)
        {
            return false;
        }
        if (System::ObjectExt::UnknownIsNull(this->get_CurrentAnimationID()))
        {
            return System::ObjectExt::UnknownIsNull(id);
        }
        T currentAnimationID = this->get_CurrentAnimationID();
        return System::ObjectExt::Equals(currentAnimationID, id);
    }
    
    void Play(T id, bool restart = false)
    {
        if (!this->IsPlaying(id) || restart)
        {
            this->set_CurrentAnimationID(id);
            this->currentAnimation = this->animations->idx_get(id);
            this->animationTimer = 0.f;
            this->set_CurrentAnimationFrame(0);
            this->played = true;
            this->set_Animating((this->currentAnimation.Frames->get_Length() > 1));
            this->CurrentFrame = this->currentAnimation.Frames[0];
        }
    }
    
    void Reverse(T id, bool restart = false)
    {
        this->Play(id, restart);
        if (this->Rate > 0.f)
        {
            this->Rate *= -1.f;
        }
    }
    
    void Stop()
    {
        this->set_Animating(false);
        this->played = false;
    }
    
    void SetTemplateWeakPtr(uint32_t argument) override
    {
        switch (argument)
        {
            case 0:
                System::Details::CollectionHelpers::SetWeakPointer(0, OnFinish);
                System::Details::CollectionHelpers::SetWeakPointer(0, OnLoop);
                System::Details::CollectionHelpers::SetWeakPointer(0, OnAnimate);
                System::Details::CollectionHelpers::SetWeakPointer(0, animations);
                System::Details::CollectionHelpers::SetWeakPointer(0, currentAnimation);
                break;
                
        }
    }
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override
    {
        Image::GetSharedMembers(result);
        
        result.Add("Monocle::Spritesheet::OnFinish", this->OnFinish);
        result.Add("Monocle::Spritesheet::OnLoop", this->OnLoop);
        result.Add("Monocle::Spritesheet::OnAnimate", this->OnAnimate);
        result.Add("Monocle::Spritesheet::pr_Frames", this->pr_Frames);
        result.Add("Monocle::Spritesheet::pr_CurrentAnimationID", this->pr_CurrentAnimationID);
        result.Add("Monocle::Spritesheet::animations", this->animations);
        result.Add("Monocle::Spritesheet::currentAnimation", this->currentAnimation);
    }
    #endif
    
    
    
private:

    System::ArrayPtr<System::SharedPtr<MTexture>> pr_Frames;
    
    void set_Frames(System::ArrayPtr<System::SharedPtr<MTexture>> value)
    {
        pr_Frames = value;
    }
    
    bool pr_Animating;
    
    void set_Animating(bool value)
    {
        pr_Animating = value;
    }
    
    T pr_CurrentAnimationID;
    
    void set_CurrentAnimationID(T value)
    {
        pr_CurrentAnimationID = value;
    }
    
    int32_t pr_CurrentAnimationFrame;
    
    void set_CurrentAnimationFrame(int32_t value)
    {
        pr_CurrentAnimationFrame = value;
    }
    
    System::SharedPtr<System::Collections::Generic::Dictionary<T, Animation>> animations;
    Animation currentAnimation;
    float animationTimer;
    bool played;
    
};

} // namespace Monocle


