#pragma once

#include <system/object_ext.h>
#include <system/details/dispose_guard.h>
#include <system/collections/list.h>
#include <cstdint>

#include "Monocle/Entity.h"
#include "Monocle/Component.h"
#include "Follower.h"

namespace Celeste
{
class Strawberry;
} // namespace Celeste
namespace Monocle
{
class Component;
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000339 RID: 825
class Leader : public Monocle::Component
{
    typedef Leader ThisType;
    typedef Monocle::Component BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static const int32_t MaxPastPoints;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Follower>>> Followers;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> PastPoints;
    Microsoft::Xna::Framework::Vector2 Position;
    
    Leader();
    Leader(Microsoft::Xna::Framework::Vector2 position);
    
    void GainFollower(System::SharedPtr<Follower> follower);
    void LoseFollower(System::SharedPtr<Follower> follower);
    void LoseFollowers();
    void Update() override;
    // Using statement is translated using System::Details::DisposeGuard class which may store exception and then throw from destructor.
    // We block the warnings related as these are false alarms (the exception, if caught, will be re-thrown from the destructor).
    #if defined(__MSVC__)
    #pragma warning( push )
    #pragma warning(disable : 4715)
    #pragma warning(disable : 4700)
    #pragma warning(disable : 4701)
    #elif defined(__GNUC__)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wreturn-type"
    #endif
    template <typename T>
    bool HasFollower()
    {
        {
            System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Follower>>::Enumerator> enumerator = System::ExplicitCast<System::Collections::Generic::List<System::SharedPtr<Follower>>::Enumerator>(this->Followers->GetEnumerator());
            // Clearing resources under 'using' statement
            System::Details::DisposeGuard<1> __dispose_guard_0({ enumerator});
            // ------------------------------------------
            
            try
            {
                while (enumerator->MoveNext())
                {
                    if (System::ObjectExt::Is<T>(enumerator->get_Current()->get_Entity()))
                    {
                        return true;
                    }
                }
            }
            catch(...)
            {
                __dispose_guard_0.SetCurrentException(std::current_exception());
            }
        }
        return false;
    }
    #if defined(__MSVC__)
    #pragma warning( pop )
    #elif defined(__GNUC__)
    #pragma GCC diagnostic pop
    #endif
    
    void TransferFollowers();
    static void StoreStrawberries(System::SharedPtr<Leader> leader);
    static void RestoreStrawberries(System::SharedPtr<Leader> leader);
    
protected:

    virtual ~Leader();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Strawberry>>> storedBerries;
    static System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> storedOffsets;
    
};

} // namespace Celeste


