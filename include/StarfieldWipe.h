#pragma once

#include "ScreenWipe.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class BlendState;
} // namespace Graphics
class Matrix;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000240 RID: 576
class StarfieldWipe : public ScreenWipe
{
    typedef StarfieldWipe ThisType;
    typedef ScreenWipe BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Star : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Star ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float X;
        float Y;
        float Sine;
        float SineDistance;
        float Speed;
        float Scale;
        float Rotation;
        
        Star(float scale);
        
        void Update();
        
        Star();
        
    };
    
    
public:

    static System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> SubtractBlendmode;
    
    StarfieldWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete = nullptr);
    
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void BeforeRender(System::SharedPtr<Monocle::Scene> scene) override;
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<StarfieldWipe::Star> stars;
    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> verts;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> starShape;
    bool hasDrawn;
    
    void DrawStar(int32_t& index, Microsoft::Xna::Framework::Matrix matrix);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


