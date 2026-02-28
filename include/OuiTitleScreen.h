#pragma once

#include "Overworld.h"
#include "Oui.h"
#include "MountainCamera.h"

namespace Celeste
{
class Oui;
class Overworld;
} // namespace Celeste
namespace Monocle
{
class Image;
class MTexture;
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

// Token: 0x02000300 RID: 768
class OuiTitleScreen : public Oui
{
    typedef OuiTitleScreen ThisType;
    typedef Oui BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static MountainCamera MountainTarget;
    
    OuiTitleScreen();
    
    bool IsStart(System::SharedPtr<Celeste::Overworld> overworld, Celeste::Overworld::StartMode start) override;
    System::SharedPtr<System::Collections::IEnumerator> Enter(System::SharedPtr<Oui> from) override;
    System::SharedPtr<System::Collections::IEnumerator> Leave(System::SharedPtr<Oui> next) override;
    void Update() override;
    void Render() override;
    
protected:

    virtual ~OuiTitleScreen();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float TextY;
    static const float TextOutY;
    static const int32_t ReflectionSliceSize;
    float alpha;
    float fade;
    System::String version;
    bool hideConfirmButton;
    System::SharedPtr<Monocle::Image> logo;
    System::SharedPtr<Monocle::MTexture> title;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> reflections;
    float textY;
    
    System::SharedPtr<System::Collections::IEnumerator> FadeBgTo(float to);
    
};

} // namespace Celeste


