#pragma once

#include <system/object.h>

namespace Celeste
{
class AreaComplete;
class CoreVignette;
class GameLoader;
class IntroVignette;
class LevelExit;
class LevelLoader;
class OuiChapterPanel;
class OuiFileSelectSlot;
class Overworld;
class OverworldLoader;
namespace Pico8
{
class Emulator;
} // namespace Pico8
} // namespace Celeste
namespace Monocle
{
class Renderer;
class Scene;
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

namespace Monocle {

// Token: 0x02000115 RID: 277
class RendererList : public System::Object
{
    typedef RendererList ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
    friend class Celeste::AreaComplete;
    friend class Scene;
    friend class Celeste::CoreVignette;
    friend class Celeste::GameLoader;
    friend class Celeste::IntroVignette;
    friend class Celeste::LevelExit;
    friend class Celeste::LevelLoader;
    friend class Celeste::OuiChapterPanel;
    friend class Celeste::OuiFileSelectSlot;
    friend class Celeste::Overworld;
    friend class Celeste::OverworldLoader;
    friend class Celeste::Pico8::Emulator;
    
public:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Renderer>>> Renderers;
    
    void MoveToFront(System::SharedPtr<Renderer> renderer);
    void Add(System::SharedPtr<Renderer> renderer);
    void Remove(System::SharedPtr<Renderer> renderer);
    
protected:

    RendererList(System::SharedPtr<Scene> scene);
    
    MEMBER_FUNCTION_MAKE_OBJECT_DECLARATION(RendererList, CODEPORTING_ARGS(System::SharedPtr<Scene> scene));
    void UpdateLists();
    void Update();
    void BeforeRender();
    void Render();
    void AfterRender();
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Renderer>>> adding;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Renderer>>> removing;
    System::SharedPtr<Scene> scene;
    
};

} // namespace Monocle


