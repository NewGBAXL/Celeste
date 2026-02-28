#pragma once

#include <system/shared_ptr.h>

#include "NPC.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class BloomPoint;
class EntityData;
class SoundSource;
class VertexLight;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class Image;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020001A2 RID: 418
class NPC06_Badeline_Crying : public NPC
{
    typedef NPC06_Badeline_Crying ThisType;
    typedef NPC BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Orb : public Monocle::Entity
    {
        typedef Orb ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float get_Ease();
        void set_Ease(float value);
        
        System::SharedPtr<Monocle::Image> Sprite;
        System::SharedPtr<BloomPoint> Bloom;
        Microsoft::Xna::Framework::Vector2 Target;
        System::SharedPtr<Monocle::Coroutine> Routine;
        
        Orb(Microsoft::Xna::Framework::Vector2 position);
        
        System::SharedPtr<System::Collections::IEnumerator> FloatRoutine();
        System::SharedPtr<System::Collections::IEnumerator> CircleRoutine(float offset);
        System::SharedPtr<System::Collections::IEnumerator> AbsorbRoutine();
        
    protected:
    
        virtual ~Orb();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        float ease;
        
    };
    
    
public:

    System::SharedPtr<SoundSource> LoopingSfx;
    
    NPC06_Badeline_Crying(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    System::SharedPtr<System::Collections::IEnumerator> TurnWhite(float duration);
    System::SharedPtr<System::Collections::IEnumerator> Disperse();
    
protected:

    virtual ~NPC06_Badeline_Crying();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool started;
    System::SharedPtr<Monocle::Image> white;
    System::SharedPtr<BloomPoint> bloom;
    System::SharedPtr<VertexLight> light;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<NPC06_Badeline_Crying::Orb>>> orbs;
    
};

} // namespace Celeste


