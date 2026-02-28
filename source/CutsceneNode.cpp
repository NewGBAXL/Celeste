#include "CutsceneNode.h"

#include <system/string_comparison.h>
#include <system/scope_guard.h>
#include <system/object_ext.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>

#include "Monocle/Tracker.h"
#include "Monocle/Scene.h"
#include "Monocle/Engine.h"
#include "EntityData.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3734422933u, ::Celeste::CutsceneNode, ThisTypeBaseTypesInfo);

CutsceneNode::CutsceneNode(System::SharedPtr<EntityData> data, Microsoft::Xna::Framework::Vector2 offset)
    : Entity(data->Position + offset)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Name = data->Attr(u"nodeName", u"");
}

System::SharedPtr<CutsceneNode> CutsceneNode::Find(System::String name)
{
    
    {
        auto entity_enumerator = (Engine::get_Scene()->get_Tracker()->GetEntities<System::SharedPtr<CutsceneNode> >())->GetEnumerator();
        while (entity_enumerator->MoveNext())
        {
            auto&& entity = entity_enumerator->get_Current();
            
            System::SharedPtr<CutsceneNode> cutsceneNode = System::ExplicitCast<Celeste::CutsceneNode>(entity);
            if (cutsceneNode->Name != nullptr && cutsceneNode->Name.Equals(name, System::StringComparison::InvariantCultureIgnoreCase))
            {
                return cutsceneNode;
            }
        }
    }
    return nullptr;
}

CutsceneNode::~CutsceneNode()
{
}

} // namespace Celeste
