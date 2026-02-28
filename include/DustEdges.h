#pragma once

#include <system/shared_ptr.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Monocle
{
class Entity;
class Scene;
class VirtualTexture;
} // namespace Monocle

namespace Celeste {

// Token: 0x020002EA RID: 746
class DustEdges : public Monocle::Entity
{
    typedef DustEdges ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    static int32_t DustGraphicEstabledCounter;
    
    DustEdges();
    
    void Update() override;
    void Removed(System::SharedPtr<Monocle::Scene> scene) override;
    void SceneEnd(System::SharedPtr<Monocle::Scene> scene) override;
    void HandleGraphicsReset() override;
    void BeforeRender();
    void Render() override;
    
protected:

    virtual ~DustEdges();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    bool hasDust;
    float noiseEase;
    Microsoft::Xna::Framework::Vector2 noiseFromPos;
    Microsoft::Xna::Framework::Vector2 noiseToPos;
    System::SharedPtr<Monocle::VirtualTexture> DustNoiseFrom;
    System::SharedPtr<Monocle::VirtualTexture> DustNoiseTo;
    
    void CreateTextures();
    void Dispose();
    Microsoft::Xna::Framework::Vector2 FlooredCamera();
    
};

} // namespace Celeste


