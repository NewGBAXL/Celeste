#include "Monocle/VirtualContent.h"

#include <system/string_extra.h>
#include <system/object_ext.h>
#include <system/console.h>
#include <system/collections/list.h>
#include <system/collections/keyvalue_pair.h>
#include <system/collections/ienumerator.h>
#include <system/collections/dictionary.h>
#include <system/array.h>

#include "Monocle/VirtualTexture.h"
#include "Monocle/VirtualRenderTarget.h"
#include "Monocle/VirtualAsset.h"

namespace Monocle {

System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<VirtualAsset>>> VirtualContent::assets = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<VirtualAsset>>>();
bool VirtualContent::reloading = false;

int32_t VirtualContent::get_Count()
{
    return VirtualContent::assets->get_Count();
}

System::SharedPtr<VirtualTexture> VirtualContent::CreateTexture(System::String path)
{
    System::SharedPtr<VirtualTexture> virtualTexture = VirtualTexture::MakeObject(path);
    VirtualContent::assets->Add(virtualTexture);
    return virtualTexture;
}

System::SharedPtr<VirtualTexture> VirtualContent::CreateTexture(System::String name, int32_t width, int32_t height, Microsoft::Xna::Framework::Color color)
{
    System::SharedPtr<VirtualTexture> virtualTexture = VirtualTexture::MakeObject(name, width, height, color);
    VirtualContent::assets->Add(virtualTexture);
    return virtualTexture;
}

System::SharedPtr<VirtualRenderTarget> VirtualContent::CreateRenderTarget(System::String name, int32_t width, int32_t height, bool depth /* = false*/, bool preserve /* = true*/, int32_t multiSampleCount /* = 0*/)
{
    System::SharedPtr<VirtualRenderTarget> virtualRenderTarget = VirtualRenderTarget::MakeObject(name, width, height, multiSampleCount, depth, preserve);
    VirtualContent::assets->Add(virtualRenderTarget);
    return virtualRenderTarget;
}

void VirtualContent::BySize()
{
    System::SharedPtr<System::Collections::Generic::Dictionary<int32_t, System::SharedPtr<System::Collections::Generic::Dictionary<int32_t, int32_t>>>> dictionary = System::MakeObject<System::Collections::Generic::Dictionary<int32_t, System::SharedPtr<System::Collections::Generic::Dictionary<int32_t, int32_t>>>>();
    
    {
        auto virtualAsset_enumerator = (VirtualContent::assets)->GetEnumerator();
        while (virtualAsset_enumerator->MoveNext())
        {
            auto&& virtualAsset = virtualAsset_enumerator->get_Current();
            
            if (!dictionary->ContainsKey(virtualAsset->get_Width()))
            {
                dictionary->Add(virtualAsset->get_Width(), System::MakeObject<System::Collections::Generic::Dictionary<int32_t, int32_t>>());
            }
            if (!dictionary->idx_get(virtualAsset->get_Width())->ContainsKey(virtualAsset->get_Height()))
            {
                dictionary->idx_get(virtualAsset->get_Width())->Add(virtualAsset->get_Height(), 0);
            }
            System::SharedPtr<System::Collections::Generic::Dictionary<int32_t, int32_t>> dictionary2 = dictionary->idx_get(virtualAsset->get_Width());
            int32_t height = virtualAsset->get_Height();
            int32_t num = dictionary2->idx_get(height);
            dictionary2->idx_set(height, num + 1);
        }
    }
    
    {
        auto keyValuePair_enumerator = (dictionary)->GetEnumerator();
        while (keyValuePair_enumerator->MoveNext())
        {
            auto&& keyValuePair = keyValuePair_enumerator->get_Current();
            
            auto keyValuePair2_enumerator = (keyValuePair.get_Value())->GetEnumerator();
            while (keyValuePair2_enumerator->MoveNext())
            {
                auto&& keyValuePair2 = keyValuePair2_enumerator->get_Current();
                
                System::Console::WriteLine(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(keyValuePair.get_Key()), System::ExplicitCast<System::Object>(u"x"), System::ExplicitCast<System::Object>(keyValuePair2.get_Key()), System::ExplicitCast<System::Object>(u": "), System::ExplicitCast<System::Object>(keyValuePair2.get_Value())})));
            }
        }
    }
}

void VirtualContent::ByName()
{
    auto virtualAsset_enumerator = (VirtualContent::assets)->GetEnumerator();
    while (virtualAsset_enumerator->MoveNext())
    {
        auto&& virtualAsset = virtualAsset_enumerator->get_Current();
        
        System::Console::WriteLine(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>(virtualAsset->get_Name()), System::ExplicitCast<System::Object>(u"["), System::ExplicitCast<System::Object>(virtualAsset->get_Width()), System::ExplicitCast<System::Object>(u"x"), System::ExplicitCast<System::Object>(virtualAsset->get_Height()), System::ExplicitCast<System::Object>(u"]")})));
    }
}

void VirtualContent::Remove(System::SharedPtr<VirtualAsset> asset)
{
    VirtualContent::assets->Remove(asset);
}

void VirtualContent::Reload()
{
    if (VirtualContent::reloading)
    {
        auto virtualAsset_enumerator = (VirtualContent::assets)->GetEnumerator();
        while (virtualAsset_enumerator->MoveNext())
        {
            auto&& virtualAsset = virtualAsset_enumerator->get_Current();
            
            virtualAsset->Reload();
        }
    }
    VirtualContent::reloading = false;
}

void VirtualContent::Unload()
{
    
    {
        auto virtualAsset_enumerator = (VirtualContent::assets)->GetEnumerator();
        while (virtualAsset_enumerator->MoveNext())
        {
            auto&& virtualAsset = virtualAsset_enumerator->get_Current();
            
            virtualAsset->Unload();
        }
    }
    VirtualContent::reloading = true;
}

} // namespace Monocle
