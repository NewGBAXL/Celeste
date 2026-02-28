#pragma once

#include <system/type_info.h>
#include <system/object_ext.h>
#include <system/nullable.h>
#include <system/default.h>
#include <system/constraints.h>
#include <system/collections/list.h>
#include <system/collections/ienumerator.h>
#include <system/array.h>
#include <cstdint>

#include "Pico8/Emulator.h"

namespace System
{
namespace Collections
{
namespace Generic
{
template <typename> class HashSet;
} // namespace Generic
} // namespace Collections
} // namespace System

namespace Celeste {

namespace Pico8 {

// Token: 0x02000395 RID: 917
class Classic : public System::Object
{
    typedef Classic ThisType;
    typedef System::Object BaseType;
    
    typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
    RTTI_INFO_DECL();
    
public:

    class ClassicObject;
    class player_hair;
    class smoke;
    class fall_floor;
    class lifeup;
    class orb;
    
public:

    class player : public Classic::ClassicObject
    {
        typedef player ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        bool p_jump;
        bool p_dash;
        int32_t grace;
        int32_t jbuffer;
        int32_t djump;
        int32_t dash_time;
        int32_t dash_effect_time;
        Microsoft::Xna::Framework::Vector2 dash_target;
        Microsoft::Xna::Framework::Vector2 dash_accel;
        float spr_off;
        bool was_on_ground;
        System::SharedPtr<Classic::player_hair> hair;
        
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void update() override;
        void draw() override;
        
        player();
        
    protected:
    
        virtual ~player();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    class player_hair : public System::Object
    {
        typedef player_hair ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    private:
    
        class node : public System::Object
        {
            typedef node ThisType;
            typedef System::Object BaseType;
            
            typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
            RTTI_INFO_DECL();
            
        public:
        
            float x;
            float y;
            float size;
            
            node();
            
        };
        
        
    public:
    
        player_hair(System::SharedPtr<Classic::ClassicObject> obj);
        
        void draw_hair(System::SharedPtr<Classic::ClassicObject> obj, int32_t facing, int32_t djump);
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        System::ArrayPtr<System::SharedPtr<Classic::player_hair::node>> hair;
        System::SharedPtr<Emulator> E;
        System::SharedPtr<Classic> G;
        
    };
    
    class player_spawn : public Classic::ClassicObject
    {
        typedef player_spawn ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void update() override;
        void draw() override;
        
        player_spawn();
        
    protected:
    
        virtual ~player_spawn();
        
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        Microsoft::Xna::Framework::Vector2 target;
        int32_t state;
        int32_t delay;
        System::SharedPtr<Classic::player_hair> hair;
        
    };
    
    class spring : public Classic::ClassicObject
    {
        typedef spring ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t hide_in;
        
        void update() override;
        
        spring();
        
    private:
    
        int32_t hide_for;
        int32_t delay;
        
    };
    
    class balloon : public Classic::ClassicObject
    {
        typedef balloon ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void update() override;
        void draw() override;
        
        balloon();
        
    private:
    
        float offset;
        float start;
        float timer;
        
    };
    
    class fall_floor : public Classic::ClassicObject
    {
        typedef fall_floor ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        int32_t state;
        bool solid;
        int32_t delay;
        
        void update() override;
        void draw() override;
        
        fall_floor();
        
    protected:
    
        virtual ~fall_floor();
        
    };
    
    class smoke : public Classic::ClassicObject
    {
        typedef smoke ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void update() override;
        
    protected:
    
        virtual ~smoke();
        
    };
    
    class fruit : public Classic::ClassicObject
    {
        typedef fruit ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void update() override;
        
        fruit();
        
    protected:
    
        virtual ~fruit();
        
    private:
    
        float start;
        float off;
        
    };
    
    class fly_fruit : public Classic::ClassicObject
    {
        typedef fly_fruit ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void update() override;
        void draw() override;
        
        fly_fruit();
        
    protected:
    
        virtual ~fly_fruit();
        
    private:
    
        float start;
        bool fly;
        float step;
        float sfx_delay;
        
    };
    
    class lifeup : public Classic::ClassicObject
    {
        typedef lifeup ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void update() override;
        void draw() override;
        
        lifeup();
        
    protected:
    
        virtual ~lifeup();
        
    private:
    
        int32_t duration;
        float flash;
        
    };
    
    class fake_wall : public Classic::ClassicObject
    {
        typedef fake_wall ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void update() override;
        void draw() override;
        
    protected:
    
        virtual ~fake_wall();
        
    };
    
    class key : public Classic::ClassicObject
    {
        typedef key ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void update() override;
        
    protected:
    
        virtual ~key();
        
    };
    
    class chest : public Classic::ClassicObject
    {
        typedef chest ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void update() override;
        
        chest();
        
    protected:
    
        virtual ~chest();
        
    private:
    
        float start;
        float timer;
        
    };
    
    class platform : public Classic::ClassicObject
    {
        typedef platform ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float dir;
        
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void update() override;
        void draw() override;
        
        platform();
        
    private:
    
        float last;
        
    };
    
    class message : public Classic::ClassicObject
    {
        typedef message ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void draw() override;
        
        message();
        
    private:
    
        float last;
        float index;
        
    };
    
    class big_chest : public Classic::ClassicObject
    {
        typedef big_chest ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    private:
    
        class particle : public System::Object
        {
            typedef particle ThisType;
            typedef System::Object BaseType;
            
            typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
            RTTI_INFO_DECL();
            
        public:
        
            float x;
            float y;
            float h;
            float spd;
            
            particle();
            
        };
        
        
    public:
    
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void draw() override;
        
        big_chest();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    private:
    
        int32_t state;
        float timer;
        System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Classic::big_chest::particle>>> particles;
        
    };
    
    class orb : public Classic::ClassicObject
    {
        typedef orb ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void draw() override;
        
    protected:
    
        virtual ~orb();
        
    };
    
    class flag : public Classic::ClassicObject
    {
        typedef flag ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e) override;
        void draw() override;
        
        flag();
        
    private:
    
        float score;
        bool show;
        
    };
    
    class room_title : public Classic::ClassicObject
    {
        typedef room_title ThisType;
        typedef Classic::ClassicObject BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        void draw() override;
        
        room_title();
        
    protected:
    
        virtual ~room_title();
        
    private:
    
        float delay;
        
    };
    
    class ClassicObject : public System::Object
    {
        typedef ClassicObject ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        System::SharedPtr<Classic> G;
        System::SharedPtr<Emulator> E;
        int32_t type;
        bool collideable;
        bool solids;
        float spr;
        bool flipX;
        bool flipY;
        float x;
        float y;
        Microsoft::Xna::Framework::Rectangle hitbox;
        Microsoft::Xna::Framework::Vector2 spd;
        Microsoft::Xna::Framework::Vector2 rem;
        
        virtual void init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e);
        virtual void update();
        virtual void draw();
        bool is_solid(int32_t ox, int32_t oy);
        bool is_ice(int32_t ox, int32_t oy);
        template <typename T>
        T collide(int32_t ox, int32_t oy)
        {
            typedef Classic::ClassicObject BaseT_ClassicObject;
            assert_is_base_of(BaseT_ClassicObject, T);
            
            System::TypeInfo typeFromHandle = System::ObjectExt::GetType<T>();
            
            {
                auto classicObject_enumerator = (this->G->objects)->GetEnumerator();
                while (classicObject_enumerator->MoveNext())
                {
                    auto&& classicObject = classicObject_enumerator->get_Current();
                    
                    if (classicObject != nullptr && System::ObjectExt::GetType(classicObject) == typeFromHandle && classicObject != this && classicObject->collideable && classicObject->x + (float)classicObject->hitbox.X + (float)classicObject->hitbox.Width > this->x + (float)this->hitbox.X + (float)ox && classicObject->y + (float)classicObject->hitbox.Y + (float)classicObject->hitbox.Height > this->y + (float)this->hitbox.Y + (float)oy && classicObject->x + (float)classicObject->hitbox.X < this->x + (float)this->hitbox.X + (float)this->hitbox.Width + (float)ox && classicObject->y + (float)classicObject->hitbox.Y < this->y + (float)this->hitbox.Y + (float)this->hitbox.Height + (float)oy)
                    {
                        return System::AsCast<T>(classicObject);
                    }
                }
            }
            return System::Default<T>();
        }
        
        template <typename T>
        bool check(int32_t ox, int32_t oy)
        {
            typedef Classic::ClassicObject BaseT_ClassicObject;
            assert_is_base_of(BaseT_ClassicObject, T);
            
            return !System::ObjectExt::UnknownIsNull(this->template collide<T>(ox, oy));
        }
        
        void move(float ox, float oy);
        void move_x(int32_t amount, int32_t start);
        void move_y(int32_t amount);
        
        ClassicObject();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
private:

    class Cloud : public System::Object
    {
        typedef Cloud ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float x;
        float y;
        float spd;
        float w;
        
        Cloud();
        
    };
    
    class Particle : public System::Object
    {
        typedef Particle ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float x;
        float y;
        int32_t s;
        float spd;
        float off;
        int32_t c;
        
        Particle();
        
    };
    
    class DeadParticle : public System::Object
    {
        typedef DeadParticle ThisType;
        typedef System::Object BaseType;
        
        typedef ::System::BaseTypesInfo<BaseType> ThisTypeBaseTypesInfo;
        RTTI_INFO_DECL();
        
    public:
    
        float x;
        float y;
        int32_t t;
        Microsoft::Xna::Framework::Vector2 spd;
        
        DeadParticle();
        
    protected:
    
        #ifdef ASPOSE_GET_SHARED_MEMBERS
        void GetSharedMembers(System::Object::shared_members_type& result) const override;
        #endif
        
        
    };
    
    
public:

    System::SharedPtr<Emulator> E;
    int32_t freeze;
    
    void Init(System::SharedPtr<Emulator> emulator);
    void load_room(int32_t x, int32_t y);
    void Update();
    void Draw();
    
    Classic();
    
protected:

    virtual ~Classic();
    
    #ifdef ASPOSE_GET_SHARED_MEMBERS
    void GetSharedMembers(System::Object::shared_members_type& result) const override;
    #endif
    
    
private:

    Microsoft::Xna::Framework::Point room;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Classic::ClassicObject>>> objects;
    int32_t shake;
    bool will_restart;
    int32_t delay_restart;
    System::SharedPtr<System::Collections::Generic::HashSet<int32_t>> got_fruit;
    bool has_dashed;
    int32_t sfx_timer;
    bool has_key;
    bool pause_player;
    bool flash_bg;
    int32_t music_timer;
    bool new_bg;
    int32_t k_left;
    int32_t k_right;
    int32_t k_up;
    int32_t k_down;
    int32_t k_jump;
    int32_t k_dash;
    int32_t frames;
    int32_t seconds;
    int32_t minutes;
    int32_t deaths;
    int32_t max_djump;
    bool start_game;
    int32_t start_game_flash;
    bool room_just_loaded;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Classic::Cloud>>> clouds;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Classic::Particle>>> particles;
    System::SharedPtr<System::Collections::Generic::List<System::SharedPtr<Classic::DeadParticle>>> dead_particles;
    
    void title_screen();
    void begin_game();
    int32_t level_index();
    bool is_title();
    void psfx(int32_t num);
    void draw_player(System::SharedPtr<Classic::ClassicObject> obj, int32_t djump);
    void break_spring(System::SharedPtr<Classic::spring> obj);
    void break_fall_floor(System::SharedPtr<Classic::fall_floor> obj);
    template <typename T>
    T init_object(T obj, float x, float y, System::Nullable<int32_t> tile = nullptr)
    {
        typedef Classic::ClassicObject BaseT_ClassicObject;
        assert_is_base_of(BaseT_ClassicObject, T);
        
        this->objects->Add(obj);
        if (tile != nullptr)
        {
            obj->spr = (float)tile.get_Value();
        }
        obj->x = (float)((int32_t)x);
        obj->y = (float)((int32_t)y);
        obj->init(System::MakeSharedPtr(this), this->E);
        return obj;
    }
    
    void destroy_object(System::SharedPtr<Classic::ClassicObject> obj);
    void kill_player(System::SharedPtr<Classic::player> obj);
    void restart_room();
    void next_room();
    void draw_object(System::SharedPtr<Classic::ClassicObject> obj);
    void draw_time(int32_t x, int32_t y);
    float clamp(float val, float a, float b);
    float appr(float val, float target, float amount);
    int32_t sign(float v);
    bool maybe();
    bool solid_at(float x, float y, float w, float h);
    bool ice_at(float x, float y, float w, float h);
    bool tile_flag_at(float x, float y, float w, float h, int32_t flag);
    int32_t tile_at(int32_t x, int32_t y);
    bool spikes_at(float x, float y, int32_t w, int32_t h, float xspd, float yspd);
    
};

} // namespace Pico8
} // namespace Celeste


