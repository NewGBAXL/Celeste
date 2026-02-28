#include "FMOD/DSP_DESCRIPTION.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(117932802u, ::FMOD::DSP_DESCRIPTION, ThisTypeBaseTypesInfo);

DSP_DESCRIPTION::DSP_DESCRIPTION() : pluginsdkversion(0), version(0), numinputbuffers(0), numoutputbuffers(0)
    , numparameters(0), paramdesc(IntPtrZero), userdata(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void DSP_DESCRIPTION::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::DSP_DESCRIPTION::name", this->name);
    result.Add("FMOD::DSP_DESCRIPTION::create", this->create);
    result.Add("FMOD::DSP_DESCRIPTION::release", this->release);
    result.Add("FMOD::DSP_DESCRIPTION::reset", this->reset);
    result.Add("FMOD::DSP_DESCRIPTION::read", this->read);
    result.Add("FMOD::DSP_DESCRIPTION::process", this->process);
    result.Add("FMOD::DSP_DESCRIPTION::setposition", this->setposition);
    result.Add("FMOD::DSP_DESCRIPTION::paramdesc", this->paramdesc);
    result.Add("FMOD::DSP_DESCRIPTION::setparameterfloat", this->setparameterfloat);
    result.Add("FMOD::DSP_DESCRIPTION::setparameterint", this->setparameterint);
    result.Add("FMOD::DSP_DESCRIPTION::setparameterbool", this->setparameterbool);
    result.Add("FMOD::DSP_DESCRIPTION::setparameterdata", this->setparameterdata);
    result.Add("FMOD::DSP_DESCRIPTION::getparameterfloat", this->getparameterfloat);
    result.Add("FMOD::DSP_DESCRIPTION::getparameterint", this->getparameterint);
    result.Add("FMOD::DSP_DESCRIPTION::getparameterbool", this->getparameterbool);
    result.Add("FMOD::DSP_DESCRIPTION::getparameterdata", this->getparameterdata);
    result.Add("FMOD::DSP_DESCRIPTION::shouldiprocess", this->shouldiprocess);
    result.Add("FMOD::DSP_DESCRIPTION::userdata", this->userdata);
    result.Add("FMOD::DSP_DESCRIPTION::sys_register", this->sys_register);
    result.Add("FMOD::DSP_DESCRIPTION::sys_deregister", this->sys_deregister);
    result.Add("FMOD::DSP_DESCRIPTION::sys_mix", this->sys_mix);
}
#endif

} // namespace FMOD
