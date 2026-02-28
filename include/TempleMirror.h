#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class EntityData;
class MirrorSurface;
} // namespace Celeste
namespace Monocle
{
class Entity;
class MTexture;
class Scene;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000227 RID: 551
class TempleMirror : public Monocle::Entity
{
    typedef TempleMirror ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Frame : public Monocle::Entity
    {
        typedef Frame ThisType;
        typedef Monocle::Entity BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        Frame(System::SharedPtr<TempleMirror> mirror);
        
        void Render() override;
        
    protected:
    
        virtual ~Frame();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::SharedPtr<TempleMirror> mirror;
        
    };
    
    
public:

    void _anonymous_method_0(System::SharedPtr<TempleMirror> self);
    
    TempleMirror(System::SharedPtr<EntityData> e, Microsoft::Xna::Framework::Vector2 offset);
    
    void Added(System::SharedPtr<Monocle::Scene> scene) override;
    void Render() override;
    
protected:

    virtual ~TempleMirror();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Color color;
    Microsoft::Xna::Framework::Vector2 size;
    System::ArrayPtr<std::vector<System::SharedPtr<Monocle::MTexture>>> frame;
    System::SharedPtr<MirrorSurface> surface;
    
};

} // namespace Celeste


