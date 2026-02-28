#pragma once

#include <system/idisposable.h>
#include <system/array.h>
#include <cstdint>

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class Effect;
class VertexBuffer;
} // namespace Graphics
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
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

// Token: 0x02000230 RID: 560
class ObjModel : public System::IDisposable
{
    typedef ObjModel ThisType;
    typedef System::IDisposable BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Mesh : public System::Object
    {
        typedef Mesh ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String Name;
        System::SharedPtr<ObjModel> Model;
        int32_t VertexStart;
        int32_t VertexCount;
        
        Mesh();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ObjModel::Mesh>>> Meshes;
    System::SharedPtr<Microsoft::Xna::Framework::Graphics::VertexBuffer> Vertices;
    
    void ReassignVertices();
    void Draw(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> effect);
    void Dispose() override;
    static System::SharedPtr<ObjModel> Create(System::String filename);
    
    ObjModel();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::ArrayPtr<Microsoft::Xna::Framework::Graphics::VertexPositionTexture> verts;
    
    bool ResetVertexBuffer();
    static float Float(System::String data);
    
};

} // namespace Celeste


