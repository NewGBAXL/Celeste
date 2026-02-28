#pragma once

#include <system/string.h>
#include <system/exceptions.h>

namespace Monocle {

// Token: 0x0200012B RID: 299
class ErrorLog
{
    typedef ErrorLog ThisType;
    
public:

    static const System::String Filename;
    static const System::String Marker;
    
    static void Write(System::Exception e);
    static void Write(System::String str);
    static void Open();
    
public:
    ErrorLog() = delete;
};

} // namespace Monocle


