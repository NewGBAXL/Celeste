#include "Monocle/PixelFontCharacter.h"

#include <xml/xml_element.h>
#include <system/scope_guard.h>
#include <system/collections/dictionary.h>

#include "Monocle/MTexture.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(3121847725u, ::Monocle::PixelFontCharacter, ThisTypeBaseTypesInfo);

PixelFontCharacter::PixelFontCharacter(int32_t character, System::SharedPtr<MTexture> texture, System::SharedPtr<System::Xml::XmlElement> xml)
    : Character(0), XOffset(0), YOffset(0), XAdvance(0)
    , Kerning(System::MakeObject<System::Collections::Generic::Dictionary<int32_t, int32_t>>())
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->Character = character;
    this->Texture = texture->GetSubtexture(Calc::AttrInt(xml, u"x"), Calc::AttrInt(xml, u"y"), Calc::AttrInt(xml, u"width"), Calc::AttrInt(xml, u"height"), nullptr);
    this->XOffset = Calc::AttrInt(xml, u"xoffset");
    this->YOffset = Calc::AttrInt(xml, u"yoffset");
    this->XAdvance = Calc::AttrInt(xml, u"xadvance");
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PixelFontCharacter::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Monocle::PixelFontCharacter::Texture", this->Texture);
    result.Add("Monocle::PixelFontCharacter::Kerning", this->Kerning);
}
#endif

} // namespace Monocle
