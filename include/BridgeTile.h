#pragma once

#include <system/shared_ptr.h>

#include "JumpThru.h"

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
class Image;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000352 RID: 850
class BridgeTile : public JumpThru
{
    typedef BridgeTile ThisType;
    typedef JumpThru BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool get_Fallen();
    
    BridgeTile(Microsoft::Xna::Framework::Vector2 position, Microsoft::Xna::Framework::Rectangle tileSize);
    
    void Update() override;
    void Fall(float timer = 0.2f);
    
protected:

    virtual ~BridgeTile();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool pr_Fallen;
    
    void set_Fallen(bool value);
    
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::Image>>> images;
    Microsoft::Xna::Framework::Vector2 shakeOffset;
    float shakeTimer;
    float speedY;
    float colorLerp;
    
};

} // namespace Celeste


