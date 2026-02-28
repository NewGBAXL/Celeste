#include "DustStyles.h"

#include <system/object_ext.h>
#include <system/collections/dictionary.h>

#include "Session.h"
#include "Monocle/Scene.h"
#include "Monocle/Calc.h"
#include "Level.h"
#include "AreaKey.h"


using namespace Monocle;
namespace Celeste {

RTTI_INFO_IMPL_HASH(3394113538u, ::Celeste::DustStyles::DustStyle, ThisTypeBaseTypesInfo);

DustStyles::DustStyle::DustStyle()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DustStyles::DustStyle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::DustStyles::DustStyle::EdgeColors", this->EdgeColors);
    result.Add("Celeste::DustStyles::DustStyle::EyeColor", this->EyeColor);
}
#endif


System::SharedPtr<System::Collections::Generic::Dictionary<int32_t, DustStyles::DustStyle>> DustStyles::Styles;

DustStyles::__StaticConstructor__ DustStyles::s_constructor__;

DustStyles::DustStyle DustStyles::Get(System::SharedPtr<Session> session)
{
    if (!DustStyles::Styles->ContainsKey(session->Area.ID))
    {
        return DustStyles::Styles->idx_get(3);
    }
    return DustStyles::Styles->idx_get(session->Area.ID);
}

DustStyles::DustStyle DustStyles::Get(System::SharedPtr<Monocle::Scene> scene)
{
    return DustStyles::Get((System::AsCast<Celeste::Level>(scene))->Session);
}

DustStyles::__StaticConstructor__::__StaticConstructor__()
{
    Styles = [&]
    {
        auto dictionary_0 = System::MakeObject<System::Collections::Generic::Dictionary<int32_t, DustStyles::DustStyle>>();
        dictionary_0->data()[3] = [&]{ auto tmp_1 = DustStyles::DustStyle(); tmp_1.EdgeColors = System::MakeArray<Microsoft::Xna::Framework::Vector3>({Calc::HexToColor(u"f25a10").ToVector3(), Calc::HexToColor(u"ff0000").ToVector3(), Calc::HexToColor(u"f21067").ToVector3()}); tmp_1.EyeColor = Microsoft::Xna::Framework::Color::get_Red(); tmp_1.EyeTextures = u"danger/dustcreature/eyes"; return tmp_1; }();
        dictionary_0->data()[5] = [&]{ auto tmp_2 = DustStyles::DustStyle(); tmp_2.EdgeColors = System::MakeArray<Microsoft::Xna::Framework::Vector3>({Calc::HexToColor(u"245ebb").ToVector3(), Calc::HexToColor(u"17a0ff").ToVector3(), Calc::HexToColor(u"17a0ff").ToVector3()}); tmp_2.EyeColor = Calc::HexToColor(u"245ebb"); tmp_2.EyeTextures = u"danger/dustcreature/templeeyes"; return tmp_2; }();
        return dictionary_0;
    }();
}

} // namespace Celeste
