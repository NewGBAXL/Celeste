#pragma once

#include "Monocle/Entity.h"

namespace Celeste
{
class Level;
} // namespace Celeste
namespace Monocle
{
class Entity;
class Image;
class Tween;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x020002E0 RID: 736
class Selfie : public Monocle::Entity
{
    typedef Selfie ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Selfie(System::SharedPtr<Level> level);
    
    System::SharedPtr<System::Collections::IEnumerator> PictureRoutine(System::String photo = u"selfie");
    System::SharedPtr<System::Collections::IEnumerator> FilterRoutine();
    System::SharedPtr<System::Collections::IEnumerator> OpenRoutine(System::String selfie = u"selfie");
    System::SharedPtr<System::Collections::IEnumerator> WaitForInput();
    System::SharedPtr<System::Collections::IEnumerator> EndRoutine();
    void Update() override;
    void Render() override;
    
protected:

    virtual ~Selfie();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<Level> level;
    System::SharedPtr<Monocle::Image> image;
    System::SharedPtr<Monocle::Image> overImage;
    bool waitForKeyPress;
    float timer;
    System::SharedPtr<Monocle::Tween> tween;
    
};

} // namespace Celeste


