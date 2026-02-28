#pragma once

#include <system/type_info.h>
#include <system/object_ext.h>
#include <system/default.h>
#include <system/constraints.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/collections/hashset.h>
#include <cstdint>

#include "Monocle/Renderer.h"
#include "Backdrop.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
namespace Graphics
{
class BlendState;
} // namespace Graphics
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
template <typename> class IEnumerable;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000368 RID: 872
class BackdropRenderer : public Monocle::Renderer
{
    typedef BackdropRenderer ThisType;
    typedef Monocle::Renderer BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    Microsoft::Xna::Framework::Matrix Matrix;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Backdrop>>> Backdrops;
    float Fade;
    Microsoft::Xna::Framework::Color FadeColor;
    
    void BeforeRender(System::SharedPtr<Monocle::Scene> scene) override;
    void Update(System::SharedPtr<Monocle::Scene> scene) override;
    void Ended(System::SharedPtr<Monocle::Scene> scene);
    template <typename T>
    T Get()
    {
        assert_is_cs_class(T);
        
        
        {
            auto backdrop_enumerator = (this->Backdrops)->GetEnumerator();
            while (backdrop_enumerator->MoveNext())
            {
                auto&& backdrop = backdrop_enumerator->get_Current();
                
                if (System::ObjectExt::Is<T>(backdrop))
                {
                    return System::AsCast<T>(backdrop);
                }
            }
        }
        return System::Default<T>();
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::IEnumerable<T>> GetEach()
    {
        assert_is_cs_class(T);
        
        
        {
            auto backdrop_enumerator = (this->Backdrops)->GetEnumerator();
            while (backdrop_enumerator->MoveNext())
            {
                auto&& backdrop = backdrop_enumerator->get_Current();
                
                if (System::ObjectExt::Is<T>(backdrop))
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return backdrop as T;
                    
                }
            }
        }
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Backdrop>>::Enumerator> enumerator = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Backdrop>>::Enumerator>>();
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    
    template <typename T>
    System::SharedPtr<System::Collections::Generic::IEnumerable<T>> GetEach(System::String tag)
    {
        assert_is_cs_class(T);
        
        
        {
            auto backdrop_enumerator = (this->Backdrops)->GetEnumerator();
            while (backdrop_enumerator->MoveNext())
            {
                auto&& backdrop = backdrop_enumerator->get_Current();
                
                if (System::ObjectExt::Is<T>(backdrop) && backdrop->Tags->Contains(tag))
                {
                    // CSPORTCPP: Unsupported statement type YieldReturnStatement
                    //yield return backdrop as T;
                    
                }
            }
        }
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Backdrop>>::Enumerator> enumerator = System::Default<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Backdrop>>::Enumerator>>();
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
        // CSPORTCPP: Unsupported statement type YieldBreakStatement
        //yield break;
        
    }
    
    void StartSpritebatch(System::SharedPtr<Microsoft::Xna::Framework::Graphics::BlendState> blendState);
    void EndSpritebatch();
    void Render(System::SharedPtr<Monocle::Scene> scene) override;
    template <typename T>
    void Remove()
    {
        typedef Backdrop BaseT_Backdrop;
        assert_is_base_of(BaseT_Backdrop, T);
        
        for (int32_t i = this->Backdrops->get_Count() - 1; i >= 0; i--)
        {
            if (System::ObjectExt::GetType(this->Backdrops->idx_get(i)) == System::ObjectExt::GetType<T>())
            {
                this->Backdrops->RemoveAt(i);
            }
        }
    }
    
    BackdropRenderer();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool usingSpritebatch;
    
};

} // namespace Celeste


