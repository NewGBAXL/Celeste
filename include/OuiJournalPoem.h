#pragma once

#include "OuiJournalPage.h"
#include "Monocle/Tween.h"

namespace Celeste
{
class OuiJournal;
} // namespace Celeste
namespace Monocle
{
class Coroutine;
class VirtualRenderTarget;
class Wiggler;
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

// Token: 0x0200029C RID: 668
class OuiJournalPoem : public OuiJournalPage
{
    typedef OuiJournalPoem ThisType;
    typedef OuiJournalPage BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class PoemLine : public System::Object
    {
        typedef PoemLine ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Index;
        System::String Text;
        float HoveringEase;
        float HoldingEase;
        bool Remix;
        
        void Render();
        
        PoemLine();
        
    };
    
    
public:

    OuiJournalPoem(System::SharedPtr<OuiJournal> journal);
    
    static float GetY(float index);
    void Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer) override;
    void _anonymous_method_0(System::SharedPtr<OuiJournalPoem> self, System::SharedPtr<Monocle::Tween> t);
    void Update() override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static const float textScale;
    static const float holdingScaleAdd;
    static const float poemHeight;
    static const float poemSpacing;
    static const float poemStanzaSpacing;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiJournalPoem::PoemLine>>> lines;
    int32_t index;
    float slider;
    bool dragging;
    bool swapping;
    System::SharedPtr<Monocle::Coroutine> swapRoutine;
    System::SharedPtr<Monocle::Wiggler> wiggler;
    System::SharedPtr<Monocle::Tween> tween;
    
    System::SharedPtr<System::Collections::IEnumerator> Swap(int32_t a, int32_t b);
    
};

} // namespace Celeste


