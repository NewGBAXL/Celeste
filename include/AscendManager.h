#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class Level;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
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

// Token: 0x020001CA RID: 458
class AscendManager : public Monocle::Entity
{
    typedef AscendManager ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Streaks : public Monocle::Entity
    {
        typedef Streaks ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    private:
    
        class Particle : public System::Object
        {
            typedef Particle ThisType;
            typedef System::Object BaseType;
            
            typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
            RTTI_INFO_DECL();
            
        public:
        
            Microsoft::Xna::Framework::Vector2 Position;
            float Speed;
            int32_t Index;
            int32_t Color;
            
            Particle();
            
        protected:
        
            #ifdef ASPOSE_GET_SHARED_MEMBERS
            void GetSharedMembers(System::Object::shared_members_type& result) const override;
            #endif
            
            
        };
        
        
    public:
    
        float Alpha;
        
        Streaks(System::SharedPtr<AscendManager> manager);
        
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~Streaks();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        static const float MinSpeed;
        static const float MaxSpeed;
        System::ArrayPtr<System::SharedPtr<AscendManager::Streaks::Particle>> particles;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> textures;
        System::ArrayPtr<Microsoft::Xna::Framework::Color> colors;
        System::ArrayPtr<Microsoft::Xna::Framework::Color> alphaColors;
        System::SharedPtr<AscendManager> manager;
        
    };
    
    class Clouds : public Monocle::Entity
    {
        typedef Clouds ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    private:
    
        class Particle : public System::Object
        {
            typedef Particle ThisType;
            typedef System::Object BaseType;
            
            typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
            RTTI_INFO_DECL();
            
        public:
        
            Microsoft::Xna::Framework::Vector2 Position;
            float Speed;
            int32_t Index;
            
            Particle();
            
        protected:
        
            #ifdef ASPOSE_GET_SHARED_MEMBERS
            void GetSharedMembers(System::Object::shared_members_type& result) const override;
            #endif
            
            
        };
        
        
    public:
    
        float Alpha;
        
        Clouds(System::SharedPtr<AscendManager> manager);
        
        void Update() override;
        void Render() override;
        
    protected:
    
        virtual ~Clouds();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<AscendManager> manager;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> textures;
        System::ArrayPtr<System::SharedPtr<AscendManager::Clouds::Particle>> particles;
        Microsoft::Xna::Framework::Color color;
        
    };
    
    
private:

    class Fader : public Monocle::Entity
    {
        typedef Fader ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Fade;
        
        Fader(System::SharedPtr<AscendManager> manager);
        
        void Render() override;
        
    protected:
    
        virtual ~Fader();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<AscendManager> manager;
        
    };
    
    
public:

    bool Dark;
    bool Ch9Ending;
    
    AscendManager(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    void Render() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    
protected:

    virtual ~AscendManager();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const System::String BeginSwapFlag;
    static const System::String BgSwapFlag;
    bool introLaunch;
    int32_t index;
    System::String cutscene;
    System::SharedPtr<Level> level;
    float fade;
    float scroll;
    bool outTheTop;
    Microsoft::Xna::Framework::Color background;
    System::String ambience;
    
    System::SharedPtr<System::Collections::IEnumerator> Routine();
    System::SharedPtr<System::Collections::IEnumerator> FadeTo(float target, float duration = 0.8f);
    void FadeSnapTo(float target);
    void SetBloom(float add);
    void SetSnowAlpha(float value);
    static float Mod(float x, float m);
    
};

} // namespace Celeste


