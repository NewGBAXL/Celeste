#pragma once

#include <system/nullable.h>
#include <system/collections/icomparer.h>
#include <system/array.h>
#include <cstdint>

namespace Celeste
{
class Level;
} // namespace Celeste
namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class List;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

// Token: 0x0200028D RID: 653
class Pathfinder : public System::Object
{
    typedef Pathfinder ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class Tile : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Tile ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        bool Solid;
        int32_t Cost;
        System::Nullable<Microsoft::Xna::Framework::Point> Parent;
        
        Tile();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class PointMapComparer : public System::Collections::Generic::IComparer<Microsoft::Xna::Framework::Point>
    {
        typedef PointMapComparer ThisType;
        typedef System::Collections::Generic::IComparer<Microsoft::Xna::Framework::Point> BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        PointMapComparer(System::ArrayPtr<std::vector<Pathfinder::Tile>> map);
        
        int32_t Compare(const Microsoft::Xna::Framework::Point& a, const Microsoft::Xna::Framework::Point& b) const override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::ArrayPtr<std::vector<Pathfinder::Tile>> map;
        
    };
    
    
public:

    bool DebugRenderEnabled;
    
    Pathfinder(System::SharedPtr<Level> level);
    
    bool Find(System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>>& path, Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to, bool fewerTurns = true, bool logging = false);
    void Render();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    static System::ArrayPtr<Microsoft::Xna::Framework::Point> directions;
    static const int32_t MapSize;
    System::SharedPtr<Level> level;
    System::ArrayPtr<std::vector<Pathfinder::Tile>> map;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Point>> active;
    System::SharedPtr<Pathfinder::PointMapComparer> comparer;
    System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Vector2>> lastPath;
    Microsoft::Xna::Framework::Point debugLastStart;
    Microsoft::Xna::Framework::Point debugLastEnd;
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


