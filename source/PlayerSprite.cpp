#include "PlayerSprite.h"

#include <xml/xml_node_list.h>
#include <xml/xml_node.h>
#include <system/string_comparison.h>
#include <system/string_comparer.h>
#include <system/scope_guard.h>
#include <system/primitive_types.h>
#include <system/convert.h>

#include "PlayerSpriteMode.h"
#include "PlayerAnimMetadata.h"
#include "Monocle/SpriteDataSource.h"
#include "Monocle/SpriteData.h"
#include "Monocle/SpriteBank.h"
#include "Monocle/MTexture.h"
#include "Monocle/Image.h"
#include "Monocle/Calc.h"
#include "Monocle/Atlas.h"
#include "GFX.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(4188298831u, ::Celeste::PlayerSprite, ThisTypeBaseTypesInfo);

const System::String PlayerSprite::Idle = u"idle";
const System::String PlayerSprite::Shaking = u"shaking";
const System::String PlayerSprite::FrontEdge = u"edge";
const System::String PlayerSprite::LookUp = u"lookUp";
const System::String PlayerSprite::Walk = u"walk";
const System::String PlayerSprite::RunSlow = u"runSlow";
const System::String PlayerSprite::RunFast = u"runFast";
const System::String PlayerSprite::RunWind = u"runWind";
const System::String PlayerSprite::RunStumble = u"runStumble";
const System::String PlayerSprite::JumpSlow = u"jumpSlow";
const System::String PlayerSprite::FallSlow = u"fallSlow";
const System::String PlayerSprite::Fall = u"fall";
const System::String PlayerSprite::JumpFast = u"jumpFast";
const System::String PlayerSprite::FallFast = u"fallFast";
const System::String PlayerSprite::FallBig = u"bigFall";
const System::String PlayerSprite::LandInPose = u"fallPose";
const System::String PlayerSprite::Tired = u"tired";
const System::String PlayerSprite::TiredStill = u"tiredStill";
const System::String PlayerSprite::WallSlide = u"wallslide";
const System::String PlayerSprite::ClimbUp = u"climbUp";
const System::String PlayerSprite::ClimbDown = u"climbDown";
const System::String PlayerSprite::ClimbLookBackStart = u"climbLookBackStart";
const System::String PlayerSprite::ClimbLookBack = u"climbLookBack";
const System::String PlayerSprite::Dangling = u"dangling";
const System::String PlayerSprite::Duck = u"duck";
const System::String PlayerSprite::Dash = u"dash";
const System::String PlayerSprite::Sleep = u"sleep";
const System::String PlayerSprite::Sleeping = u"asleep";
const System::String PlayerSprite::Flip = u"flip";
const System::String PlayerSprite::Skid = u"skid";
const System::String PlayerSprite::DreamDashIn = u"dreamDashIn";
const System::String PlayerSprite::DreamDashLoop = u"dreamDashLoop";
const System::String PlayerSprite::DreamDashOut = u"dreamDashOut";
const System::String PlayerSprite::SwimIdle = u"swimIdle";
const System::String PlayerSprite::SwimUp = u"swimUp";
const System::String PlayerSprite::SwimDown = u"swimDown";
const System::String PlayerSprite::StartStarFly = u"startStarFly";
const System::String PlayerSprite::StarFly = u"starFly";
const System::String PlayerSprite::StarMorph = u"starMorph";
const System::String PlayerSprite::IdleCarry = u"idle_carry";
const System::String PlayerSprite::RunCarry = u"runSlow_carry";
const System::String PlayerSprite::JumpCarry = u"jumpSlow_carry";
const System::String PlayerSprite::FallCarry = u"fallSlow_carry";
const System::String PlayerSprite::PickUp = u"pickup";
const System::String PlayerSprite::Throw = u"throw";
const System::String PlayerSprite::Launch = u"launch";
const System::String PlayerSprite::TentacleGrab = u"tentacle_grab";
const System::String PlayerSprite::TentacleGrabbed = u"tentacle_grabbed";
const System::String PlayerSprite::TentaclePull = u"tentacle_pull";
const System::String PlayerSprite::TentacleDangling = u"tentacle_dangling";
const System::String PlayerSprite::SitDown = u"sitDown";
System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<PlayerAnimMetadata>>> PlayerSprite::FrameMetadata = System::MakeObject<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<PlayerAnimMetadata>>>(System::StringComparer::get_OrdinalIgnoreCase());

PlayerSpriteMode PlayerSprite::get_Mode()
{
    return pr_Mode;
}

void PlayerSprite::set_Mode(PlayerSpriteMode value)
{
    pr_Mode = value;
}

Microsoft::Xna::Framework::Vector2 PlayerSprite::get_HairOffset()
{
    System::SharedPtr<PlayerAnimMetadata> playerAnimMetadata;
    if (this->Texture != nullptr && PlayerSprite::FrameMetadata->TryGetValue(this->Texture->AtlasPath, playerAnimMetadata))
    {
        return playerAnimMetadata->HairOffset;
    }
    return Microsoft::Xna::Framework::Vector2::get_Zero();
}

float PlayerSprite::get_CarryYOffset()
{
    System::SharedPtr<PlayerAnimMetadata> playerAnimMetadata;
    if (this->Texture != nullptr && PlayerSprite::FrameMetadata->TryGetValue(this->Texture->AtlasPath, playerAnimMetadata))
    {
        return (float)playerAnimMetadata->CarryYOffset * this->Scale.Y;
    }
    return 0.f;
}

int32_t PlayerSprite::get_HairFrame()
{
    System::SharedPtr<PlayerAnimMetadata> playerAnimMetadata;
    if (this->Texture != nullptr && PlayerSprite::FrameMetadata->TryGetValue(this->Texture->AtlasPath, playerAnimMetadata))
    {
        return playerAnimMetadata->Frame;
    }
    return 0;
}

bool PlayerSprite::get_HasHair()
{
    System::SharedPtr<PlayerAnimMetadata> playerAnimMetadata;
    return this->Texture != nullptr && PlayerSprite::FrameMetadata->TryGetValue(this->Texture->AtlasPath, playerAnimMetadata) && playerAnimMetadata->HasHair;
}

bool PlayerSprite::get_Running()
{
    return Monocle::Sprite::get_LastAnimationID() != nullptr && (Monocle::Sprite::get_LastAnimationID() == u"flip" || Monocle::Sprite::get_LastAnimationID().StartsWith(u"run"));
}

bool PlayerSprite::get_DreamDashing()
{
    return Monocle::Sprite::get_LastAnimationID() != nullptr && Monocle::Sprite::get_LastAnimationID().StartsWith(u"dreamDash");
}

PlayerSprite::PlayerSprite(PlayerSpriteMode mode) : Sprite(nullptr, nullptr), pr_Mode(((Celeste::PlayerSpriteMode)0))
    , HairCount(4)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->set_Mode(mode);
    System::String id = u"";
    if (mode == Celeste::PlayerSpriteMode::Madeline)
    {
        id = u"player";
    }
    else if (mode == Celeste::PlayerSpriteMode::MadelineNoBackpack)
    {
        id = u"player_no_backpack";
    }
    else if (mode == Celeste::PlayerSpriteMode::Badeline)
    {
        id = u"badeline";
    }
    else if (mode == Celeste::PlayerSpriteMode::MadelineAsBadeline)
    {
        id = u"player_badeline";
    }
    else if (mode == Celeste::PlayerSpriteMode::Playback)
    {
        id = u"player_playback";
    }
    this->spriteName = id;
    GFX::SpriteBank->CreateOn(System::MakeSharedPtr(this), id);
}

void PlayerSprite::Render()
{
    Microsoft::Xna::Framework::Vector2 renderPosition = Monocle::Sprite::get_RenderPosition();
    Monocle::Sprite::set_RenderPosition(Calc::Floor(Monocle::Sprite::get_RenderPosition()));
    Monocle::Image::Render();
    Monocle::Sprite::set_RenderPosition(renderPosition);
}

void PlayerSprite::CreateFramesMetadata(System::String sprite)
{
    auto spriteDataSource_enumerator = (GFX::SpriteBank->SpriteData->idx_get(sprite)->Sources)->GetEnumerator();
    while (spriteDataSource_enumerator->MoveNext())
    {
        auto&& spriteDataSource = spriteDataSource_enumerator->get_Current();
        
        System::SharedPtr<System::Xml::XmlElement> xmlElement = spriteDataSource->XML->idx_get(u"Metadata");
        System::String str = spriteDataSource->Path;
        if (xmlElement != nullptr)
        {
            if (!System::String::IsNullOrEmpty(spriteDataSource->OverridePath))
            {
                str = spriteDataSource->OverridePath;
            }
            
            {
                auto obj_enumerator = (xmlElement->GetElementsByTagName(u"Frames"))->GetEnumerator();
                while (obj_enumerator->MoveNext())
                {
                    auto&& obj = obj_enumerator->get_Current();
                    
                    System::SharedPtr<System::Xml::XmlElement> xml = System::ExplicitCast<System::Xml::XmlElement>(obj);
                    System::String text = str + Calc::Attr(xml, u"path", u"");
                    System::ArrayPtr<System::String> array = Calc::Attr(xml, u"hair").Split(System::MakeArray<char16_t>({u'|'}));
                    System::ArrayPtr<System::String> array2 = Calc::Attr(xml, u"carry", u"").Split(System::MakeArray<char16_t>({u','}));
                    for (int32_t i = 0; i < System::Math::Max(array->get_Length(), array2->get_Length()); i++)
                    {
                        System::SharedPtr<PlayerAnimMetadata> playerAnimMetadata = System::MakeObject<PlayerAnimMetadata>();
                        System::String text2 = text + ((i < 10) ? System::String(u"0") : System::String(u"")) + i;
                        if (i == 0 && !GFX::Game->Has(text2))
                        {
                            text2 = text;
                        }
                        PlayerSprite::FrameMetadata->idx_set(text2, playerAnimMetadata);
                        if (i < array->get_Length())
                        {
                            if (array[i].Equals(u"x", System::StringComparison::OrdinalIgnoreCase) || array[i].get_Length() <= 0)
                            {
                                playerAnimMetadata->HasHair = false;
                            }
                            else
                            {
                                System::ArrayPtr<System::String> array3 = array[i].Split(System::MakeArray<char16_t>({u':'}));
                                System::ArrayPtr<System::String> array4 = array3[0].Split(System::MakeArray<char16_t>({u','}));
                                playerAnimMetadata->HasHair = true;
                                playerAnimMetadata->HairOffset = Microsoft::Xna::Framework::Vector2((float)System::Convert::ToInt32(array4[0]), (float)System::Convert::ToInt32(array4[1]));
                                playerAnimMetadata->Frame = ((array3->get_Length() >= 2) ? System::Convert::ToInt32(array3[1]) : 0);
                            }
                        }
                        if (i < array2->get_Length() && array2[i].get_Length() > 0)
                        {
                            playerAnimMetadata->CarryYOffset = System::Int32::Parse(array2[i]);
                        }
                    }
                }
            }
        }
    }
}

void PlayerSprite::ClearFramesMetadata()
{
    PlayerSprite::FrameMetadata->Clear();
}

PlayerSprite::~PlayerSprite()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void PlayerSprite::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Monocle::Sprite::GetSharedMembers(result);
    
    result.Add("Celeste::PlayerSprite::pr_Mode", this->pr_Mode);
}
#endif

} // namespace Celeste
