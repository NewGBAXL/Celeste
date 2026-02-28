#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class DashListener;
class EntityData;
class Session;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Scene;
class Sprite;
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

// Token: 0x02000206 RID: 518
class ReflectionHeartStatue : public Monocle::Entity
{
    typedef ReflectionHeartStatue ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Torch : public Monocle::Entity
    {
        typedef Torch ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String get_Flag();
        bool get_Activated();
        int32_t get_Index();
        
        System::ArrayPtr<System::String> Code;
        
        Torch(System::SharedPtr<Session> session, Microsoft::Xna::Framework::Vector2 position, int32_t index, System::ArrayPtr<System::String> code);
        
        void Added(System::SharedPtr<Monocle::Scene> scene) override;
        void _anonymous_method_1(System::SharedPtr<ReflectionHeartStatue::Torch> self);
        void Activate();
        
    protected:
    
        virtual ~Torch();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        int32_t pr_Index;
        
        void set_Index(int32_t value);
        
        System::SharedPtr<Monocle::Sprite> sprite;
        System::SharedPtr<Session> session;
        
        void PlayLit();
        
    };
    
    
public:

    ReflectionHeartStatue(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void _anonymous_method_0(System::SharedPtr<ReflectionHeartStatue> self, Microsoft::Xna::Framework::Vector2 dir);
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Activate(bool skipActivateRoutine);
    void Update() override;
    
protected:

    virtual ~ReflectionHeartStatue();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::ArrayPtr<System::String> Code;
    static const System::String FlagPrefix;
    System::SharedPtr<System::Collections::Generic::List<System::String>> currentInputs;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ReflectionHeartStatue::Torch>>> torches;
    Microsoft::Xna::Framework::Vector2 offset;
    System::ArrayPtr<Microsoft::Xna::Framework::Vector2> nodes;
    System::SharedPtr<DashListener> dashListener;
    bool enabled;
    
    System::ArrayPtr<System::String> FlipCode(bool h, bool v);
    bool CheckCode(System::ArrayPtr<System::String> code);
    void CheckIfAllActivated(bool skipActivateRoutine = false);
    System::SharedPtr<System::Collections::IEnumerator> ActivateRoutine();
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


