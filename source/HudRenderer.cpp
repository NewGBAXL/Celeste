#include "HudRenderer.h"

#include <cstdint>

#include "Tags.h"
#include "Monocle/Scene.h"
#include "Monocle/EntityList.h"
#include "Monocle/Draw.h"
#include "Monocle/BitTag.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(367453841u, ::Celeste::HudRenderer, ThisTypeBaseTypesInfo);

void HudRenderer::RenderContent(System::SharedPtr<Monocle::Scene> scene)
{
    if (scene->get_Entities()->HasVisibleEntities(BitTag::to_Int32(Tags::HUD)) || this->BackgroundFade > 0.f)
    {
        HiresRenderer::BeginRender(nullptr, nullptr);
        if (this->BackgroundFade > 0.f)
        {
            Draw::Rect(-1.f, -1.f, 1922.f, 1082.f, Microsoft::Xna::Framework::Color::get_Black() * this->BackgroundFade * 0.7f);
        }
        scene->get_Entities()->RenderOnly(BitTag::to_Int32(Tags::HUD));
        HiresRenderer::EndRender();
    }
}

HudRenderer::HudRenderer() : BackgroundFade(0)
{
}

} // namespace Celeste
