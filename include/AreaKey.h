#pragma once

#include <system/string.h>
#include <cstdint>

#include "AreaMode.h"

namespace Celeste {

// Token: 0x020002A7 RID: 679
class AreaKey : public System::Object, public System::Details::BoxableObjectBase
{
    typedef AreaKey ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend bool operator ==(AreaKey a, AreaKey b);
    friend bool operator !=(AreaKey a, AreaKey b);
    
public:

    int32_t get_ChapterIndex();
    
    static AreaKey None;
    static AreaKey Default;
    int32_t ID;
    AreaMode Mode;
    
    AreaKey(int32_t id, AreaMode mode = Celeste::AreaMode::Normal);
    
    bool Equals(System::SharedPtr<System::Object> obj) override;
    int32_t GetHashCode() const override;
    
    AreaKey();
    
    System::String ToString() const override;
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::String ToString_NonConst();
    
};

bool operator ==(AreaKey a, AreaKey b);
bool operator !=(AreaKey a, AreaKey b);

} // namespace Celeste


