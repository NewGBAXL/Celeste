#include "ObjModel.h"

#include <system/primitive_types.h>
#include <system/io/stream_reader.h>
#include <system/io/path.h>
#include <system/io/file_stream.h>
#include <system/io/file.h>
#include <system/io/binary_reader.h>
#include <system/globalization/culture_info.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>

#include "Monocle/Engine.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(1417431176u, ::Celeste::ObjModel::Mesh, ThisTypeBaseTypesInfo);

ObjModel::Mesh::Mesh() : Name(u""), VertexStart(0), VertexCount(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ObjModel::Mesh::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::ObjModel::Mesh::Model", this->Model);
}
#endif


RTTI_INFO_IMPL_HASH(1964056187u, ::Celeste::ObjModel, ThisTypeBaseTypesInfo);

bool ObjModel::ResetVertexBuffer()
{
    if (this->Vertices == nullptr || this->Vertices->get_IsDisposed() || this->Vertices->get_GraphicsDevice()->get_IsDisposed())
    {
        this->Vertices = System::MakeObject<Microsoft::Xna::Framework::Graphics::VertexBuffer>(Engine::get_Graphics()->get_GraphicsDevice(), System::ObjectExt::GetType<Microsoft::Xna::Framework::Graphics::VertexPositionTexture>(), this->verts->get_Length(), Microsoft::Xna::Framework::Graphics::BufferUsage::None);
        this->Vertices->SetData<Microsoft::Xna::Framework::Graphics::VertexPositionTexture>(this->verts);
        return true;
    }
    return false;
}

void ObjModel::ReassignVertices()
{
    if (!this->ResetVertexBuffer())
    {
        this->Vertices->SetData<Microsoft::Xna::Framework::Graphics::VertexPositionTexture>(this->verts);
    }
}

void ObjModel::Draw(System::SharedPtr<Microsoft::Xna::Framework::Graphics::Effect> effect)
{
    this->ResetVertexBuffer();
    Engine::get_Graphics()->get_GraphicsDevice()->SetVertexBuffer(this->Vertices);
    
    {
        auto effectPass_enumerator = (effect->get_CurrentTechnique()->get_Passes())->GetEnumerator();
        while (effectPass_enumerator->MoveNext())
        {
            auto&& effectPass = effectPass_enumerator->get_Current();
            
            effectPass->Apply();
            Engine::get_Graphics()->get_GraphicsDevice()->DrawPrimitives(Microsoft::Xna::Framework::Graphics::PrimitiveType::TriangleList, 0, this->Vertices->get_VertexCount() / 3);
        }
    }
}

void ObjModel::Dispose()
{
    this->Vertices->Dispose();
    this->Meshes.reset();
}

// Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
// We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
#if defined(__MSVC__)
#pragma warning( push )
#pragma warning(disable : 4715)
#pragma warning(disable : 4700)
#pragma warning(disable : 4701)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#endif
System::SharedPtr<ObjModel> ObjModel::Create(System::String filename)
{
    System::IO::Path::GetDirectoryName(filename);
    System::SharedPtr<ObjModel> objModel = System::MakeObject<ObjModel>();
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Graphics::VertexPositionTexture>> list = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Graphics::VertexPositionTexture>>();
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector3>> list2 = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector3>>();
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> list3 = System::MakeObject<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>();
    System::SharedPtr<ObjModel::Mesh> mesh;
    if (System::IO::File::Exists(filename + u".export"))
    {
        {
            System::SharedPtr<System::IO::BinaryReader> binaryReader = System::MakeObject<System::IO::BinaryReader>(System::IO::File::OpenRead(filename + u".export"));
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ binaryReader});
            // ------------------------------------------
            
            try
            {
                int32_t num = binaryReader->ReadInt32();
                for (int32_t i = 0; i < num; i++)
                {
                    if (mesh != nullptr)
                    {
                        mesh->VertexCount = list->get_Count() - mesh->VertexStart;
                    }
                    mesh = System::MakeObject<ObjModel::Mesh>();
                    mesh->Name = binaryReader->ReadString();
                    mesh->VertexStart = list->get_Count();
                    objModel->Meshes->Add(mesh);
                    int32_t num2 = binaryReader->ReadInt32();
                    for (int32_t j = 0; j < num2; j++)
                    {
                        float x = binaryReader->ReadSingle();
                        float y = binaryReader->ReadSingle();
                        float z = binaryReader->ReadSingle();
                        list2->Add(Microsoft::Xna::Framework::Vector3(x, y, z));
                    }
                    int32_t num3 = binaryReader->ReadInt32();
                    for (int32_t k = 0; k < num3; k++)
                    {
                        float x2 = binaryReader->ReadSingle();
                        float y2 = binaryReader->ReadSingle();
                        list3->Add(Microsoft::Xna::Framework::Vector2(x2, y2));
                    }
                    int32_t num4 = binaryReader->ReadInt32();
                    for (int32_t l = 0; l < num4; l++)
                    {
                        int32_t index = binaryReader->ReadInt32() - 1;
                        int32_t index2 = binaryReader->ReadInt32() - 1;
                        list->Add([&]{ auto tmp_0 = Microsoft::Xna::Framework::Graphics::VertexPositionTexture(); tmp_0.Position = list2->idx_get(index); tmp_0.TextureCoordinate = list3->idx_get(index2); return tmp_0; }());
                    }
                }
                goto IL_357;
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
    }
    {
        System::SharedPtr<System::IO::StreamReader> streamReader = System::MakeObject<System::IO::StreamReader>(filename);
        // Clearing resources under 'using' statement
        System::Details::DisposeGuard<1> __dispose_guard_1({ streamReader});
        // ------------------------------------------
        
        try
        {
            System::String text;
            while ((text = streamReader->ReadLine()) != nullptr)
            {
                System::ArrayPtr<System::String> array = text.Split(System::MakeArray<char16_t>({u' '}));
                if (array->get_Length() != 0)
                {
                    System::String a = array[0];
                    if (a == u"o")
                    {
                        if (mesh != nullptr)
                        {
                            mesh->VertexCount = list->get_Count() - mesh->VertexStart;
                        }
                        mesh = System::MakeObject<ObjModel::Mesh>();
                        mesh->Name = array[1];
                        mesh->VertexStart = list->get_Count();
                        objModel->Meshes->Add(mesh);
                    }
                    else if (a == u"v")
                    {
                        Microsoft::Xna::Framework::Vector3 item(ObjModel::Float(array[1]), ObjModel::Float(array[2]), ObjModel::Float(array[3]));
                        list2->Add(item);
                    }
                    else if (a == u"vt")
                    {
                        Microsoft::Xna::Framework::Vector2 item2(ObjModel::Float(array[1]), ObjModel::Float(array[2]));
                        list3->Add(item2);
                    }
                    else if (a == u"f")
                    {
                        for (int32_t m = 1; m < System::Math::Min(4, array->get_Length()); m++)
                        {
                            Microsoft::Xna::Framework::Graphics::VertexPositionTexture item3 = System::Default<Microsoft::Xna::Framework::Graphics::VertexPositionTexture>();
                            System::ArrayPtr<System::String> array2 = array[m].Split(System::MakeArray<char16_t>({u'/'}));
                            if (array2[0].get_Length() > 0)
                            {
                                item3.Position = list2->idx_get(System::Int32::Parse(array2[0]) - 1);
                            }
                            if (array2[1].get_Length() > 0)
                            {
                                item3.TextureCoordinate = list3->idx_get(System::Int32::Parse(array2[1]) - 1);
                            }
                            list->Add(item3);
                        }
                    }
                }
            }
        }
        catch(...)
        {
            __dispose_guard_1.SetCurrentException(std::current_exception());
        }
    }
    IL_357:
    if (mesh != nullptr)
    {
        mesh->VertexCount = list->get_Count() - mesh->VertexStart;
    }
    objModel->verts = list->ToArray();
    objModel->ResetVertexBuffer();
    return objModel;
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

float ObjModel::Float(System::String data)
{
    return System::Single::Parse(data, System::Globalization::CultureInfo::get_InvariantCulture());
}

ObjModel::ObjModel()
    : Meshes(System::MakeObject<System::Collections::Generic::List<System::SharedPtr<ObjModel::Mesh>>>())
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ObjModel::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::ObjModel::Meshes", this->Meshes);
    result.Add("Celeste::ObjModel::Vertices", this->Vertices);
    result.Add("Celeste::ObjModel::verts", this->verts);
}
#endif

} // namespace Celeste
