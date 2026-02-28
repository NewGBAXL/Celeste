#pragma once

#include "NPC.h"

namespace Celeste
{
class BadelineDummy;
class EntityData;
class SoundSource;
} // namespace Celeste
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

// Token: 0x02000224 RID: 548
class NPC05_Badeline : public NPC
{
    typedef NPC05_Badeline ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String FirstLevel;
    static const System::String SecondLevel;
    static const System::String ThirdLevel;
    
    void _anonymous_method_0(System::SharedPtr<NPC05_Badeline> self, float f);
    
    NPC05_Badeline(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void MoveToNode(int32_t index, bool chatMove = true);
    void SnapToNode(int32_t index);
    
protected:

    virtual ~NPC05_Badeline();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<BadelineDummy> shadow;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes;
    Microsoft::Xna::Framework::Rectangle levelBounds;
    System::SharedPtr<SoundSource> moveSfx;
    
    System::SharedPtr<System::Collections::IEnumerator> FirstScene();
    System::SharedPtr<System::Collections::IEnumerator> SecondScene(int32_t startIndex);
    
};

} // namespace Celeste


