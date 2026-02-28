#pragma once

#include <system/string.h>
#include <cstdint>

namespace Celeste {

// Token: 0x0200031A RID: 794
class EntityID : public System::Object, public System::Details::BoxableObjectBase
{
    typedef EntityID ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::String get_Key();
    void set_Key(System::String value);
    
    static EntityID None;
    System::String Level;
    int32_t ID;
    
    EntityID(System::String level, int32_t entityID);
    
    int32_t GetHashCode() const override;
    
    EntityID();
    
    System::String ToString() const override;
    
private:

    System::String ToString_NonConst();
    
};

} // namespace Celeste


