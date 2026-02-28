#pragma once

#include <system/array.h>
#include <cstdint>

#include "ClutterBlock.h"

namespace Celeste
{
class Level;
} // namespace Celeste
namespace Monocle
{
class MTexture;
} // namespace Monocle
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

// Token: 0x02000309 RID: 777
class ClutterBlockGenerator
{
    typedef ClutterBlockGenerator ThisType;
    
private:

    class Tile : public System::Object, public System::Details::BoxableObjectBase
    {
        typedef Tile ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        bool get_Empty();
        
        int32_t Color;
        bool Wall;
        System::SharedPtr<ClutterBlock> Block;
        
        Tile();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class TextureSet : public System::Object
    {
        typedef TextureSet ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t Columns;
        int32_t Rows;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Monocle::MTexture>>> textures;
        
        TextureSet();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    static void Init(System::SharedPtr<Level> lvl);
    static void Dispose();
    static void Add(int32_t x, int32_t y, int32_t w, int32_t h, ClutterBlock::Colors color);
    static void Generate();
    
private:

    static System::SharedPtr<Level> level;
    static System::ArrayPtr<std::vector<ClutterBlockGenerator::Tile>> tiles;
    static System::SharedPtr<System::Collections::Generic::List<Microsoft::Xna::Framework::Point>> active;
    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<ClutterBlockGenerator::TextureSet>>>>> textures;
    static int32_t columns;
    static int32_t rows;
    static System::ArrayPtr<bool> enabled;
    static bool initialized;
    
    static void SetAboveToOnGround(System::SharedPtr<ClutterBlock> block);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
public:
    ClutterBlockGenerator() = delete;
};

} // namespace Celeste


