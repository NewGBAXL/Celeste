#pragma once

#include <system/object.h>

namespace Celeste {

// Token: 0x02000140 RID: 320
class DisconnectedControllerUI : public System::Object
{
    typedef DisconnectedControllerUI ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    DisconnectedControllerUI();
    
    void Update();
    void Render();
    static void CheckGamepadDisconnect();
    
protected:

    virtual ~DisconnectedControllerUI();
    
private:

    float fade;
    bool closing;
    
    void OnClose();
    static bool IsGamepadConnected();
    static bool RequiresGamepad();
    
};

} // namespace Celeste


