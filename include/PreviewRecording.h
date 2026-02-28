#pragma once

#include "Player.h"
#include "Monocle/Scene.h"

namespace Celeste
{
class PlayerPlayback;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Matrix;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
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
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000243 RID: 579
class PreviewRecording : public Monocle::Scene
{
    typedef PreviewRecording ThisType;
    typedef Monocle::Scene BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String Filename;
    System::SharedPtr<System::Collections::Generic::List<Player::ChaserState>> Timeline;
    System::SharedPtr<PlayerPlayback> entity;
    float ScreenWidth;
    float ScreenHeight;
    float Width;
    float Height;
    
    PreviewRecording(System::String filename);
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~PreviewRecording();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Matrix get_Matrix();
    
};

} // namespace Celeste


