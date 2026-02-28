#pragma once

#include <system/shared_ptr.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class ClutterAbsorbEffect;
class ClutterBlock;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Entity;
class Image;
class MTexture;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002B2 RID: 690
class ClutterBlock : public Monocle::Entity
{
    typedef ClutterBlock ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    enum class Colors
    {
        Red,
        Green,
        Yellow,
        Lightning
    };
    
    
public:

    ClutterBlock::Colors BlockColor;
    System::SharedPtr<Monocle::Image> Image;
    System::SharedPtr<System::Collections::Generic::HashSet<System::SharedPtr<ClutterBlock>>> HasBelow;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterBlock>>> Below;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterBlock>>> Above;
    bool OnTheGround;
    bool TopSideOpen;
    bool LeftSideOpen;
    bool RightSideOpen;
    
    ClutterBlock(Microsoft::Xna::Framework::Vector2 position, System::SharedPtr<Monocle::MTexture> texture, ClutterBlock::Colors color);
    
    void WeightDown();
    void Update() override;
    void Absorb(System::SharedPtr<ClutterAbsorbEffect> effect);
    
protected:

    virtual ~ClutterBlock();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float get_WaveTarget();
    
    float floatTarget;
    float floatDelay;
    float floatTimer;
    
};

} // namespace Celeste


