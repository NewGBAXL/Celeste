#include "TileInterceptor.h"

#include <functional>

#include "Monocle/VirtualMap.h"
#include "Monocle/Tracker.h"
#include "Monocle/TileGrid.h"
#include "Monocle/Scene.h"
#include "Monocle/Entity.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4242487054u, ::Celeste::TileInterceptor, ThisTypeBaseTypesInfo);

TileInterceptor::TileInterceptor(System::Action<System::SharedPtr<Monocle::MTexture>, Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Point> intercepter, bool highPriority)
    : Component(false, false), HighPriority(false)
{
    this->Intercepter = intercepter;
    this->HighPriority = highPriority;
}

TileInterceptor::TileInterceptor(System::SharedPtr<Monocle::TileGrid> applyToGrid, bool highPriority)
    : Component(false, false), HighPriority(false)
{
    System::Details::LambdaCaptureHolder<System::SharedPtr<Monocle::TileGrid>> _lch_applyToGrid = applyToGrid;
    System::SharedPtr<Monocle::TileGrid>& _applyToGrid = _lch_applyToGrid.GetCapture();
    this->Intercepter = System::Action<System::SharedPtr<MTexture>, Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Point>(static_cast<std::function<void(System::SharedPtr<MTexture> t, Microsoft::Xna::Framework::Vector2 v, Microsoft::Xna::Framework::Point p)>>([_lch_applyToGrid, &_applyToGrid](System::SharedPtr<MTexture> t, Microsoft::Xna::Framework::Vector2 v, Microsoft::Xna::Framework::Point p) -> void
    {
        _applyToGrid->Tiles->idx_set(p.X, p.Y, t);
    })).template AddHeldVariable<System::Action<System::SharedPtr<MTexture>, Microsoft::Xna::Framework::Vector2, Microsoft::Xna::Framework::Point>>("_applyToGrid", _applyToGrid);
    this->HighPriority = highPriority;
}

bool TileInterceptor::TileCheck(System::SharedPtr<Monocle::Scene> scene, System::SharedPtr<Monocle::MTexture> tile, Microsoft::Xna::Framework::Vector2 at)
{
    at += Microsoft::Xna::Framework::Vector2::get_One() * 4.f;
    System::SharedPtr<TileInterceptor> tileInterceptor;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Component>>> components = scene->get_Tracker()->GetComponents<System::SharedPtr<TileInterceptor> >();
    for (int32_t i = components->get_Count() - 1; i >= 0; i--)
    {
        System::SharedPtr<TileInterceptor> tileInterceptor2 = System::ExplicitCast<Celeste::TileInterceptor>(components->idx_get(i));
        if ((tileInterceptor == nullptr || tileInterceptor2->HighPriority) && tileInterceptor2->get_Entity()->CollidePoint(at))
        {
            tileInterceptor = tileInterceptor2;
            if (tileInterceptor2->HighPriority)
            {
                break;
            }
        }
    }
    if (tileInterceptor != nullptr)
    {
        Microsoft::Xna::Framework::Point arg((int32_t)((at.X - tileInterceptor->get_Entity()->get_X()) / 8.f), (int32_t)((at.Y - tileInterceptor->get_Entity()->get_Y()) / 8.f));
        tileInterceptor->Intercepter(tile, at, arg);
        return true;
    }
    return false;
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void TileInterceptor::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::TileInterceptor::Intercepter", this->Intercepter);
}
#endif

} // namespace Celeste
