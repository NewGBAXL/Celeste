#pragma once

#include <system/array.h>
#include <cstdint>

#include "Monocle/Collider.h"

namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Color;
class Rectangle;
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft
namespace Monocle
{
class Camera;
class Circle;
class ColliderList;
class Hitbox;
template <typename> class VirtualMap;
} // namespace Monocle

namespace Monocle {

// Token: 0x020000EE RID: 238
class Grid : public Collider
{
    typedef Grid ThisType;
    typedef Collider BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    float get_CellWidth();
    float get_CellHeight();
    int32_t get_CellsX();
    int32_t get_CellsY();
    float get_Width() override;
    void set_Width(float value) override;
    float get_Height() override;
    void set_Height(float value) override;
    bool get_IsEmpty();
    float get_Left() override;
    void set_Left(float value) override;
    float get_Top() override;
    void set_Top(float value) override;
    float get_Right() override;
    void set_Right(float value) override;
    float get_Bottom() override;
    void set_Bottom(float value) override;
    
    System::SharedPtr<VirtualMap<bool>> Data;
    
    Grid(int32_t cellsX, int32_t cellsY, float cellWidth, float cellHeight);
    Grid(float cellWidth, float cellHeight, System::String bitstring);
    Grid(float cellWidth, float cellHeight, System::ArrayPtr<std::vector<bool>> data);
    Grid(float cellWidth, float cellHeight, System::SharedPtr<VirtualMap<bool>> data);
    
    void Extend(int32_t left, int32_t right, int32_t up, int32_t down);
    void LoadBitstring(System::String bitstring);
    System::String GetBitstring();
    void Clear(bool to = false);
    void SetRect(int32_t x, int32_t y, int32_t width, int32_t height, bool to = true);
    bool CheckRect(int32_t x, int32_t y, int32_t width, int32_t height);
    bool CheckColumn(int32_t x);
    bool CheckRow(int32_t y);
    
    bool idx_get(int32_t x, int32_t y);
    void idx_set(int32_t x, int32_t y, bool value);
    
    System::SharedPtr<Collider> Clone() override;
    void Render(System::SharedPtr<Camera> camera, Microsoft::Xna::Framework::Color color) override;
    bool Collide(Microsoft::Xna::Framework::Vector2 point) override;
    bool Collide(Microsoft::Xna::Framework::Rectangle rect) override;
    bool Collide(Microsoft::Xna::Framework::Vector2 from, Microsoft::Xna::Framework::Vector2 to) override;
    bool Collide(System::SharedPtr<Hitbox> hitbox) override;
    bool Collide(System::SharedPtr<Grid> grid) override;
    bool Collide(System::SharedPtr<Circle> circle) override;
    bool Collide(System::SharedPtr<ColliderList> list) override;
    static bool IsBitstringEmpty(System::String bitstring);
    
protected:

    virtual ~Grid();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float pr_CellWidth;
    
    void set_CellWidth(float value);
    
    float pr_CellHeight;
    
    void set_CellHeight(float value);
    
};

} // namespace Monocle


