#pragma once

#include <system/string.h>

namespace Monocle
{
class PixelFont;
} // namespace Monocle
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename, typename> class Dictionary;
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200030F RID: 783
class Fonts
{
    typedef Fonts ThisType;
    
public:

    static System::SharedPtr<Monocle::PixelFont> Load(System::String face);
    static System::SharedPtr<Monocle::PixelFont> Get(System::String face);
    static void Unload(System::String face);
    static void Reload();
    static void Prepare();
    static void Log();
    
private:

    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<System::Collections::Generic::List<System::String>>>> paths;
    static System::SharedPtr<System::Collections::Generic::Dictionary<System::String, System::SharedPtr<Monocle::PixelFont>>> loadedFonts;
    
public:
    Fonts() = delete;
};

} // namespace Celeste


