#include "ReturnMapHint.h"

#include <system/scope_guard.h>

#include "Tags.h"
#include "Session.h"
#include "SaveData.h"
#include "MTN.h"
#include "Monocle/Scene.h"
#include "Monocle/MTexture.h"
#include "Monocle/BitTag.h"
#include "Monocle/Atlas.h"
#include "ModeProperties.h"
#include "Level.h"
#include "Language.h"
#include "GFX.h"
#include "Dialog.h"
#include "CheckpointData.h"
#include "AreaMode.h"
#include "AreaKey.h"
#include "AreaData.h"
#include "ActiveFont.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(819915434u, ::Celeste::ReturnMapHint, ThisTypeBaseTypesInfo);

ReturnMapHint::ReturnMapHint()
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    Monocle::Entity::set_Tag(BitTag::to_Int32(Tags::HUD));
}

void ReturnMapHint::Added(System::SharedPtr<Monocle::Scene> scene)
{
    Monocle::Entity::Added(scene);
    System::SharedPtr<Session> session = (System::AsCast<Celeste::Level>(Monocle::Entity::get_Scene()))->Session;
    AreaKey area = session->Area;
    System::SharedPtr<System::Collections::Generic::HashSet<System::String>> checkpoints = SaveData::Instance->GetCheckpoints(area);
    System::SharedPtr<CheckpointData> checkpointData;
    System::SharedPtr<ModeProperties> modeProperties = AreaData::Areas->idx_get(area.ID)->Mode[(int32_t)area.Mode];
    if (modeProperties->Checkpoints != nullptr)
    {
        for (System::SharedPtr<CheckpointData> checkpointData2 : modeProperties->Checkpoints)
        {
            if (session->LevelFlags->Contains(checkpointData2->Level) && checkpoints->Contains(checkpointData2->Level))
            {
                checkpointData = checkpointData2;
            }
        }
        
    }
    System::String text = System::ObjectExt::ToString(area);
    if (checkpointData != nullptr)
    {
        text = text + u"_" + checkpointData->Level;
    }
    if (MTN::Checkpoints->Has(text))
    {
        this->checkpoint = MTN::Checkpoints->idx_get(text);
    }
}

System::String ReturnMapHint::GetCheckpointPreviewName(AreaKey area, System::String level)
{
    if (level == nullptr)
    {
        return System::ObjectExt::ToString(area);
    }
    return System::ObjectExt::ToString(area) + u"_" + level;
}

System::SharedPtr<Monocle::MTexture> ReturnMapHint::GetCheckpointPreview(AreaKey area, System::String level)
{
    System::String checkpointPreviewName = ReturnMapHint::GetCheckpointPreviewName(area, level);
    if (MTN::Checkpoints->Has(checkpointPreviewName))
    {
        return MTN::Checkpoints->idx_get(checkpointPreviewName);
    }
    return nullptr;
}

void ReturnMapHint::Render()
{
    System::SharedPtr<MTexture> mtexture = GFX::Gui->idx_get(u"checkpoint");
    System::String text = Dialog::Clean(u"MENU_RETURN_INFO", nullptr);
    System::SharedPtr<MTexture> mtexture2 = MTN::Checkpoints->idx_get(u"polaroid");
    float num = ActiveFont::Measure(text).X * 0.75f;
    if (this->checkpoint != nullptr)
    {
        float num2 = (float)mtexture2->get_Width() * 0.25f;
        Microsoft::Xna::Framework::Vector2 value((1920.f - num - num2 - 64.f) / 2.f, 730.f);
        float num3 = 720.f / (float)this->checkpoint->get_ClipRect().Width;
        ActiveFont::DrawOutline(text, value + Microsoft::Xna::Framework::Vector2(num / 2.f, 0.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.75f, Microsoft::Xna::Framework::Color::get_LightGray(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
        value.X += num + 64.f;
        mtexture2->DrawCentered(value + Microsoft::Xna::Framework::Vector2(num2 / 2.f, 0.f), Microsoft::Xna::Framework::Color::get_White(), 0.25f, 0.1f);
        this->checkpoint->DrawCentered(value + Microsoft::Xna::Framework::Vector2(num2 / 2.f, 0.f), Microsoft::Xna::Framework::Color::get_White(), 0.25f * num3, 0.1f);
        mtexture->DrawCentered(value + Microsoft::Xna::Framework::Vector2(num2 * 0.8f, (float)mtexture2->get_Height() * 0.25f * 0.5f * 0.8f), Microsoft::Xna::Framework::Color::get_White(), 0.75f);
        return;
    }
    float num4 = (float)mtexture->get_Width() * 0.75f;
    Microsoft::Xna::Framework::Vector2 value2((1920.f - num - num4 - 64.f) / 2.f, 730.f);
    ActiveFont::DrawOutline(text, value2 + Microsoft::Xna::Framework::Vector2(num / 2.f, 0.f), Microsoft::Xna::Framework::Vector2(0.5f, 0.5f), Microsoft::Xna::Framework::Vector2::get_One() * 0.75f, Microsoft::Xna::Framework::Color::get_LightGray(), 2.f, Microsoft::Xna::Framework::Color::get_Black());
    value2.X += num + 64.f;
    mtexture->DrawCentered(value2 + Microsoft::Xna::Framework::Vector2(num4 * 0.5f, 0.f), Microsoft::Xna::Framework::Color::get_White(), 0.75f);
}

ReturnMapHint::~ReturnMapHint()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void ReturnMapHint::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Entity::GetSharedMembers(result);
    
    result.Add("Celeste::ReturnMapHint::checkpoint", this->checkpoint);
}
#endif

} // namespace Celeste
