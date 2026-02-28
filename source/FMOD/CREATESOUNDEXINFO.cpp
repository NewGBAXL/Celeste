#include "FMOD/CREATESOUNDEXINFO.h"

#include "FMOD/TIMEUNIT.h"
#include "FMOD/SOUND_TYPE.h"
#include "FMOD/SOUND_FORMAT.h"
#include "FMOD/CHANNELORDER.h"
#include "FMOD/CHANNELMASK.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(76554872u, ::FMOD::CREATESOUNDEXINFO, ThisTypeBaseTypesInfo);

CREATESOUNDEXINFO::CREATESOUNDEXINFO() : cbsize(0), length(0), fileoffset(0), numchannels(0), defaultfrequency(0)
    , format(((FMOD::SOUND_FORMAT)0)), decodebuffersize(0), initialsubsound(0), numsubsounds(0)
    , inclusionlist(IntPtrZero), inclusionlistnum(0), dlsname(IntPtrZero), encryptionkey(IntPtrZero), maxpolyphony(0)
    , userdata(IntPtrZero), suggestedsoundtype(((FMOD::SOUND_TYPE)0)), fileuserdata(IntPtrZero), filebuffersize(0)
    , channelorder(((FMOD::CHANNELORDER)0)), channelmask(((FMOD::CHANNELMASK)0)), initialsoundgroup(IntPtrZero)
    , initialseekposition(0), initialseekpostype(((FMOD::TIMEUNIT)0)), ignoresetfilesystem(0), audioqueuepolicy(0)
    , minmidigranularity(0), nonblockthreadid(0), fsbguid(IntPtrZero)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void CREATESOUNDEXINFO::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("FMOD::CREATESOUNDEXINFO::format", this->format);
    result.Add("FMOD::CREATESOUNDEXINFO::inclusionlist", this->inclusionlist);
    result.Add("FMOD::CREATESOUNDEXINFO::pcmreadcallback", this->pcmreadcallback);
    result.Add("FMOD::CREATESOUNDEXINFO::pcmsetposcallback", this->pcmsetposcallback);
    result.Add("FMOD::CREATESOUNDEXINFO::nonblockcallback", this->nonblockcallback);
    result.Add("FMOD::CREATESOUNDEXINFO::dlsname", this->dlsname);
    result.Add("FMOD::CREATESOUNDEXINFO::encryptionkey", this->encryptionkey);
    result.Add("FMOD::CREATESOUNDEXINFO::userdata", this->userdata);
    result.Add("FMOD::CREATESOUNDEXINFO::suggestedsoundtype", this->suggestedsoundtype);
    result.Add("FMOD::CREATESOUNDEXINFO::fileuseropen", this->fileuseropen);
    result.Add("FMOD::CREATESOUNDEXINFO::fileuserclose", this->fileuserclose);
    result.Add("FMOD::CREATESOUNDEXINFO::fileuserread", this->fileuserread);
    result.Add("FMOD::CREATESOUNDEXINFO::fileuserseek", this->fileuserseek);
    result.Add("FMOD::CREATESOUNDEXINFO::fileuserasyncread", this->fileuserasyncread);
    result.Add("FMOD::CREATESOUNDEXINFO::fileuserasynccancel", this->fileuserasynccancel);
    result.Add("FMOD::CREATESOUNDEXINFO::fileuserdata", this->fileuserdata);
    result.Add("FMOD::CREATESOUNDEXINFO::channelorder", this->channelorder);
    result.Add("FMOD::CREATESOUNDEXINFO::channelmask", this->channelmask);
    result.Add("FMOD::CREATESOUNDEXINFO::initialsoundgroup", this->initialsoundgroup);
    result.Add("FMOD::CREATESOUNDEXINFO::initialseekpostype", this->initialseekpostype);
    result.Add("FMOD::CREATESOUNDEXINFO::fsbguid", this->fsbguid);
}
#endif

} // namespace FMOD
