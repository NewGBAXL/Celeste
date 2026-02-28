#pragma once

#include <system/shared_ptr.h>

#include "TextMenu.h"

namespace Celeste
{
class Language;
class TextMenu;
} // namespace Celeste
namespace Microsoft
{
namespace Xna
{
namespace Framework
{
class Vector2;
} // namespace Framework
} // namespace Xna
} // namespace Microsoft

namespace Celeste {

// Token: 0x020001FD RID: 509
class LanguageSelectUI : public TextMenu
{
    typedef LanguageSelectUI ThisType;
    typedef TextMenu BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class LanguageOption : public TextMenu::Item
    {
        typedef LanguageOption ThisType;
        typedef TextMenu::Item BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        bool get_Selected();
        
        System::SharedPtr<Celeste::Language> Language;
        
        LanguageOption(System::SharedPtr<Celeste::Language> language);
        
        void Added() override;
        float LeftWidth() override;
        float Height() override;
        void Update() override;
        void Render(Microsoft::Xna::Framework::Vector2 position, bool highlighted) override;
        
    protected:
    
        virtual ~LanguageOption();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        float selectedEase;
        
    };
    
    
public:

    void _anonymous_method_0(System::SharedPtr<LanguageSelectUI> self);
    
    LanguageSelectUI();
    
    void Update() override;
    void Render() override;
    
protected:

    virtual ~LanguageSelectUI();
    
private:

    bool open;
    
    void SetNextLanguage(System::SharedPtr<Language> next);
    
};

} // namespace Celeste


