#include "IceTileOverlay.h"

#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/math.h>
#include <system/collections/list.h>
#include <cstdint>

#include "Tags.h"
#include "Session.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/Engine.h"
#include "Monocle/Camera.h"
#include "Monocle/Calc.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "Level.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2223441024u, ::Celeste::IceTileOverlay, ThisTypeBaseTypesInfo);

IceTileOverlay::IceTileOverlay() : alpha(0)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Depth(-10010);
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::Global));
    this->Visible = false;
    this->surfaces = GFX::Game->GetAtlasSubtextures(u"scenery/iceSurface");
}

void IceTileOverlay::Update()
{
    Monocle::Entity::Update();
    this->alpha = Calc::Approach(this->alpha, (float)((static_cast<Session::CoreModes>((System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->CoreMode) == Celeste::Session::CoreModes::Cold) ? 1 : 0), Engine::get_DeltaTime() * 4.f);
    this->Visible = (this->alpha > 0.f);
}

void IceTileOverlay::Render()
{
    System::SharedPtr<Level> level = System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene());
    System::SharedPtr<Camera> camera = level->Camera;
    Microsoft::Xna::Framework::Color color = Microsoft::Xna::Framework::Color::get_White() * this->alpha;
    int32_t num = (int32_t)(System::Math::Floor((double)((camera->get_Left() - level->SolidTiles->X) / 8.f)) - 1.0);
    int32_t num2 = (int32_t)(System::Math::Floor((double)((camera->get_Top() - level->SolidTiles->Y) / 8.f)) - 1.0);
    int32_t num3 = (int32_t)(System::Math::Ceiling((double)((camera->get_Right() - level->SolidTiles->X) / 8.f)) + 1.0);
    int32_t num4 = (int32_t)(System::Math::Ceiling((double)((camera->get_Bottom() - level->SolidTiles->Y) / 8.f)) + 1.0);
    for (int32_t i = num; i < num3; i++)
    {
        for (int32_t j = num2; j < num4; j++)
        {
            if (level->SolidsData->SafeCheck(i, j) != u'0' && level->SolidsData->SafeCheck(i, j - 1) == u'0')
            {
                Microsoft::Xna::Framework::Vector2 position = level->SolidTiles->Position + Microsoft::Xna::Framework::Vector2((float)i, (float)j) * 8.f;
                int32_t index = (i * 5 + j * 17) % this->surfaces->get_Count();
                this->surfaces->idx_get(index)->Draw(position, Microsoft::Xna::Framework::Vector2::get_Zero(), color);
            }
        }
    }
}

IceTileOverlay::~IceTileOverlay()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void IceTileOverlay::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::IceTileOverlay::surfaces", this->surfaces);
}
#endif

} // namespace Celeste
