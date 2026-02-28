#pragma once

#include <system/nullable.h>

#include "Monocle/Image.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Rectangle;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Atlas;
template <typename> class Chooser;
class MTexture;
class SpriteData;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Monocle {

// Token: 0x020000F4 RID: 244
class Sprite : public Image
{
    typedef Sprite ThisType;
    typedef Image BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class SpriteData;
    
private:

    class Animation : public System::Object
    {
        typedef Animation ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Delay;
        System::ArrayPtr<System::SharedPtr<MTexture>> Frames;
        System::SharedPtr<Chooser<System::String>> Goto;
        
        Animation();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    Microsoft::Xna::Framework::Vector2 get_Center();
    bool get_Animating();
    System::String get_CurrentAnimationID();
    System::String get_LastAnimationID();
    int32_t get_CurrentAnimationFrame();
    int32_t get_CurrentAnimationTotalFrames();
    float get_Width() override;
    float get_Height() override;
    
    float Rate;
    bool UseRawDeltaTime;
    System::Nullable<Microsoft::Xna::Framework::Vector2> Justify;
    System::Action<System::String> OnFinish;
    System::Action<System::String> OnLoop;
    System::Action<System::String> OnFrameChange;
    System::Action<System::String> OnLastFrame;
    System::Action<System::String, System::String> OnChange;
    System::String Path;
    
    Sprite(System::SharedPtr<Atlas> atlas, System::String path);
    
    void Reset(System::SharedPtr<Atlas> atlas, System::String path);
    System::SharedPtr<MTexture> GetFrame(System::String animation, int32_t frame);
    void Update() override;
    void SetAnimationFrame(int32_t frame);
    void AddLoop(System::String id, System::String path, float delay);
    void AddLoop(System::String id, System::String path, float delay, const System::ArrayPtr<int32_t>& frames);
    void AddLoop(System::String id, float delay, const System::ArrayPtr<System::SharedPtr<MTexture>>& frames);
    void Add(System::String id, System::String path);
    void Add(System::String id, System::String path, float delay);
    void Add(System::String id, System::String path, float delay, const System::ArrayPtr<int32_t>& frames);
    void Add(System::String id, System::String path, float delay, System::String into);
    void Add(System::String id, System::String path, float delay, System::SharedPtr<Chooser<System::String>> into);
    void Add(System::String id, System::String path, float delay, System::String into, const System::ArrayPtr<int32_t>& frames);
    void Add(System::String id, float delay, System::String into, const System::ArrayPtr<System::SharedPtr<MTexture>>& frames);
    void Add(System::String id, System::String path, float delay, System::SharedPtr<Chooser<System::String>> into, const System::ArrayPtr<int32_t>& frames);
    void ClearAnimations();
    void Play(System::String id, bool restart = false, bool randomizeFrame = false);
    void PlayOffset(System::String id, float offset, bool restart = false);
    System::SharedPtr<System::Collections::IEnumerator> PlayRoutine(System::String id, bool restart = false);
    System::SharedPtr<System::Collections::IEnumerator> ReverseRoutine(System::String id, bool restart = false);
    void Reverse(System::String id, bool restart = false);
    bool Has(System::String id);
    void Stop();
    void DrawSubrect(Microsoft::Xna::Framework::Vector2 offset, Microsoft::Xna::Framework::Rectangle rectangle);
    void LogAnimations();
    
protected:

    Sprite();
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(Sprite, CODEPORTING_ARGS());
    System::SharedPtr<Sprite> CreateClone();
    System::SharedPtr<Sprite> CloneInto(System::SharedPtr<Sprite> clone);
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Animating;
    
    void set_Animating(bool value);
    
    System::String pr_CurrentAnimationID;
    
    void set_CurrentAnimationID(System::String value);
    
    System::String pr_LastAnimationID;
    
    void set_LastAnimationID(System::String value);
    
    int32_t pr_CurrentAnimationFrame;
    
    void set_CurrentAnimationFrame(int32_t value);
    
    System::SharedPtr<Atlas> atlas;
    System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Sprite::Animation>>> animations;
    System::SharedPtr<Sprite::Animation> currentAnimation;
    float animationTimer;
    int32_t width;
    int32_t height;
    
    void SetFrame(System::SharedPtr<MTexture> texture);
    System::ArrayPtr<System::SharedPtr<MTexture>> GetFrames(System::String path, System::ArrayPtr<int32_t> frames = nullptr);
    System::SharedPtr<System::Collections::IEnumerator> PlayUtil();
    
};

} // namespace Monocle


