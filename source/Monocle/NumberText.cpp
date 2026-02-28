#include "Monocle/NumberText.h"

#include <system/scope_guard.h>
#include <system/convert.h>

#include "Monocle/Draw.h"
#include "Monocle/Calc.h"

namespace Monocle {

RTTI_INFO_IMPL_HASH(2292449775u, ::Monocle::NumberText, ThisTypeBaseTypesInfo);

int32_t NumberText::get_Value()
{
    return this->value;
}

void NumberText::set_Value(int32_t value)
{
    if (this->value != value)
    {
        int32_t obj = this->value;
        this->value = value;
        this->UpdateString();
        if (this->OnValueUpdate != nullptr)
        {
            this->OnValueUpdate(obj);
        }
    }
}

float NumberText::get_Width()
{
    return this->font->MeasureString(this->drawString).X;
}

float NumberText::get_Height()
{
    return this->font->MeasureString(this->drawString).Y;
}

NumberText::NumberText(System::SharedPtr<Microsoft::Xna::Framework::Graphics::SpriteFont> font, System::String prefix, int32_t value, bool centered /* = false*/)
    : GraphicsComponent(false), value(0), centered(false)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->font = font;
    this->prefix = prefix;
    this->value = value;
    this->centered = centered;
    this->UpdateString();
}

void NumberText::UpdateString()
{
    this->drawString = this->prefix + System::Convert::ToString(this->value);
    if (this->centered)
    {
        this->Origin = Calc::Floor((this->font->MeasureString(this->drawString) / 2.f));
    }
}

void NumberText::Render()
{
    Draw::get_SpriteBatch()->DrawString(this->font, this->drawString, Monocle::GraphicsComponent::get_RenderPosition(), this->Color, this->Rotation, this->Origin, this->Scale, this->Effects, 0.f);
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void NumberText::GetSharedMembers(System::Object::shared_members_type& result) const
{
    GraphicsComponent::GetSharedMembers(result);
    
    result.Add("Monocle::NumberText::OnValueUpdate", this->OnValueUpdate);
    result.Add("Monocle::NumberText::font", this->font);
}
#endif

} // namespace Monocle
