#pragma once

#include <system/string.h>
#include <cstdint>

namespace Celeste {

// Token: 0x020001F0 RID: 496
class AutoSplitterInfo : public System::Object
{
    typedef AutoSplitterInfo ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    int32_t Chapter;
    int32_t Mode;
    System::String Level;
    bool TimerActive;
    bool ChapterStarted;
    bool ChapterComplete;
    int64_t ChapterTime;
    int32_t ChapterStrawberries;
    bool ChapterCassette;
    bool ChapterHeart;
    int64_t FileTime;
    int32_t FileStrawberries;
    int32_t FileCassettes;
    int32_t FileHearts;
    
    void Update();
    
    AutoSplitterInfo();
    
};

} // namespace Celeste


