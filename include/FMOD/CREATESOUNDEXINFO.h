#pragma once

#include <system/object.h>
#include <system/enum_helpers.h>
#include <cstdint>

#include "FMOD/StringWrapper.h"
#include "FMOD/SOUND_PCMSETPOSCALLBACK.h"
#include "FMOD/SOUND_PCMREADCALLBACK.h"
#include "FMOD/SOUND_NONBLOCKCALLBACK.h"
#include "FMOD/FILE_SEEKCALLBACK.h"
#include "FMOD/FILE_READCALLBACK.h"
#include "FMOD/FILE_OPENCALLBACK.h"
#include "FMOD/FILE_CLOSECALLBACK.h"
#include "FMOD/FILE_ASYNCREADCALLBACK.h"
#include "FMOD/FILE_ASYNCCANCELCALLBACK.h"

namespace FMOD
{
enum class CHANNELMASK : uint32_t;
enum class CHANNELORDER;
enum class RESULT;
enum class SOUND_FORMAT;
enum class SOUND_TYPE;
enum class TIMEUNIT : uint32_t;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000038 RID: 56
class CREATESOUNDEXINFO : public System::Object, public System::Details::BoxableObjectBase
{
    typedef CREATESOUNDEXINFO ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t cbsize;
    uint32_t length;
    uint32_t fileoffset;
    int32_t numchannels;
    int32_t defaultfrequency;
    SOUND_FORMAT format;
    uint32_t decodebuffersize;
    int32_t initialsubsound;
    int32_t numsubsounds;
    IntPtr inclusionlist;
    int32_t inclusionlistnum;
    SOUND_PCMREADCALLBACK pcmreadcallback;
    SOUND_PCMSETPOSCALLBACK pcmsetposcallback;
    SOUND_NONBLOCKCALLBACK nonblockcallback;
    IntPtr dlsname;
    IntPtr encryptionkey;
    int32_t maxpolyphony;
    IntPtr userdata;
    SOUND_TYPE suggestedsoundtype;
    FILE_OPENCALLBACK fileuseropen;
    FILE_CLOSECALLBACK fileuserclose;
    FILE_READCALLBACK fileuserread;
    FILE_SEEKCALLBACK fileuserseek;
    FILE_ASYNCREADCALLBACK fileuserasyncread;
    FILE_ASYNCCANCELCALLBACK fileuserasynccancel;
    IntPtr fileuserdata;
    int32_t filebuffersize;
    CHANNELORDER channelorder;
    CHANNELMASK channelmask;
    IntPtr initialsoundgroup;
    uint32_t initialseekposition;
    TIMEUNIT initialseekpostype;
    int32_t ignoresetfilesystem;
    uint32_t audioqueuepolicy;
    uint32_t minmidigranularity;
    int32_t nonblockthreadid;
    IntPtr fsbguid;
    
    CREATESOUNDEXINFO();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace FMOD


