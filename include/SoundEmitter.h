#pragma once

#include <system/nullable.h>

#include "Monocle/Entity.h"

namespace Celeste
{
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Entity;
} // namespace Monocle
namespace System
{
class String;
} // namespace System

namespace Celeste {

// Token: 0x02000201 RID: 513
class SoundEmitter : public Monocle::Entity
{
    typedef SoundEmitter ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<SoundSource> get_Source();
    
    static System::SharedPtr<SoundEmitter> Play(System::String sfx);
    static System::SharedPtr<SoundEmitter> Play(System::String sfx, System::SharedPtr<Monocle::Entity> follow, System::Nullable<Microsoft::Xna::Framework::Vector2> offset = nullptr);
    void Update() override;
    
protected:

    virtual ~SoundEmitter();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<SoundSource> pr_Source;
    
    void set_Source(System::SharedPtr<SoundSource> value);
    
    SoundEmitter(System::String sfx);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(SoundEmitter, CODEPORTING_ARGS(System::String sfx));
    
    SoundEmitter(System::String sfx, System::SharedPtr<Monocle::Entity> follow, Microsoft::Xna::Framework::Vector2 offset);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(SoundEmitter, CODEPORTING_ARGS(System::String sfx, System::SharedPtr<Monocle::Entity> follow, Microsoft::Xna::Framework::Vector2 offset));
    void OnLevelEnding();
    
};

} // namespace Celeste


