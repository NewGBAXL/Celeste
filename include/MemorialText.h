#pragma once

#include <system/string.h>
#include <cstdint>

#include "Monocle/Entity.h"

namespace Celeste
{
class Memorial;
class SoundSource;
} // namespace Celeste
namespace Monocle
{
class Entity;
} // namespace Monocle

namespace Celeste {

// Token: 0x02000348 RID: 840
class MemorialText : public Monocle::Entity
{
    typedef MemorialText ThisType;
    typedef Monocle::Entity BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    bool Show;
    bool Dreamy;
    System::SharedPtr<Celeste::Memorial> Memorial;
    
    MemorialText(System::SharedPtr<Celeste::Memorial> memorial, bool dreamy);
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~MemorialText();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    float index;
    System::String message;
    float alpha;
    float timer;
    float widestCharacter;
    int32_t firstLineLength;
    System::SharedPtr<SoundSource> textSfx;
    bool textSfxPlaying;
    
    int32_t CountToNewline(int32_t start);
    
};

} // namespace Celeste


