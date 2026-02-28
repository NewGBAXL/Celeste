#include "Monocle/VirtualTexture.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/io/path.h>
#include <system/io/file_stream.h>
#include <system/io/file.h>
#include <system/details/dispose_guard.h>
#include <system/bit_converter.h>

#include "Monocle/VirtualContent.h"
#include "Monocle/Engine.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(195635241u, ::Monocle::VirtualTexture, ThisTypeBaseTypesInfo);

const int32_t VirtualTexture::ByteArraySize = 524288;
const int32_t VirtualTexture::ByteArrayCheckSize = 524256;
System::ArrayPtr<uint8_t> VirtualTexture::buffer;
System::ArrayPtr<uint8_t> VirtualTexture::bytes;

VirtualTexture::__StaticConstructor__ VirtualTexture::s_constructor__;

System::String VirtualTexture::get_Path()
{
    return pr_Path;
}

void VirtualTexture::set_Path(System::String value)
{
    pr_Path = value;
}

bool VirtualTexture::get_IsDisposed()
{
    return this->Texture == nullptr || this->Texture->get_IsDisposed() || this->Texture->get_GraphicsDevice()->get_IsDisposed();
}

VirtualTexture::VirtualTexture(System::String path)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Path(path);
    Monocle::VirtualAsset::set_Name(path);
    this->Reload();
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(VirtualTexture, CODEPORTING_ARGS(System::String path), CODEPORTING_ARGS(path));

VirtualTexture::VirtualTexture(System::String name, int32_t width, int32_t height, Microsoft::Xna::Framework::Color color)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::VirtualAsset::set_Name(name);
    Monocle::VirtualAsset::set_Width(width);
    Monocle::VirtualAsset::set_Height(height);
    this->color = color;
    this->Reload();
}

MEMBER_FUNCTION_MAKE_OBJECT_DEFINITION(VirtualTexture, CODEPORTING_ARGS(System::String name, int32_t width, int32_t height, Microsoft::Xna::Framework::Color color), CODEPORTING_ARGS(name,width,height,color));

void VirtualTexture::Unload()
{
    if (this->Texture != nullptr && !this->Texture->get_IsDisposed())
    {
        this->Texture->Dispose();
    }
    this->Texture.reset();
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
void VirtualTexture::Reload()
{
    this->Unload();
    if (System::String::IsNullOrEmpty(this->get_Path()))
    {
        this->Texture = System::MakeObject<Microsoft::Xna::Framework::Graphics::Texture2D>(Engine::get_Instance()->get_GraphicsDevice(), Monocle::VirtualAsset::get_Width(), Monocle::VirtualAsset::get_Height());
        System::ArrayPtr<Microsoft::Xna::Framework::Color> array = System::MakeArray<Microsoft::Xna::Framework::Color>(Monocle::VirtualAsset::get_Width() * Monocle::VirtualAsset::get_Height());
        System::ArrayPtr<Microsoft::Xna::Framework::Color> array2;
        // CSPORTCPP: Unsupported expression type NullExpression
        Microsoft::Xna::Framework::Color *ptr = ;
        if ((array2 = array) == nullptr || array2->get_Length() == 0)
        {
            ptr.reset();
        }
        else
        {
            ptr = &array2[0];
        }
        for (int32_t i = 0; i < array->get_Length(); i++)
        {
            ptr[i] = this->color;
        }
        array2.reset();
        this->Texture->SetData<Microsoft::Xna::Framework::Color>(array);
        return;
    }
    System::String extension = System::IO::Path::GetExtension(this->get_Path());
    if (extension == u".data")
    {
        {
            System::SharedPtr<System::IO::FileStream> fileStream = System::IO::File::OpenRead(System::IO::Path::Combine(Engine::get_ContentDirectory(), this->get_Path()));
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_1({ fileStream});
            // ------------------------------------------
            
            try
            {
                fileStream->Read(VirtualTexture::bytes, 0, 524288);
                int32_t num = 0;
                int32_t num2 = System::BitConverter::ToInt32(VirtualTexture::bytes, num);
                int32_t num3 = System::BitConverter::ToInt32(VirtualTexture::bytes, num + 4);
                bool flag = VirtualTexture::bytes[num + 8] == 1;
                num += 9;
                int32_t num4 = num2 * num3 * 4;
                int32_t j = 0;
                
                {
                    auto __finally_guard_0 = ::System::MakeScopeGuard([]()
                    {
                        System::ArrayPtr<uint8_t> array3;
                        System::ArrayPtr<uint8_t> array4;
                    });
                    
                    try
                    {
                        System::ArrayPtr<uint8_t> array3;
                        // CSPORTCPP: Unsupported expression type NullExpression
                        uint8_t *ptr2 = ;
                        if ((array3 = VirtualTexture::bytes) == nullptr || array3->get_Length() == 0)
                        {
                            ptr2.reset();
                        }
                        else
                        {
                            ptr2 = &array3[0];
                        }
                        System::ArrayPtr<uint8_t> array4;
                        // CSPORTCPP: Unsupported expression type NullExpression
                        uint8_t *ptr3 = ;
                        if ((array4 = VirtualTexture::buffer) == nullptr || array4->get_Length() == 0)
                        {
                            ptr3.reset();
                        }
                        else
                        {
                            ptr3 = &array4[0];
                        }
                        while (j < num4)
                        {
                            int32_t num5 = (int32_t)(ptr2[num] * 4);
                            if (flag)
                            {
                                uint8_t b = ptr2[num + 1];
                                if (b > 0)
                                {
                                    ptr3[j] = ptr2[num + 4];
                                    ptr3[j + 1] = ptr2[num + 3];
                                    ptr3[j + 2] = ptr2[num + 2];
                                    ptr3[j + 3] = b;
                                    num += 5;
                                }
                                else
                                {
                                    ptr3[j] = 0;
                                    ptr3[j + 1] = 0;
                                    ptr3[j + 2] = 0;
                                    ptr3[j + 3] = 0;
                                    num += 2;
                                }
                            }
                            else
                            {
                                ptr3[j] = ptr2[num + 3];
                                ptr3[j + 1] = ptr2[num + 2];
                                ptr3[j + 2] = ptr2[num + 1];
                                ptr3[j + 3] = std::numeric_limits<uint8_t>::max();
                                num += 4;
                            }
                            if (num5 > 4)
                            {
                                int32_t k = j + 4;
                                int32_t num6 = j + num5;
                                while (k < num6)
                                {
                                    ptr3[k] = ptr3[j];
                                    ptr3[k + 1] = ptr3[j + 1];
                                    ptr3[k + 2] = ptr3[j + 2];
                                    ptr3[k + 3] = ptr3[j + 3];
                                    k += 4;
                                }
                            }
                            j += num5;
                            if (num > 524256)
                            {
                                int32_t num7 = 524288 - num;
                                for (int32_t l = 0; l < num7; l++)
                                {
                                    ptr2[l] = ptr2[num + l];
                                }
                                fileStream->Read(VirtualTexture::bytes, num7, 524288 - num7);
                                num = 0;
                            }
                        }
                    }
                    catch (...)
                    {
                        throw;
                    }
                }
                this->Texture = System::MakeObject<Microsoft::Xna::Framework::Graphics::Texture2D>(Engine::get_Graphics()->get_GraphicsDevice(), num2, num3);
                this->Texture->SetData<uint8_t>(VirtualTexture::buffer, 0, num4);
                goto IL_52D;
            }
            catch(...)
            {
                __dispose_guard_1.SetCurrentException(std::current_exception());
            }
        }
    }
    if (extension == u".png")
    {
        {
            System::SharedPtr<System::IO::FileStream> fileStream2 = System::IO::File::OpenRead(System::IO::Path::Combine(Engine::get_ContentDirectory(), this->get_Path()));
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_2({ fileStream2});
            // ------------------------------------------
            
            try
            {
                this->Texture = Microsoft::Xna::Framework::Graphics::Texture2D::FromStream(Engine::get_Graphics()->get_GraphicsDevice(), fileStream2);
            }
            catch(...)
            {
                __dispose_guard_2.SetCurrentException(std::current_exception());
            }
        }
        int32_t num8 = this->Texture->get_Width() * this->Texture->get_Height();
        System::ArrayPtr<Microsoft::Xna::Framework::Color> array5 = System::MakeArray<Microsoft::Xna::Framework::Color>(num8);
        this->Texture->GetData<Microsoft::Xna::Framework::Color>(array5, 0, num8);
        System::ArrayPtr<Microsoft::Xna::Framework::Color> array2;
        // CSPORTCPP: Unsupported expression type NullExpression
        Microsoft::Xna::Framework::Color *ptr4 = ;
        if ((array2 = array5) == nullptr || array2->get_Length() == 0)
        {
            ptr4.reset();
        }
        else
        {
            ptr4 = &array2[0];
        }
        for (int32_t m = 0; m < num8; m++)
        {
            ptr4[m].set_R((uint8_t)((float)ptr4[m].get_R() * ((float)ptr4[m].get_A() / 255.f)));
            ptr4[m].set_G((uint8_t)((float)ptr4[m].get_G() * ((float)ptr4[m].get_A() / 255.f)));
            ptr4[m].set_B((uint8_t)((float)ptr4[m].get_B() * ((float)ptr4[m].get_A() / 255.f)));
        }
        array2.reset();
        this->Texture->SetData<Microsoft::Xna::Framework::Color>(array5, 0, num8);
    }
    else if (extension == u".xnb")
    {
        System::String assetName = this->get_Path().Replace(u".xnb", u"");
        this->Texture = Engine::get_Instance()->get_Content()->Load<System::SharedPtr<Microsoft::Xna::Framework::Graphics::Texture2D> >(assetName);
    }
    else
    {
        {
            System::SharedPtr<System::IO::FileStream> fileStream3 = System::IO::File::OpenRead(System::IO::Path::Combine(Engine::get_ContentDirectory(), this->get_Path()));
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_3({ fileStream3});
            // ------------------------------------------
            
            try
            {
                this->Texture = Microsoft::Xna::Framework::Graphics::Texture2D::FromStream(Engine::get_Graphics()->get_GraphicsDevice(), fileStream3);
            }
            catch(...)
            {
                __dispose_guard_3.SetCurrentException(std::current_exception());
            }
        }
    }
    IL_52D:
    Monocle::VirtualAsset::set_Width(this->Texture->get_Width());
    Monocle::VirtualAsset::set_Height(this->Texture->get_Height());
}
#if defined(__MSVC__)
#pragma warning( pop )
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

void VirtualTexture::Dispose()
{
    this->Unload();
    this->Texture.reset();
    VirtualContent::Remove(System::MakeSharedPtr(this));
}

VirtualTexture::__StaticConstructor__::__StaticConstructor__()
{
    buffer = System::MakeArray<uint8_t>(67108864, 0);
    bytes = System::MakeArray<uint8_t>(524288, 0);
}

VirtualTexture::~VirtualTexture()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void VirtualTexture::GetSharedMembers(System::Object::shared_members_type& result) const
{
    VirtualAsset::GetSharedMembers(result);
    
    result.Add("Monocle::VirtualTexture::Texture", this->Texture);
    result.Add("Monocle::VirtualTexture::color", this->color);
}
#endif

} // namespace Monocle
