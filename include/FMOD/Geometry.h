#pragma once

#include <system/array.h>
#include <cstdint>

#include "FMOD/HandleBase.h"

namespace FMOD
{
enum class RESULT;
class VECTOR;
} // namespace FMOD

namespace FMOD {

// Token: 0x02000049 RID: 73
class Geometry : public HandleBase
{
    typedef Geometry ThisType;
    typedef HandleBase BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    RESULT release();
    RESULT addPolygon(float directocclusion, float reverbocclusion, bool doublesided, int32_t numvertices, System::ArrayPtr<VECTOR> vertices, int32_t& polygonindex);
    RESULT getNumPolygons(int32_t& numpolygons);
    RESULT getMaxPolygons(int32_t& maxpolygons, int32_t& maxvertices);
    RESULT getPolygonNumVertices(int32_t index, int32_t& numvertices);
    RESULT setPolygonVertex(int32_t index, int32_t vertexindex, VECTOR& vertex);
    RESULT getPolygonVertex(int32_t index, int32_t vertexindex, VECTOR& vertex);
    RESULT setPolygonAttributes(int32_t index, float directocclusion, float reverbocclusion, bool doublesided);
    RESULT getPolygonAttributes(int32_t index, float& directocclusion, float& reverbocclusion, bool& doublesided);
    RESULT setActive(bool active);
    RESULT getActive(bool& active);
    RESULT setRotation(VECTOR& forward, VECTOR& up);
    RESULT getRotation(VECTOR& forward, VECTOR& up);
    RESULT setPosition(VECTOR& position);
    RESULT getPosition(VECTOR& position);
    RESULT setScale(VECTOR& scale);
    RESULT getScale(VECTOR& scale);
    RESULT save(IntPtr data, int32_t& datasize);
    RESULT setUserData(IntPtr userdata);
    RESULT getUserData(IntPtr& userdata);
    
    Geometry(IntPtr raw);
    
private:

    static RESULT FMOD_Geometry_Release(IntPtr geometry);
    static RESULT FMOD_Geometry_AddPolygon(IntPtr geometry, float directocclusion, float reverbocclusion, bool doublesided, int32_t numvertices, System::ArrayPtr<VECTOR> vertices, int32_t& polygonindex);
    static RESULT FMOD_Geometry_GetNumPolygons(IntPtr geometry, int32_t& numpolygons);
    static RESULT FMOD_Geometry_GetMaxPolygons(IntPtr geometry, int32_t& maxpolygons, int32_t& maxvertices);
    static RESULT FMOD_Geometry_GetPolygonNumVertices(IntPtr geometry, int32_t index, int32_t& numvertices);
    static RESULT FMOD_Geometry_SetPolygonVertex(IntPtr geometry, int32_t index, int32_t vertexindex, VECTOR& vertex);
    static RESULT FMOD_Geometry_GetPolygonVertex(IntPtr geometry, int32_t index, int32_t vertexindex, VECTOR& vertex);
    static RESULT FMOD_Geometry_SetPolygonAttributes(IntPtr geometry, int32_t index, float directocclusion, float reverbocclusion, bool doublesided);
    static RESULT FMOD_Geometry_GetPolygonAttributes(IntPtr geometry, int32_t index, float& directocclusion, float& reverbocclusion, bool& doublesided);
    static RESULT FMOD_Geometry_SetActive(IntPtr geometry, bool active);
    static RESULT FMOD_Geometry_GetActive(IntPtr geometry, bool& active);
    static RESULT FMOD_Geometry_SetRotation(IntPtr geometry, VECTOR& forward, VECTOR& up);
    static RESULT FMOD_Geometry_GetRotation(IntPtr geometry, VECTOR& forward, VECTOR& up);
    static RESULT FMOD_Geometry_SetPosition(IntPtr geometry, VECTOR& position);
    static RESULT FMOD_Geometry_GetPosition(IntPtr geometry, VECTOR& position);
    static RESULT FMOD_Geometry_SetScale(IntPtr geometry, VECTOR& scale);
    static RESULT FMOD_Geometry_GetScale(IntPtr geometry, VECTOR& scale);
    static RESULT FMOD_Geometry_Save(IntPtr geometry, IntPtr data, int32_t& datasize);
    static RESULT FMOD_Geometry_SetUserData(IntPtr geometry, IntPtr userdata);
    static RESULT FMOD_Geometry_GetUserData(IntPtr geometry, IntPtr& userdata);
    
};

} // namespace FMOD


