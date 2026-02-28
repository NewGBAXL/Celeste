#include "PrologueEndingText.h"

#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/collections/ienumerator_ng.h>

#include "Tags.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/BitTag.h"
#include "Language.h"
#include "Dialog.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(256714756u, ::Celeste::PrologueEndingText, ThisTypeBaseTypesInfo);

PrologueEndingText::PrologueEndingText(bool instant)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
    this->text = FancyText::Parse(Dialog::Clean(u"CH0_END", nullptr), 960, 4, 0.f, nullptr, nullptr);
    Monocle::Entity::Add(System::MakeObject<Coroutine>(this->Routine(instant), true));
}

System::SharedPtr<System::Collections::IEnumerator> PrologueEndingText::Routine(bool instant)
{
    if (!instant)
    {
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return 4f;
        
    }
    int32_t num;
    for (int32_t i = 0; i < this->text->get_Count(); i = num + 1)
    {
        System::SharedPtr<FancyText::Char> c = System::AsCast<Celeste::FancyText::Char>(this->text->idx_get(i));
        if (c != nullptr)
        {
            while ((c->Fade += Engine::get_DeltaTime() * 20.f) < 1.f)
            {
                // CSPORTCPP: Unsupported statement type YieldReturnStatement
                //yield return null;
                
            }
            c->Fade = 1.f;
            c.reset();
        }
        num = i;
    }
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void PrologueEndingText::Render()
{
    this->text->Draw(this->Position, Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One(), 1.f, 0, std::numeric_limits<int32_t>::max());
}

PrologueEndingText::~PrologueEndingText()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PrologueEndingText::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::PrologueEndingText::text", this->text);
}
#endif

} // namespace Celeste
