#pragma once

#include <system/array.h>
#include <cstdint>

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
namespace Monocle
{
class Atlas;
class PixelFont;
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

// Token: 0x0200021B RID: 539
class Credits : public System::Object
{
    typedef Credits ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
private:

    class CreditNode : public System::Object
    {
        typedef CreditNode ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        virtual void Render(Microsoft::Xna::Framework::Vector2 position, float alignment = 0.5f, float scale = 1.f) = 0;
        virtual float Height(float scale = 1.f) = 0;
        
    };
    
    class Role : public Credits::CreditNode
    {
        typedef Role ThisType;
        typedef Credits::CreditNode BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        static const float NameScale;
        static const float RolesScale;
        static const float Spacing;
        static const float BottomSpacing;
        static Microsoft::Xna::Framework::Color NameColor;
        static Microsoft::Xna::Framework::Color RolesColor;
        System::String Name;
        System::String Roles;
        
        Role(System::String name, const System::ArrayPtr<System::String>& roles);
        
        void Render(Microsoft::Xna::Framework::Vector2 position, float alignment = 0.5f, float scale = 1.f) override;
        float Height(float scale = 1.f) override;
        
    };
    
    class Team : public Credits::CreditNode
    {
        typedef Team ThisType;
        typedef Credits::CreditNode BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        static const float TeamScale;
        static Microsoft::Xna::Framework::Color TeamColor;
        System::String Name;
        System::ArrayPtr<System::String> Members;
        System::String Roles;
        
        Team(System::String name, System::ArrayPtr<System::String> members, const System::ArrayPtr<System::String>& roles);
        
        void Render(Microsoft::Xna::Framework::Vector2 position, float alignment = 0.5f, float scale = 1.f) override;
        float Height(float scale = 1.f) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Thanks : public Credits::CreditNode
    {
        typedef Thanks ThisType;
        typedef Credits::CreditNode BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        static const float TitleScale;
        static const float CreditsScale;
        static const float Spacing;
        Microsoft::Xna::Framework::Color TitleColor;
        Microsoft::Xna::Framework::Color CreditsColor;
        int32_t TopPadding;
        System::String Title;
        System::ArrayPtr<System::String> Credits;
        
        Thanks(System::String title, const System::ArrayPtr<System::String>& to);
        Thanks(int32_t topPadding, System::String title, const System::ArrayPtr<System::String>& to);
        
        void Render(Microsoft::Xna::Framework::Vector2 position, float alignment = 0.5f, float scale = 1.f) override;
        float Height(float scale = 1.f) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::ArrayPtr<System::String> linkedImages;
        
    };
    
    class MultiCredit : public Credits::CreditNode
    {
        typedef MultiCredit ThisType;
        typedef Credits::CreditNode BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        class Section : public System::Object
        {
            typedef Section ThisType;
            typedef System::Object BaseType;
            
            typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
            RTTI_INFO_DECL();
            
        public:
        
            System::String Subtitle;
            int32_t SubtitleLines;
            System::ArrayPtr<System::String> Credits;
            
            Section(System::String subtitle, const System::ArrayPtr<System::String>& credits);
            
        protected:
        
            #ifdef ASPOSE_GET_SHARED_MEMBERS
            void GetSharedMembers(System::Object::shared_members_type& result) const override;
            #endif
            
            
        };
        
        
    public:
    
        static const float TitleScale;
        static const float SubtitleScale;
        static const float CreditsScale;
        static const float Spacing;
        static const float SectionSpacing;
        Microsoft::Xna::Framework::Color TitleColor;
        Microsoft::Xna::Framework::Color SubtitleColor;
        Microsoft::Xna::Framework::Color CreditsColor;
        int32_t TopPadding;
        System::String Title;
        System::ArrayPtr<System::SharedPtr<Credits::MultiCredit::Section>> Sections;
        
        MultiCredit(System::String title, const System::ArrayPtr<System::SharedPtr<Credits::MultiCredit::Section>>& to);
        MultiCredit(int32_t topPadding, System::String title, System::ArrayPtr<System::SharedPtr<Credits::MultiCredit::Section>> to);
        
        void Render(Microsoft::Xna::Framework::Vector2 position, float alignment = 0.5f, float scale = 1.f) override;
        float Height(float scale = 1.f) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Ending : public Credits::CreditNode
    {
        typedef Ending ThisType;
        typedef Credits::CreditNode BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::String Text;
        bool Spacing;
        
        Ending(System::String text, bool spacing);
        
        void Render(Microsoft::Xna::Framework::Vector2 position, float alignment = 0.5f, float scale = 1.f) override;
        float Height(float scale = 1.f) override;
        
    };
    
    class Image : public Credits::CreditNode
    {
        typedef Image ThisType;
        typedef Credits::CreditNode BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Monocle::Atlas> Atlas;
        System::String ImagePath;
        float BottomPadding;
        float Rotation;
        bool ScreenCenter;
        
        Image(System::String path, float bottomPadding = 0.f);
        Image(System::SharedPtr<Monocle::Atlas> atlas, System::String path, float bottomPadding = 0.f, float rotation = 0.f, bool screenCenter = false);
        
        void Render(Microsoft::Xna::Framework::Vector2 position, float alignment = 0.5f, float scale = 1.f) override;
        float Height(float scale = 1.f) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class ImageRow : public Credits::CreditNode
    {
        typedef ImageRow ThisType;
        typedef Credits::CreditNode BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        ImageRow(const System::ArrayPtr<System::SharedPtr<Credits::Image>>& images);
        
        void Render(Microsoft::Xna::Framework::Vector2 position, float alignment = 0.5f, float scale = 1.f) override;
        float Height(float scale = 1.f) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::ArrayPtr<System::SharedPtr<Credits::Image>> images;
        
    };
    
    class Break : public Credits::CreditNode
    {
        typedef Break ThisType;
        typedef Credits::CreditNode BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float Size;
        
        Break(float size = 64.f);
        
        void Render(Microsoft::Xna::Framework::Vector2 position, float alignment = 0.5f, float scale = 1.f) override;
        float Height(float scale = 1.f) override;
        
    };
    
    
public:

    static System::ArrayPtr<System::String> Remixers;
    static Microsoft::Xna::Framework::Color BorderColor;
    static const float CreditSpacing;
    static const float AutoScrollSpeed;
    static const float InputScrollSpeed;
    static const float ScrollResumeDelay;
    static const float ScrollAcceleration;
    float AutoScrollSpeedMultiplier;
    float BottomTimer;
    bool Enabled;
    bool AllowInput;
    static System::SharedPtr<Monocle::PixelFont> Font;
    static float FontSize;
    static float LineHeight;
    
    Credits(float alignment = 0.5f, float scale = 1.f, bool haveTitle = true, bool havePolaroids = false);
    
    void Update();
    void Render(Microsoft::Xna::Framework::Vector2 position);
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Credits::CreditNode>>> credits;
    float scrollSpeed;
    float scroll;
    float height;
    float scrollDelay;
    float scrollbarAlpha;
    float alignment;
    float scale;
    
    static System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Credits::CreditNode>>> CreateCredits(bool title, bool polaroids);
    
    static struct __StaticConstructor__ { __StaticConstructor__(); } s_constructor__;
    
};

} // namespace Celeste


