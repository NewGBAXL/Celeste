#include "SaveLoadIcon.h"

#include <system/scope_guard.h>
#include <system/collections/ienumerator_ng.h>
#include <functional>

#include "Tags.h"
#include "Monocle/Wiggler.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/Sprite.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "Monocle/Coroutine.h"
#include "Monocle/BitTag.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3893248645u, ::Celeste::SaveLoadIcon, ThisTypeBaseTypesInfo);

System::SharedPtr<SaveLoadIcon> SaveLoadIcon::Instance;

bool SaveLoadIcon::get_OnScreen()
{
    return SaveLoadIcon::Instance != nullptr;
}

void SaveLoadIcon::Show(System::SharedPtr<Monocle::Scene> scene)
{
    if (SaveLoadIcon::Instance != nullptr)
    {
        SaveLoadIcon::Instance->RemoveSelf();
    }
    scene->Add(SaveLoadIcon::Instance = System::MakeObject<SaveLoadIcon>());
}

void SaveLoadIcon::Hide()
{
    if (SaveLoadIcon::Instance != nullptr)
    {
        SaveLoadIcon::Instance->display = false;
    }
}

void SaveLoadIcon::_anonymous_method_0(System::SharedPtr<SaveLoadIcon> self, float f)
{
    this->icon->Rotation = f * 0.1f;
}

SaveLoadIcon::SaveLoadIcon() : display(true)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag((BitTag::to_Int32(Tags::HUD) | BitTag::to_Int32(Tags::FrozenUpdate) | BitTag::to_Int32(Tags::PauseUpdate) | BitTag::to_Int32(Tags::Global)));
    Monocle::Entity::set_Depth(-1000000);
    Monocle::Entity::Add(this->icon = GFX::GuiSpriteBank->Create(u"save"));
    this->icon->UseRawDeltaTime = true;
    Monocle::Entity::Add(this->wiggler = Wiggler::Create(0.4f, 4.f, static_cast<System::Action<float>>(std::bind(&SaveLoadIcon::_anonymous_method_0, this, System::MakeSharedPtr(this), std::placeholders::_1)), false, false));
    this->wiggler->UseRawDeltaTime = true;
    Monocle::Entity::Add([&]{ auto tmp_0 = System::MakeObject<Coroutine>(this->Routine(), true); tmp_0->UseRawDeltaTime = true; return tmp_0; }());
    this->icon->Visible = false;
}

System::SharedPtr<System::Collections::IEnumerator> SaveLoadIcon::Routine()
{
    this->icon->Play(u"start", true, false);
    this->icon->Visible = true;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.25f;
    
    float timer = 1.f;
    while (this->display)
    {
        timer -= Engine::get_DeltaTime();
        if (timer <= 0.f)
        {
            this->wiggler->Start();
            timer = 1.f;
        }
        // CSPORTCPP: Unsupported statement type YieldReturnStatement
        //yield return null;
        
    }
    this->icon->Play(u"end", false, false);
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return 0.5f;
    
    this->icon->Visible = false;
    // CSPORTCPP: Unsupported statement type YieldReturnStatement
    //yield return null;
    
    SaveLoadIcon::Instance.reset();
    Monocle::Entity::RemoveSelf();
    // CSPORTCPP: Unsupported statement type YieldBreakStatement
    //yield break;
    
}

void SaveLoadIcon::Render()
{
    this->Position = Microsoft::Xna::Framework::Vector2(1760.f, 920.f);
    Monocle::Entity::Render();
}

SaveLoadIcon::~SaveLoadIcon()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void SaveLoadIcon::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::SaveLoadIcon::icon", this->icon);
    result.Add("Celeste::SaveLoadIcon::wiggler", this->wiggler);
}
#endif

} // namespace Celeste
