#pragma once

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Scene;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000207 RID: 519
class TempleEndingMusicHandler : public Monocle::Entity
{
    typedef TempleEndingMusicHandler ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const System::String StartLevel;
    static const System::String EndLevel;
    static const System::String ApplyIn;
    
    TempleEndingMusicHandler();
    
    void Awake(System::SharedPtr<Monocle::Scene> scene) override;
    void Update() override;
    
protected:

    virtual ~TempleEndingMusicHandler();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> levels;
    float startX;
    float endX;
    
};

} // namespace Celeste


