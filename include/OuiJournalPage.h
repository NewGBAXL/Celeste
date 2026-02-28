#pragma once

#include <system/array.h>
#include <cstdint>

namespace Celeste
{
class OuiJournal;
} // namespace Celeste
namespace Monocle
{
class VirtualRenderTarget;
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

// Token: 0x0200029B RID: 667
class OuiJournalPage : public System::Object
{
    typedef OuiJournalPage ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class Row;
    class Cell;
    
public:

    class Table : public System::Object
    {
        typedef Table ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t get_Rows();
        System::SharedPtr<OuiJournalPage::Row> get_Header();
        
        System::SharedPtr<OuiJournalPage::Table> AddColumn(System::SharedPtr<OuiJournalPage::Cell> label);
        System::SharedPtr<OuiJournalPage::Row> AddRow();
        float Height();
        void Render(Microsoft::Xna::Framework::Vector2 position);
        
        Table();
        
    protected:
    
        virtual ~Table();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        static const float headerHeight;
        static const float headerBottomMargin;
        static const float rowHeight;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiJournalPage::Row>>> rows;
        
    };
    
    class Row : public System::Object
    {
        typedef Row ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t get_Count();
        
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<OuiJournalPage::Cell>>> Entries;
        
        System::SharedPtr<OuiJournalPage::Row> Add(System::SharedPtr<OuiJournalPage::Cell> entry);
        
        System::SharedPtr<OuiJournalPage::Cell> idx_get(int32_t index);
        
        Row();
        
    protected:
    
        virtual ~Row();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class Cell : public System::Object
    {
        typedef Cell ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t SpreadOverColumns;
        
        virtual float Width();
        virtual void Render(Microsoft::Xna::Framework::Vector2 center, float columnWidth);
        
        Cell();
        
    };
    
    class EmptyCell : public OuiJournalPage::Cell
    {
        typedef EmptyCell ThisType;
        typedef OuiJournalPage::Cell BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        EmptyCell(float width);
        
        float Width() override;
        
    private:
    
        float width;
        
    };
    
    class TextCell : public OuiJournalPage::Cell
    {
        typedef TextCell ThisType;
        typedef OuiJournalPage::Cell BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        TextCell(System::String text, Microsoft::Xna::Framework::Vector2 justify, float scale, Microsoft::Xna::Framework::Color color, float width = 0.f, bool forceWidth = false);
        
        float Width() override;
        void Render(Microsoft::Xna::Framework::Vector2 center, float columnWidth) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::String text;
        Microsoft::Xna::Framework::Vector2 justify;
        float scale;
        Microsoft::Xna::Framework::Color color;
        float width;
        bool forceWidth;
        
    };
    
    class IconCell : public OuiJournalPage::Cell
    {
        typedef IconCell ThisType;
        typedef OuiJournalPage::Cell BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        IconCell(System::String icon, float width = 0.f);
        
        float Width() override;
        void Render(Microsoft::Xna::Framework::Vector2 center, float columnWidth) override;
        
    private:
    
        System::String icon;
        float width;
        
    };
    
    class IconsCell : public OuiJournalPage::Cell
    {
        typedef IconsCell ThisType;
        typedef OuiJournalPage::Cell BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        IconsCell(float iconSpacing, const System::ArrayPtr<System::String>& icons);
        IconsCell(const System::ArrayPtr<System::String>& icons);
        
        float Width() override;
        void Render(Microsoft::Xna::Framework::Vector2 center, float columnWidth) override;
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        float iconSpacing;
        System::ArrayPtr<System::String> icons;
        
    };
    
    
public:

    static const int32_t PageWidth;
    static const int32_t PageHeight;
    Microsoft::Xna::Framework::Vector2 TextJustify;
    static const float TextScale;
    Microsoft::Xna::Framework::Color TextColor;
    int32_t PageIndex;
    System::String PageTexture;
    System::SharedPtr<OuiJournal> Journal;
    
    OuiJournalPage(System::SharedPtr<OuiJournal> journal);
    
    virtual void Redraw(System::SharedPtr<Monocle::VirtualRenderTarget> buffer);
    virtual void Update();
    
protected:

    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
};

} // namespace Celeste


