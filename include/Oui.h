#pragma once

#include "Overworld.h"
#include "Monocle/Entity.h"

namespace Celeste
{
class Overworld;
} // namespace Celeste
namespace Monocle
{
class Entity;
} // namespace Monocle
namespace System
{
namespace Collections
{
class IEnumerator;
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x02000301 RID: 769
class Oui : public Monocle::Entity
{
    typedef Oui ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    System::SharedPtr<Celeste::Overworld> get_Overworld();
    bool get_Selected();
    
    bool Focused;
    
    Oui();
    
    virtual bool IsStart(System::SharedPtr<Celeste::Overworld> overworld, Celeste::Overworld::StartMode start);
    virtual System::SharedPtr<System::Collections::IEnumerator> Enter(System::SharedPtr<Oui> from) = 0;
    virtual System::SharedPtr<System::Collections::IEnumerator> Leave(System::SharedPtr<Oui> next) = 0;
    
protected:

    virtual ~Oui();
    
};

} // namespace Celeste


