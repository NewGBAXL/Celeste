#include "Billboard.h"

#include "Monocle/MTexture.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(2439791382u, ::Celeste::Billboard, ThisTypeBaseTypesInfo);

Billboard::Billboard(System::SharedPtr<Monocle::MTexture> texture, Microsoft::Xna::Framework::Vector3 position, System::Nullable<Microsoft::Xna::Framework::Vector2> size /* = nullptr*/, System::Nullable<Microsoft::Xna::Framework::Color> color /* = nullptr*/, System::Nullable<Microsoft::Xna::Framework::Vector2> scale /* = nullptr*/)
    : Component(true, true), Color(Microsoft::Xna::Framework::Color::get_White())
    , Size(Microsoft::Xna::Framework::Vector2::get_One()), Scale(Microsoft::Xna::Framework::Vector2::get_One())
{
    this->Texture = texture;
    this->Position = position;
    this->Size = ((size != nullptr) ? size.get_Value() : Microsoft::Xna::Framework::Vector2::get_One());
    this->Color = ((color != nullptr) ? color.get_Value() : Microsoft::Xna::Framework::Color::get_White());
    this->Scale = ((scale != nullptr) ? scale.get_Value() : Microsoft::Xna::Framework::Vector2::get_One());
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Billboard::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Component::GetSharedMembers(result);
    
    result.Add("Celeste::Billboard::Texture", this->Texture);
    result.Add("Celeste::Billboard::Position", this->Position);
    result.Add("Celeste::Billboard::Color", this->Color);
    result.Add("Celeste::Billboard::Size", this->Size);
    result.Add("Celeste::Billboard::Scale", this->Scale);
    result.Add("Celeste::Billboard::BeforeRender", this->BeforeRender);
}
#endif

} // namespace Celeste
