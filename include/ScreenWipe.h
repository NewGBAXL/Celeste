#pragma once

#include <system/array.h>
#include <system/action.h>
#include <cstdint>

#include "Monocle/Renderer.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class VertexPositionColor;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000369 RID: 873
class ScreenWipe : public Monocle::Renderer
{
    typedef ScreenWipe ThisType;
    typedef Monocle::Renderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t get_Right();
    int32_t get_Bottom();
    
    static Microsoft::Xna::Framework::Color WipeColor;
    System::SharedPtr<Monocle::Scene> Scene;
    bool WipeIn;
    float Percent;
    System::Action<> OnComplete;
    bool Completed;
    float Duration;
    float EndTimer;
    static const int32_t Left;
    static const int32_t Top;
    
    ScreenWipe(System::SharedPtr<Monocle::Scene> scene, bool wipeIn, System::Action<> onComplete = nullptr);
    
    System::SharedPtr<System::Collections::IEnumerator> Wait();
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    virtual void Cancel();
    static void DrawPrimitives(System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionColor> vertices);
    
protected:

    virtual ~ScreenWipe();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool ending;
    
};

} // namespace Celeste


