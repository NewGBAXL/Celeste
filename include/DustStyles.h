#pragma once

#include <system/array.h>
#include <cstdint>

namespace Celeste
{
class Session;
} // namespace Celeste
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
template <typename, typename> class Dictionary;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200022D RID: 557
class DustStyles
{
    typedef DustStyles ThisType;
    
public:

    class DustStyle : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef DustStyle ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::ArrayPtr<Microsoft::Xna::Framework::Vector3> EdgeColors;
        Microsoft::Xna::Framework::Color EyeColor;
        System::String EyeTextures;
        
        DustStyle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static System::SharedPtr<System::Collections::Generic::Dictionary<int32_t, DustStyles::DustStyle>> Styles;
    
    static DustStyles::DustStyle Get(System::SharedPtr<Session> session);
    static DustStyles::DustStyle Get(System::SharedPtr<Monocle::Scene> scene);
    
private:

    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
public:
    DustStyles() = delete;
};

} // namespace Celeste


