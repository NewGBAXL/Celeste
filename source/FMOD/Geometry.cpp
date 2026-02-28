#include "FMOD/Geometry.h"

#include "FMOD/VECTOR.h"
#include "FMOD/RESULT.h"

namespace FMOD {

RTTI_INFO_IMPL_HASH(4161588014u, ::FMOD::Geometry, ThisTypeBaseTypesInfo);

RESULT Geometry::release()
{
    RESULT result = Geometry::FMOD_Geometry_Release(FMOD::HandleBase::getRaw());
    if (result == FMOD::RESULT::OK)
    {
        this->rawPtr = IntPtrZero;
    }
    return result;
}

RESULT Geometry::addPolygon(float directocclusion, float reverbocclusion, bool doublesided, int32_t numvertices, System::ArrayPtr<VECTOR> vertices, int32_t& polygonindex)
{
    return Geometry::FMOD_Geometry_AddPolygon(this->rawPtr, directocclusion, reverbocclusion, doublesided, numvertices, vertices, polygonindex);
}

RESULT Geometry::getNumPolygons(int32_t& numpolygons)
{
    return Geometry::FMOD_Geometry_GetNumPolygons(this->rawPtr, numpolygons);
}

RESULT Geometry::getMaxPolygons(int32_t& maxpolygons, int32_t& maxvertices)
{
    return Geometry::FMOD_Geometry_GetMaxPolygons(this->rawPtr, maxpolygons, maxvertices);
}

RESULT Geometry::getPolygonNumVertices(int32_t index, int32_t& numvertices)
{
    return Geometry::FMOD_Geometry_GetPolygonNumVertices(this->rawPtr, index, numvertices);
}

RESULT Geometry::setPolygonVertex(int32_t index, int32_t vertexindex, VECTOR& vertex)
{
    return Geometry::FMOD_Geometry_SetPolygonVertex(this->rawPtr, index, vertexindex, System::Ref(vertex));
}

RESULT Geometry::getPolygonVertex(int32_t index, int32_t vertexindex, VECTOR& vertex)
{
    return Geometry::FMOD_Geometry_GetPolygonVertex(this->rawPtr, index, vertexindex, vertex);
}

RESULT Geometry::setPolygonAttributes(int32_t index, float directocclusion, float reverbocclusion, bool doublesided)
{
    return Geometry::FMOD_Geometry_SetPolygonAttributes(this->rawPtr, index, directocclusion, reverbocclusion, doublesided);
}

RESULT Geometry::getPolygonAttributes(int32_t index, float& directocclusion, float& reverbocclusion, bool& doublesided)
{
    return Geometry::FMOD_Geometry_GetPolygonAttributes(this->rawPtr, index, directocclusion, reverbocclusion, doublesided);
}

RESULT Geometry::setActive(bool active)
{
    return Geometry::FMOD_Geometry_SetActive(this->rawPtr, active);
}

RESULT Geometry::getActive(bool& active)
{
    return Geometry::FMOD_Geometry_GetActive(this->rawPtr, active);
}

RESULT Geometry::setRotation(VECTOR& forward, VECTOR& up)
{
    return Geometry::FMOD_Geometry_SetRotation(this->rawPtr, System::Ref(forward), System::Ref(up));
}

RESULT Geometry::getRotation(VECTOR& forward, VECTOR& up)
{
    return Geometry::FMOD_Geometry_GetRotation(this->rawPtr, forward, up);
}

RESULT Geometry::setPosition(VECTOR& position)
{
    return Geometry::FMOD_Geometry_SetPosition(this->rawPtr, System::Ref(position));
}

RESULT Geometry::getPosition(VECTOR& position)
{
    return Geometry::FMOD_Geometry_GetPosition(this->rawPtr, position);
}

RESULT Geometry::setScale(VECTOR& scale)
{
    return Geometry::FMOD_Geometry_SetScale(this->rawPtr, System::Ref(scale));
}

RESULT Geometry::getScale(VECTOR& scale)
{
    return Geometry::FMOD_Geometry_GetScale(this->rawPtr, scale);
}

RESULT Geometry::save(IntPtr data, int32_t& datasize)
{
    return Geometry::FMOD_Geometry_Save(this->rawPtr, data, datasize);
}

RESULT Geometry::setUserData(IntPtr userdata)
{
    return Geometry::FMOD_Geometry_SetUserData(this->rawPtr, userdata);
}

RESULT Geometry::getUserData(IntPtr& userdata)
{
    return Geometry::FMOD_Geometry_GetUserData(this->rawPtr, userdata);
}

RESULT Geometry::FMOD_Geometry_Release(IntPtr geometry)
{
}

RESULT Geometry::FMOD_Geometry_AddPolygon(IntPtr geometry, float directocclusion, float reverbocclusion, bool doublesided, int32_t numvertices, System::ArrayPtr<VECTOR> vertices, int32_t& polygonindex)
{
}

RESULT Geometry::FMOD_Geometry_GetNumPolygons(IntPtr geometry, int32_t& numpolygons)
{
}

RESULT Geometry::FMOD_Geometry_GetMaxPolygons(IntPtr geometry, int32_t& maxpolygons, int32_t& maxvertices)
{
}

RESULT Geometry::FMOD_Geometry_GetPolygonNumVertices(IntPtr geometry, int32_t index, int32_t& numvertices)
{
}

RESULT Geometry::FMOD_Geometry_SetPolygonVertex(IntPtr geometry, int32_t index, int32_t vertexindex, VECTOR& vertex)
{
}

RESULT Geometry::FMOD_Geometry_GetPolygonVertex(IntPtr geometry, int32_t index, int32_t vertexindex, VECTOR& vertex)
{
}

RESULT Geometry::FMOD_Geometry_SetPolygonAttributes(IntPtr geometry, int32_t index, float directocclusion, float reverbocclusion, bool doublesided)
{
}

RESULT Geometry::FMOD_Geometry_GetPolygonAttributes(IntPtr geometry, int32_t index, float& directocclusion, float& reverbocclusion, bool& doublesided)
{
}

RESULT Geometry::FMOD_Geometry_SetActive(IntPtr geometry, bool active)
{
}

RESULT Geometry::FMOD_Geometry_GetActive(IntPtr geometry, bool& active)
{
}

RESULT Geometry::FMOD_Geometry_SetRotation(IntPtr geometry, VECTOR& forward, VECTOR& up)
{
}

RESULT Geometry::FMOD_Geometry_GetRotation(IntPtr geometry, VECTOR& forward, VECTOR& up)
{
}

RESULT Geometry::FMOD_Geometry_SetPosition(IntPtr geometry, VECTOR& position)
{
}

RESULT Geometry::FMOD_Geometry_GetPosition(IntPtr geometry, VECTOR& position)
{
}

RESULT Geometry::FMOD_Geometry_SetScale(IntPtr geometry, VECTOR& scale)
{
}

RESULT Geometry::FMOD_Geometry_GetScale(IntPtr geometry, VECTOR& scale)
{
}

RESULT Geometry::FMOD_Geometry_Save(IntPtr geometry, IntPtr data, int32_t& datasize)
{
}

RESULT Geometry::FMOD_Geometry_SetUserData(IntPtr geometry, IntPtr userdata)
{
}

RESULT Geometry::FMOD_Geometry_GetUserData(IntPtr geometry, IntPtr& userdata)
{
}

Geometry::Geometry(IntPtr raw) : HandleBase(raw)
{
}

} // namespace FMOD
