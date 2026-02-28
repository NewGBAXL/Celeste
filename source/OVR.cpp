#include "OVR.h"

#include <system/string.h>
#include <system/io/path.h>

#include "Monocle/Atlas.h"


using namespace Monocle;
namespace Celeste {

bool OVR::pr_Loaded = false;
System::SharedPtr<Monocle::Atlas> OVR::Atlas;

bool OVR::get_Loaded()
{
    return pr_Loaded;
}

void OVR::set_Loaded(bool value)
{
    pr_Loaded = value;
}

void OVR::Load()
{
    OVR::Atlas = Monocle::Atlas::FromAtlas(System::IO::Path::Combine(u"Graphics", u"Atlases", u"Overworld"), Monocle::Atlas::AtlasDataFormat::PackerNoAtlas);
    OVR::set_Loaded(true);
}

void OVR::Unload()
{
    OVR::Atlas->Dispose();
    OVR::Atlas.reset();
    OVR::set_Loaded(false);
}

} // namespace Celeste
