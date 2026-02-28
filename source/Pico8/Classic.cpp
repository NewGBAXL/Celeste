#include "Pico8/Classic.h"

#include <system/string_extra.h>
#include <system/scope_guard.h>
#include <system/math.h>
#include <system/convert.h>
#include <system/collections/hashset.h>

#include "Stats.h"
#include "Stat.h"
#include "Settings.h"
#include "ScreenshakeAmount.h"
#include "Achievements.h"
#include "Achievement.h"

namespace Celeste {

namespace Pico8 {

RTTI_INFO_IMPL_HASH(330033101u, ::Celeste::Pico8::Classic::Cloud, ThisTypeBaseTypesInfo);

Classic::Cloud::Cloud() : x(0), y(0), spd(0), w(0)
{
}

RTTI_INFO_IMPL_HASH(2975546222u, ::Celeste::Pico8::Classic::Particle, ThisTypeBaseTypesInfo);

Classic::Particle::Particle() : x(0), y(0), s(0), spd(0), off(0), c(0)
{
}

RTTI_INFO_IMPL_HASH(1372976210u, ::Celeste::Pico8::Classic::DeadParticle, ThisTypeBaseTypesInfo);

Classic::DeadParticle::DeadParticle() : x(0), y(0), t(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Classic::DeadParticle::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Pico8::Classic::DeadParticle::spd", this->spd);
}
#endif

RTTI_INFO_IMPL_HASH(461502409u, ::Celeste::Pico8::Classic::player, ThisTypeBaseTypesInfo);

void Classic::player::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->spr = 1.f;
    this->djump = g->max_djump;
    this->hitbox = Microsoft::Xna::Framework::Rectangle(1, 3, 6, 5);
}

void Classic::player::update()
{
    if (this->G->pause_player)
    {
        return;
    }
    int32_t num = this->E->btn(this->G->k_right) ? 1 : (this->E->btn(this->G->k_left) ? -1 : 0);
    if (this->G->spikes_at(this->x + (float)this->hitbox.X, this->y + (float)this->hitbox.Y, this->hitbox.Width, this->hitbox.Height, this->spd.X, this->spd.Y))
    {
        this->G->kill_player(System::MakeSharedPtr(this));
    }
    if (this->y > 128.f)
    {
        this->G->kill_player(System::MakeSharedPtr(this));
    }
    bool flag = Celeste::Pico8::Classic::ClassicObject::is_solid(0, 1);
    bool flag2 = Celeste::Pico8::Classic::ClassicObject::is_ice(0, 1);
    if (flag && !this->was_on_ground)
    {
        this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y + 4.f, nullptr);
    }
    bool flag3 = this->E->btn(this->G->k_jump) && !this->p_jump;
    this->p_jump = this->E->btn(this->G->k_jump);
    if (flag3)
    {
        this->jbuffer = 4;
    }
    else if (this->jbuffer > 0)
    {
        this->jbuffer--;
    }
    bool flag4 = this->E->btn(this->G->k_dash) && !this->p_dash;
    this->p_dash = this->E->btn(this->G->k_dash);
    if (flag)
    {
        this->grace = 6;
        if (this->djump < this->G->max_djump)
        {
            this->G->psfx(54);
            this->djump = this->G->max_djump;
        }
    }
    else if (this->grace > 0)
    {
        this->grace--;
    }
    this->dash_effect_time--;
    if (this->dash_time > 0)
    {
        this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y, nullptr);
        this->dash_time--;
        this->spd.X = this->G->appr(this->spd.X, this->dash_target.X, this->dash_accel.X);
        this->spd.Y = this->G->appr(this->spd.Y, this->dash_target.Y, this->dash_accel.Y);
    }
    else
    {
        int32_t num2 = 1;
        float amount = 0.6f;
        float amount2 = 0.15f;
        if (!flag)
        {
            amount = 0.4f;
        }
        else if (flag2)
        {
            amount = 0.05f;
            if (num == (this->flipX ? -1 : 1))
            {
                amount = 0.05f;
            }
        }
        if (this->E->abs(this->spd.X) > (float)num2)
        {
            this->spd.X = this->G->appr(this->spd.X, (float)(this->E->sign(this->spd.X) * num2), amount2);
        }
        else
        {
            this->spd.X = this->G->appr(this->spd.X, (float)(num * num2), amount);
        }
        if (this->spd.X != 0.f)
        {
            this->flipX = (this->spd.X < 0.f);
        }
        float target = 2.f;
        float num3 = 0.21f;
        if (this->E->abs(this->spd.Y) <= 0.15f)
        {
            num3 *= 0.5f;
        }
        if (num != 0 && Celeste::Pico8::Classic::ClassicObject::is_solid(num, 0) && !Celeste::Pico8::Classic::ClassicObject::is_ice(num, 0))
        {
            target = 0.4f;
            if (this->E->rnd(10.f) < 2.f)
            {
                this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x + (float)(num * 6), this->y, nullptr);
            }
        }
        if (!flag)
        {
            this->spd.Y = this->G->appr(this->spd.Y, target, num3);
        }
        if (this->jbuffer > 0)
        {
            if (this->grace > 0)
            {
                this->G->psfx(1);
                this->jbuffer = 0;
                this->grace = 0;
                this->spd.Y = -2.f;
                this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y + 4.f, nullptr);
            }
            else
            {
                int32_t num4 = Celeste::Pico8::Classic::ClassicObject::is_solid(-3, 0) ? -1 : (Celeste::Pico8::Classic::ClassicObject::is_solid(3, 0) ? 1 : 0);
                if (num4 != 0)
                {
                    this->G->psfx(2);
                    this->jbuffer = 0;
                    this->spd.Y = -2.f;
                    this->spd.X = (float)(-(float)num4 * (num2 + 1));
                    if (!Celeste::Pico8::Classic::ClassicObject::is_ice(num4 * 3, 0))
                    {
                        this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x + (float)(num4 * 6), this->y, nullptr);
                    }
                }
            }
        }
        int32_t num5 = 5;
        float num6 = (float)num5 * 0.70710677f;
        if (this->djump > 0 && flag4)
        {
            this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y, nullptr);
            this->djump--;
            this->dash_time = 4;
            this->G->has_dashed = true;
            this->dash_effect_time = 10;
            int32_t num7 = this->E->dashDirectionX(this->flipX ? -1 : 1);
            int32_t num8 = this->E->dashDirectionY(this->flipX ? -1 : 1);
            if (num7 != 0 && num8 != 0)
            {
                this->spd.X = (float)num7 * num6;
                this->spd.Y = (float)num8 * num6;
            }
            else if (num7 != 0)
            {
                this->spd.X = (float)(num7 * num5);
                this->spd.Y = 0.f;
            }
            else if (num8 != 0)
            {
                this->spd.X = 0.f;
                this->spd.Y = (float)(num8 * num5);
            }
            else
            {
                this->spd.X = (float)(this->flipX ? -1 : 1);
                this->spd.Y = 0.f;
            }
            this->G->psfx(3);
            this->G->freeze = 2;
            this->G->shake = 6;
            this->dash_target.X = (float)(2 * this->E->sign(this->spd.X));
            this->dash_target.Y = (float)(2 * this->E->sign(this->spd.Y));
            this->dash_accel.X = 1.5f;
            this->dash_accel.Y = 1.5f;
            if (this->spd.Y < 0.f)
            {
                this->dash_target.Y = this->dash_target.Y * 0.75f;
            }
            if (this->spd.Y != 0.f)
            {
                this->dash_accel.X = this->dash_accel.X * 0.70710677f;
            }
            if (this->spd.X != 0.f)
            {
                this->dash_accel.Y = this->dash_accel.Y * 0.70710677f;
            }
        }
        else if (flag4 && this->djump <= 0)
        {
            this->G->psfx(9);
            this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y, nullptr);
        }
    }
    this->spr_off += 0.25f;
    if (!flag)
    {
        if (Celeste::Pico8::Classic::ClassicObject::is_solid(num, 0))
        {
            this->spr = 5.f;
        }
        else
        {
            this->spr = 3.f;
        }
    }
    else if (this->E->btn(this->G->k_down))
    {
        this->spr = 6.f;
    }
    else if (this->E->btn(this->G->k_up))
    {
        this->spr = 7.f;
    }
    else if (this->spd.X == 0.f || (!this->E->btn(this->G->k_left) && !this->E->btn(this->G->k_right)))
    {
        this->spr = 1.f;
    }
    else
    {
        this->spr = 1.f + System::Math::Modulus(this->spr_off,4.f);
    }
    if (this->y < -4.f && this->G->level_index() < 30)
    {
        this->G->next_room();
    }
    this->was_on_ground = flag;
}

void Classic::player::draw()
{
    if (this->x < -1.f || this->x > 121.f)
    {
        this->x = this->G->clamp(this->x, -1.f, 121.f);
        this->spd.X = 0.f;
    }
    this->hair->draw_hair(System::MakeSharedPtr(this), this->flipX ? -1 : 1, this->djump);
    this->G->draw_player(System::MakeSharedPtr(this), this->djump);
}

Classic::player::player() : p_jump(false), p_dash(false), grace(0), jbuffer(0), djump(0), dash_time(0)
    , dash_effect_time(0), dash_target(Microsoft::Xna::Framework::Vector2(0.f, 0.f))
    , dash_accel(Microsoft::Xna::Framework::Vector2(0.f, 0.f)), spr_off(0), was_on_ground(false)
{
}

Classic::player::~player()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Classic::player::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Classic::ClassicObject::GetSharedMembers(result);
    
    result.Add("Celeste::Pico8::Classic::player::dash_target", this->dash_target);
    result.Add("Celeste::Pico8::Classic::player::dash_accel", this->dash_accel);
    result.Add("Celeste::Pico8::Classic::player::hair", this->hair);
}
#endif

RTTI_INFO_IMPL_HASH(4146453274u, ::Celeste::Pico8::Classic::player_hair::node, ThisTypeBaseTypesInfo);

Classic::player_hair::node::node() : x(0), y(0), size(0)
{
}


RTTI_INFO_IMPL_HASH(739519640u, ::Celeste::Pico8::Classic::player_hair, ThisTypeBaseTypesInfo);

Classic::player_hair::player_hair(System::SharedPtr<Classic::ClassicObject> obj)
{
    //Self Reference+++++++++++++++++++++++++++++++++++++++++++++++++++++++++
    System::Details::ThisProtector __local_self_ref(this);
    //---------------------------------------------------------Self Reference
    
    this->hair = System::MakeArray<System::SharedPtr<Celeste::Pico8::Classic::player_hair::node>>(5);
    
    this->E = obj->E;
    this->G = obj->G;
    for (int32_t i = 0; i <= 4; i++)
    {
        this->hair[i] = [&]{ auto tmp_3 = System::MakeObject<Classic::player_hair::node>(); tmp_3->x = obj->x; tmp_3->y = obj->y; tmp_3->size = this->E->max(1.f, this->E->min(2.f, (float)(3 - i))); return tmp_3; }();
    }
}

void Classic::player_hair::draw_hair(System::SharedPtr<Classic::ClassicObject> obj, int32_t facing, int32_t djump)
{
    int32_t num = (djump == 1) ? 8 : ((djump == 2) ? (7 + this->E->flr((float)(this->G->frames / 3 % 2)) * 4) : 12);
    Microsoft::Xna::Framework::Vector2 vector(obj->x + 4.f - (float)(facing * 2), obj->y + (float)(this->E->btn(this->G->k_down) ? 4 : 3));
    
    {
        for (System::SharedPtr<Classic::player_hair::node> node : this->hair)
        {
            node->x += (vector.X - node->x) / 1.5f;
            node->y += (vector.Y + 0.5f - node->y) / 1.5f;
            this->E->circfill(node->x, node->y, node->size, (float)num);
            vector = Microsoft::Xna::Framework::Vector2(node->x, node->y);
        }
        
    }
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Classic::player_hair::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Pico8::Classic::player_hair::hair", this->hair);
    result.Add("Celeste::Pico8::Classic::player_hair::E", this->E);
    result.Add("Celeste::Pico8::Classic::player_hair::G", this->G);
}
#endif

RTTI_INFO_IMPL_HASH(2796670789u, ::Celeste::Pico8::Classic::player_spawn, ThisTypeBaseTypesInfo);

void Classic::player_spawn::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->spr = 3.f;
    this->target = Microsoft::Xna::Framework::Vector2(this->x, this->y);
    this->y = 128.f;
    this->spd.Y = -4.f;
    this->state = 0;
    this->delay = 0;
    this->solids = false;
    this->hair = System::MakeObject<Classic::player_hair>(System::MakeSharedPtr(this));
    this->E->sfx(4);
}

void Classic::player_spawn::update()
{
    if (this->state == 0)
    {
        if (this->y < this->target.Y + 16.f)
        {
            this->state = 1;
            this->delay = 3;
            return;
        }
    }
    else if (this->state == 1)
    {
        this->spd.Y = this->spd.Y + 0.5f;
        if (this->spd.Y > 0.f && this->delay > 0)
        {
            this->spd.Y = 0.f;
            this->delay--;
        }
        if (this->spd.Y > 0.f && this->y > this->target.Y)
        {
            this->y = this->target.Y;
            this->spd = Microsoft::Xna::Framework::Vector2(0.f, 0.f);
            this->state = 2;
            this->delay = 5;
            this->G->shake = 5;
            this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y + 4.f, nullptr);
            this->E->sfx(5);
            return;
        }
    }
    else if (this->state == 2)
    {
        this->delay--;
        this->spr = 6.f;
        if (this->delay < 0)
        {
            this->G->destroy_object(System::MakeSharedPtr(this));
            this->G->init_object<System::SharedPtr<Classic::player> >(System::MakeObject<Classic::player>(), this->x, this->y, nullptr)->hair = this->hair;
        }
    }
}

void Classic::player_spawn::draw()
{
    this->hair->draw_hair(System::MakeSharedPtr(this), 1, this->G->max_djump);
    this->G->draw_player(System::MakeSharedPtr(this), this->G->max_djump);
}

Classic::player_spawn::player_spawn() : state(0), delay(0)
{
}

Classic::player_spawn::~player_spawn()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Classic::player_spawn::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Classic::ClassicObject::GetSharedMembers(result);
    
    result.Add("Celeste::Pico8::Classic::player_spawn::target", this->target);
    result.Add("Celeste::Pico8::Classic::player_spawn::hair", this->hair);
}
#endif

RTTI_INFO_IMPL_HASH(2094300757u, ::Celeste::Pico8::Classic::spring, ThisTypeBaseTypesInfo);

void Classic::spring::update()
{
    if (this->hide_for > 0)
    {
        this->hide_for--;
        if (this->hide_for <= 0)
        {
            this->spr = 18.f;
            this->delay = 0;
        }
    }
    else if (this->spr == 18.f)
    {
        System::SharedPtr<Classic::player> player = Celeste::Pico8::Classic::ClassicObject::collide<System::SharedPtr<Classic::player> >(0, 0);
        if (player != nullptr && player->spd.Y >= 0.f)
        {
            this->spr = 19.f;
            player->y = this->y - 4.f;
            System::SharedPtr<Classic::player> player2 = player;
            player2->spd.X = player2->spd.X * 0.2f;
            player->spd.Y = -3.f;
            player->djump = this->G->max_djump;
            this->delay = 10;
            this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y, nullptr);
            System::SharedPtr<Classic::fall_floor> fall_floor = Celeste::Pico8::Classic::ClassicObject::collide<System::SharedPtr<Classic::fall_floor> >(0, 1);
            if (fall_floor != nullptr)
            {
                this->G->break_fall_floor(fall_floor);
            }
            this->G->psfx(8);
        }
    }
    else if (this->delay > 0)
    {
        this->delay--;
        if (this->delay <= 0)
        {
            this->spr = 18.f;
        }
    }
    if (this->hide_in > 0)
    {
        this->hide_in--;
        if (this->hide_in <= 0)
        {
            this->hide_for = 60;
            this->spr = 0.f;
        }
    }
}

Classic::spring::spring() : hide_in(0), hide_for(0), delay(0)
{
}

RTTI_INFO_IMPL_HASH(2780616647u, ::Celeste::Pico8::Classic::balloon, ThisTypeBaseTypesInfo);

void Classic::balloon::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->offset = this->E->rnd(1.f);
    this->start = this->y;
    this->hitbox = Microsoft::Xna::Framework::Rectangle(-1, -1, 10, 10);
}

void Classic::balloon::update()
{
    if (this->spr == 22.f)
    {
        this->offset += 0.01f;
        this->y = this->start + this->E->sin(this->offset) * 2.f;
        System::SharedPtr<Classic::player> player = Celeste::Pico8::Classic::ClassicObject::collide<System::SharedPtr<Classic::player> >(0, 0);
        if (player != nullptr && player->djump < this->G->max_djump)
        {
            this->G->psfx(6);
            this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y, nullptr);
            player->djump = this->G->max_djump;
            this->spr = 0.f;
            this->timer = 60.f;
            return;
        }
    }
    else
    {
        if (this->timer > 0.f)
        {
            this->timer -= 1.f;
            return;
        }
        this->G->psfx(7);
        this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y, nullptr);
        this->spr = 22.f;
    }
}

void Classic::balloon::draw()
{
    if (this->spr == 22.f)
    {
        this->E->spr(13.f + System::Math::Modulus(this->offset * 8.f,3.f), this->x, this->y + 6.f, 1, 1, false, false);
        this->E->spr(this->spr, this->x, this->y, 1, 1, false, false);
    }
}

Classic::balloon::balloon() : offset(0), start(0), timer(0)
{
}

RTTI_INFO_IMPL_HASH(2763030192u, ::Celeste::Pico8::Classic::fall_floor, ThisTypeBaseTypesInfo);

void Classic::fall_floor::update()
{
    if (this->state == 0)
    {
        if (Celeste::Pico8::Classic::ClassicObject::check<System::SharedPtr<Classic::player> >(0, -1) || Celeste::Pico8::Classic::ClassicObject::check<System::SharedPtr<Classic::player> >(-1, 0) || Celeste::Pico8::Classic::ClassicObject::check<System::SharedPtr<Classic::player> >(1, 0))
        {
            this->G->break_fall_floor(System::MakeSharedPtr(this));
            return;
        }
    }
    else if (this->state == 1)
    {
        this->delay--;
        if (this->delay <= 0)
        {
            this->state = 2;
            this->delay = 60;
            this->collideable = false;
            return;
        }
    }
    else if (this->state == 2)
    {
        this->delay--;
        if (this->delay <= 0 && !Celeste::Pico8::Classic::ClassicObject::check<System::SharedPtr<Classic::player> >(0, 0))
        {
            this->G->psfx(7);
            this->state = 0;
            this->collideable = true;
            this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y, nullptr);
        }
    }
}

void Classic::fall_floor::draw()
{
    if (this->state != 2)
    {
        if (this->state != 1)
        {
            this->E->spr(23.f, this->x, this->y, 1, 1, false, false);
            return;
        }
        this->E->spr((float)(23 + (15 - this->delay) / 5), this->x, this->y, 1, 1, false, false);
    }
}

Classic::fall_floor::fall_floor() : state(0), solid(true), delay(0)
{
}

Classic::fall_floor::~fall_floor()
{
}

RTTI_INFO_IMPL_HASH(4269442631u, ::Celeste::Pico8::Classic::smoke, ThisTypeBaseTypesInfo);

void Classic::smoke::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->spr = 29.f;
    this->spd.Y = -0.1f;
    this->spd.X = 0.3f + this->E->rnd(0.2f);
    this->x += -1.f + this->E->rnd(2.f);
    this->y += -1.f + this->E->rnd(2.f);
    this->flipX = this->G->maybe();
    this->flipY = this->G->maybe();
    this->solids = false;
}

void Classic::smoke::update()
{
    this->spr += 0.2f;
    if (this->spr >= 32.f)
    {
        this->G->destroy_object(System::MakeSharedPtr(this));
    }
}

Classic::smoke::~smoke()
{
}

RTTI_INFO_IMPL_HASH(1997415308u, ::Celeste::Pico8::Classic::fruit, ThisTypeBaseTypesInfo);

void Classic::fruit::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->spr = 26.f;
    this->start = this->y;
    this->off = 0.f;
}

void Classic::fruit::update()
{
    System::SharedPtr<Classic::player> player = Celeste::Pico8::Classic::ClassicObject::collide<System::SharedPtr<Classic::player> >(0, 0);
    if (player != nullptr)
    {
        player->djump = this->G->max_djump;
        this->G->sfx_timer = 20;
        this->E->sfx(13);
        this->G->got_fruit->TryAdd(1 + this->G->level_index());
        this->G->init_object<System::SharedPtr<Classic::lifeup> >(System::MakeObject<Classic::lifeup>(), this->x, this->y, nullptr);
        this->G->destroy_object(System::MakeSharedPtr(this));
        Stats::Increment(Celeste::Stat::PICO_BERRIES, 1);
    }
    this->off += 1.f;
    this->y = this->start + this->E->sin(this->off / 40.f) * 2.5f;
}

Classic::fruit::fruit() : start(0), off(0)
{
}

Classic::fruit::~fruit()
{
}

RTTI_INFO_IMPL_HASH(49728992u, ::Celeste::Pico8::Classic::fly_fruit, ThisTypeBaseTypesInfo);

void Classic::fly_fruit::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->start = this->y;
    this->solids = false;
}

void Classic::fly_fruit::update()
{
    if (this->fly)
    {
        if (this->sfx_delay > 0.f)
        {
            this->sfx_delay -= 1.f;
            if (this->sfx_delay <= 0.f)
            {
                this->G->sfx_timer = 20;
                this->E->sfx(14);
            }
        }
        this->spd.Y = this->G->appr(this->spd.Y, -3.5f, 0.25f);
        if (this->y < -16.f)
        {
            this->G->destroy_object(System::MakeSharedPtr(this));
        }
    }
    else
    {
        if (this->G->has_dashed)
        {
            this->fly = true;
        }
        this->step += 0.05f;
        this->spd.Y = this->E->sin(this->step) * 0.5f;
    }
    System::SharedPtr<Classic::player> player = Celeste::Pico8::Classic::ClassicObject::collide<System::SharedPtr<Classic::player> >(0, 0);
    if (player != nullptr)
    {
        player->djump = this->G->max_djump;
        this->G->sfx_timer = 20;
        this->E->sfx(13);
        this->G->got_fruit->TryAdd(1 + this->G->level_index());
        this->G->init_object<System::SharedPtr<Classic::lifeup> >(System::MakeObject<Classic::lifeup>(), this->x, this->y, nullptr);
        this->G->destroy_object(System::MakeSharedPtr(this));
        Stats::Increment(Celeste::Stat::PICO_BERRIES, 1);
    }
}

void Classic::fly_fruit::draw()
{
    float num = 0.f;
    if (!this->fly)
    {
        if (this->E->sin(this->step) < 0.f)
        {
            num = 1.f + this->E->max(0.f, (float)this->G->sign(this->y - this->start));
        }
    }
    else
    {
        num = System::Math::Modulus((num + 0.25f),3.f);
    }
    this->E->spr(45.f + num, this->x - 6.f, this->y - 2.f, 1, 1, true, false);
    this->E->spr(this->spr, this->x, this->y, 1, 1, false, false);
    this->E->spr(45.f + num, this->x + 6.f, this->y - 2.f, 1, 1, false, false);
}

Classic::fly_fruit::fly_fruit() : start(0), fly(false), step(0.5f), sfx_delay(8.f)
{
}

Classic::fly_fruit::~fly_fruit()
{
}

RTTI_INFO_IMPL_HASH(3588503391u, ::Celeste::Pico8::Classic::lifeup, ThisTypeBaseTypesInfo);

void Classic::lifeup::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->spd.Y = -0.25f;
    this->duration = 30;
    this->x -= 2.f;
    this->y -= 4.f;
    this->flash = 0.f;
    this->solids = false;
}

void Classic::lifeup::update()
{
    this->duration--;
    if (this->duration <= 0)
    {
        this->G->destroy_object(System::MakeSharedPtr(this));
    }
}

void Classic::lifeup::draw()
{
    this->flash += 0.5f;
    this->E->print(u"1000", this->x - 2.f, this->y, 7.f + System::Math::Modulus(this->flash,2.f));
}

Classic::lifeup::lifeup() : duration(0), flash(0)
{
}

Classic::lifeup::~lifeup()
{
}

RTTI_INFO_IMPL_HASH(3543837804u, ::Celeste::Pico8::Classic::fake_wall, ThisTypeBaseTypesInfo);

void Classic::fake_wall::update()
{
    this->hitbox = Microsoft::Xna::Framework::Rectangle(-1, -1, 18, 18);
    System::SharedPtr<Classic::player> player = Celeste::Pico8::Classic::ClassicObject::collide<System::SharedPtr<Classic::player> >(0, 0);
    if (player != nullptr && player->dash_effect_time > 0)
    {
        player->spd.X = (float)(-(float)this->G->sign(player->spd.X)) * 1.5f;
        player->spd.Y = -1.5f;
        player->dash_time = -1;
        this->G->sfx_timer = 20;
        this->E->sfx(16);
        this->G->destroy_object(System::MakeSharedPtr(this));
        this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y, nullptr);
        this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x + 8.f, this->y, nullptr);
        this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y + 8.f, nullptr);
        this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x + 8.f, this->y + 8.f, nullptr);
        this->G->init_object<System::SharedPtr<Classic::fruit> >(System::MakeObject<Classic::fruit>(), this->x + 4.f, this->y + 4.f, nullptr);
    }
    this->hitbox = Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16);
}

void Classic::fake_wall::draw()
{
    this->E->spr(64.f, this->x, this->y, 1, 1, false, false);
    this->E->spr(65.f, this->x + 8.f, this->y, 1, 1, false, false);
    this->E->spr(80.f, this->x, this->y + 8.f, 1, 1, false, false);
    this->E->spr(81.f, this->x + 8.f, this->y + 8.f, 1, 1, false, false);
}

Classic::fake_wall::~fake_wall()
{
}

RTTI_INFO_IMPL_HASH(3395363863u, ::Celeste::Pico8::Classic::key, ThisTypeBaseTypesInfo);

void Classic::key::update()
{
    int32_t num = this->E->flr(this->spr);
    this->spr = 9.f + (this->E->sin((float)this->G->frames / 30.f) + 0.5f) * 1.f;
    int32_t num2 = this->E->flr(this->spr);
    if (num2 == 10 && num2 != num)
    {
        this->flipX = !this->flipX;
    }
    if (Celeste::Pico8::Classic::ClassicObject::check<System::SharedPtr<Classic::player> >(0, 0))
    {
        this->E->sfx(23);
        this->G->sfx_timer = 20;
        this->G->destroy_object(System::MakeSharedPtr(this));
        this->G->has_key = true;
    }
}

Classic::key::~key()
{
}

RTTI_INFO_IMPL_HASH(3526224249u, ::Celeste::Pico8::Classic::chest, ThisTypeBaseTypesInfo);

void Classic::chest::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->x -= 4.f;
    this->start = this->x;
    this->timer = 20.f;
}

void Classic::chest::update()
{
    if (this->G->has_key)
    {
        this->timer -= 1.f;
        this->x = this->start - 1.f + this->E->rnd(3.f);
        if (this->timer <= 0.f)
        {
            this->G->sfx_timer = 20;
            this->E->sfx(16);
            this->G->init_object<System::SharedPtr<Classic::fruit> >(System::MakeObject<Classic::fruit>(), this->x, this->y - 4.f, nullptr);
            this->G->destroy_object(System::MakeSharedPtr(this));
        }
    }
}

Classic::chest::chest() : start(0), timer(0)
{
}

Classic::chest::~chest()
{
}

RTTI_INFO_IMPL_HASH(1221691131u, ::Celeste::Pico8::Classic::platform, ThisTypeBaseTypesInfo);

void Classic::platform::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->x -= 4.f;
    this->solids = false;
    this->hitbox.Width = 16;
    this->last = this->x;
}

void Classic::platform::update()
{
    this->spd.X = this->dir * 0.65f;
    if (this->x < -16.f)
    {
        this->x = 128.f;
    }
    if (this->x > 128.f)
    {
        this->x = -16.f;
    }
    if (!Celeste::Pico8::Classic::ClassicObject::check<System::SharedPtr<Classic::player> >(0, 0))
    {
        System::SharedPtr<Classic::player> player = Celeste::Pico8::Classic::ClassicObject::collide<System::SharedPtr<Classic::player> >(0, -1);
        if (player != nullptr)
        {
            player->move_x((int32_t)(this->x - this->last), 1);
        }
    }
    this->last = this->x;
}

void Classic::platform::draw()
{
    this->E->spr(11.f, this->x, this->y - 1.f, 1, 1, false, false);
    this->E->spr(12.f, this->x + 8.f, this->y - 1.f, 1, 1, false, false);
}

Classic::platform::platform() : dir(0), last(0)
{
}

RTTI_INFO_IMPL_HASH(1283460991u, ::Celeste::Pico8::Classic::message, ThisTypeBaseTypesInfo);

void Classic::message::draw()
{
    System::String text = u"-- celeste mountain --#this memorial to those# perished on the climb";
    if (Celeste::Pico8::Classic::ClassicObject::check<System::SharedPtr<Classic::player> >(4, 0))
    {
        if (this->index < (float)text.get_Length())
        {
            this->index += 0.5f;
            if (this->index >= this->last + 1.f)
            {
                this->last += 1.f;
                this->E->sfx(35);
            }
        }
        Microsoft::Xna::Framework::Vector2 vector(8.f, 96.f);
        int32_t num = 0;
        while ((float)num < this->index)
        {
            if (text[num] != u'#')
            {
                this->E->rectfill(vector.X - 2.f, vector.Y - 2.f, vector.X + 7.f, vector.Y + 6.f, 7.f);
                this->E->print(System::Convert::ToString(text[num]) != nullptr ? System::Convert::ToString(text[num]) : u"", vector.X, vector.Y, 0.f);
                vector.X += 5.f;
            }
            else
            {
                vector.X = 8.f;
                vector.Y += 7.f;
            }
            num++;
        }
        return;
    }
    this->index = 0.f;
    this->last = 0.f;
}

Classic::message::message() : last(0), index(0)
{
}

RTTI_INFO_IMPL_HASH(160068640u, ::Celeste::Pico8::Classic::big_chest::particle, ThisTypeBaseTypesInfo);

Classic::big_chest::particle::particle() : x(0), y(0), h(0), spd(0)
{
}


RTTI_INFO_IMPL_HASH(427147642u, ::Celeste::Pico8::Classic::big_chest, ThisTypeBaseTypesInfo);

void Classic::big_chest::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->hitbox.Width = 16;
}

void Classic::big_chest::draw()
{
    if (this->state == 0)
    {
        System::SharedPtr<Classic::player> player = Celeste::Pico8::Classic::ClassicObject::collide<System::SharedPtr<Classic::player> >(0, 8);
        if (player != nullptr && player->is_solid(0, 1))
        {
            this->E->music(-1, 500, 7);
            this->E->sfx(37);
            this->G->pause_player = true;
            player->spd.X = 0.f;
            player->spd.Y = 0.f;
            this->state = 1;
            this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x, this->y, nullptr);
            this->G->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), this->x + 8.f, this->y, nullptr);
            this->timer = 60.f;
            this->particles = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Classic::big_chest::particle>>>();
        }
        this->E->spr(96.f, this->x, this->y, 1, 1, false, false);
        this->E->spr(97.f, this->x + 8.f, this->y, 1, 1, false, false);
    }
    else if (this->state == 1)
    {
        this->timer -= 1.f;
        this->G->shake = 5;
        this->G->flash_bg = true;
        if (this->timer <= 45.f && this->particles->get_Count() < 50)
        {
            this->particles->Add([&]{ auto tmp_4 = System::MakeObject<Classic::big_chest::particle>(); tmp_4->x = 1.f + this->E->rnd(14.f); tmp_4->y = 0.f; tmp_4->h = 32.f + this->E->rnd(32.f); tmp_4->spd = 8.f + this->E->rnd(8.f); return tmp_4; }());
        }
        if (this->timer < 0.f)
        {
            this->state = 2;
            this->particles->Clear();
            this->G->flash_bg = false;
            this->G->new_bg = true;
            this->G->init_object<System::SharedPtr<Classic::orb> >(System::MakeObject<Classic::orb>(), this->x + 4.f, this->y + 4.f, nullptr);
            this->G->pause_player = false;
        }
        
        {
            auto particle_enumerator = (this->particles)->GetEnumerator();
            while (particle_enumerator->MoveNext())
            {
                auto&& particle = particle_enumerator->get_Current();
                
                particle->y += particle->spd;
                this->E->rectfill(this->x + particle->x, this->y + 8.f - particle->y, this->x + particle->x, this->E->min(this->y + 8.f - particle->y + particle->h, this->y + 8.f), 7.f);
            }
        }
    }
    this->E->spr(112.f, this->x, this->y + 8.f, 1, 1, false, false);
    this->E->spr(113.f, this->x + 8.f, this->y + 8.f, 1, 1, false, false);
}

Classic::big_chest::big_chest() : state(0), timer(0)
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Classic::big_chest::GetSharedMembers(System::Object::shared_members_type& result) const
{
    Classic::ClassicObject::GetSharedMembers(result);
    
    result.Add("Celeste::Pico8::Classic::big_chest::particles", this->particles);
}
#endif

RTTI_INFO_IMPL_HASH(3429262647u, ::Celeste::Pico8::Classic::orb, ThisTypeBaseTypesInfo);

void Classic::orb::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->spd.Y = -4.f;
    this->solids = false;
}

void Classic::orb::draw()
{
    this->spd.Y = this->G->appr(this->spd.Y, 0.f, 0.5f);
    System::SharedPtr<Classic::player> player = Celeste::Pico8::Classic::ClassicObject::collide<System::SharedPtr<Classic::player> >(0, 0);
    if (this->spd.Y == 0.f && player != nullptr)
    {
        this->G->music_timer = 45;
        this->E->sfx(51);
        this->G->freeze = 10;
        this->G->shake = 10;
        this->G->destroy_object(System::MakeSharedPtr(this));
        this->G->max_djump = 2;
        player->djump = 2;
    }
    this->E->spr(102.f, this->x, this->y, 1, 1, false, false);
    float num = (float)this->G->frames / 30.f;
    for (int32_t i = 0; i <= 7; i++)
    {
        this->E->circfill(this->x + 4.f + this->E->cos(num + (float)i / 8.f) * 8.f, this->y + 4.f + this->E->sin(num + (float)i / 8.f) * 8.f, 1.f, 7.f);
    }
}

Classic::orb::~orb()
{
}

RTTI_INFO_IMPL_HASH(213333236u, ::Celeste::Pico8::Classic::flag, ThisTypeBaseTypesInfo);

void Classic::flag::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    Celeste::Pico8::Classic::ClassicObject::init(g, e);
    this->x += 5.f;
    this->score = (float)this->G->got_fruit->get_Count();
    Stats::Increment(Celeste::Stat::PICO_COMPLETES, 1);
    Achievements::Register(Celeste::Achievement::PICO8);
}

void Classic::flag::draw()
{
    this->spr = 118.f + System::Math::Modulus((float)this->G->frames / 5.f,3.f);
    this->E->spr(this->spr, this->x, this->y, 1, 1, false, false);
    if (this->show)
    {
        this->E->rectfill(32.f, 2.f, 96.f, 31.f, 0.f);
        this->E->spr(26.f, 55.f, 6.f, 1, 1, false, false);
        this->E->print(System::String(u"x") + this->score, 64.f, 9.f, 7.f);
        this->G->draw_time(49, 16);
        this->E->print(System::String(u"deaths:") + this->G->deaths, 48.f, 24.f, 7.f);
        return;
    }
    if (Celeste::Pico8::Classic::ClassicObject::check<System::SharedPtr<Classic::player> >(0, 0))
    {
        this->E->sfx(55);
        this->G->sfx_timer = 30;
        this->show = true;
    }
}

Classic::flag::flag() : score(0), show(false)
{
}

RTTI_INFO_IMPL_HASH(1834356220u, ::Celeste::Pico8::Classic::room_title, ThisTypeBaseTypesInfo);

void Classic::room_title::draw()
{
    this->delay -= 1.f;
    if (this->delay < -30.f)
    {
        this->G->destroy_object(System::MakeSharedPtr(this));
        return;
    }
    if (this->delay < 0.f)
    {
        this->E->rectfill(24.f, 58.f, 104.f, 70.f, 0.f);
        if (this->G->room.X == 3 && this->G->room.Y == 1)
        {
            this->E->print(u"old site", 48.f, 62.f, 7.f);
        }
        else if (this->G->level_index() == 30)
        {
            this->E->print(u"summit", 52.f, 62.f, 7.f);
        }
        else
        {
            int32_t num = (1 + this->G->level_index()) * 100;
            this->E->print(System::Convert::ToString(num) + u"m", (float)(52 + ((num < 1000) ? 2 : 0)), 62.f, 7.f);
        }
        this->G->draw_time(4, 4);
    }
}

Classic::room_title::room_title() : delay(5.f)
{
}

Classic::room_title::~room_title()
{
}

RTTI_INFO_IMPL_HASH(2788202537u, ::Celeste::Pico8::Classic::ClassicObject, ThisTypeBaseTypesInfo);

void Classic::ClassicObject::init(System::SharedPtr<Classic> g, System::SharedPtr<Emulator> e)
{
    this->G = g;
    this->E = e;
}

void Classic::ClassicObject::update()
{
}

void Classic::ClassicObject::draw()
{
    if (this->spr > 0.f)
    {
        this->E->spr(this->spr, this->x, this->y, 1, 1, this->flipX, this->flipY);
    }
}

bool Classic::ClassicObject::is_solid(int32_t ox, int32_t oy)
{
    return (oy > 0 && !this->check<System::SharedPtr<Classic::platform> >(ox, 0) && this->check<System::SharedPtr<Classic::platform> >(ox, oy)) || this->G->solid_at(this->x + (float)this->hitbox.X + (float)ox, this->y + (float)this->hitbox.Y + (float)oy, (float)this->hitbox.Width, (float)this->hitbox.Height) || this->check<System::SharedPtr<Classic::fall_floor> >(ox, oy) || this->check<System::SharedPtr<Classic::fake_wall> >(ox, oy);
}

bool Classic::ClassicObject::is_ice(int32_t ox, int32_t oy)
{
    return this->G->ice_at(this->x + (float)this->hitbox.X + (float)ox, this->y + (float)this->hitbox.Y + (float)oy, (float)this->hitbox.Width, (float)this->hitbox.Height);
}

void Classic::ClassicObject::move(float ox, float oy)
{
    this->rem.X = this->rem.X + ox;
    int32_t num = this->E->flr(this->rem.X + 0.5f);
    this->rem.X = this->rem.X - (float)num;
    this->move_x(num, 0);
    this->rem.Y = this->rem.Y + oy;
    num = this->E->flr(this->rem.Y + 0.5f);
    this->rem.Y = this->rem.Y - (float)num;
    this->move_y(num);
}

void Classic::ClassicObject::move_x(int32_t amount, int32_t start)
{
    if (this->solids)
    {
        int32_t num = this->G->sign((float)amount);
        int32_t num2 = start;
        while ((float)num2 <= this->E->abs((float)amount))
        {
            if (this->is_solid(num, 0))
            {
                this->spd.X = 0.f;
                this->rem.X = 0.f;
                return;
            }
            this->x += (float)num;
            num2++;
        }
        return;
    }
    this->x += (float)amount;
}

void Classic::ClassicObject::move_y(int32_t amount)
{
    if (this->solids)
    {
        int32_t num = this->G->sign((float)amount);
        int32_t num2 = 0;
        while ((float)num2 <= this->E->abs((float)amount))
        {
            if (this->is_solid(0, num))
            {
                this->spd.Y = 0.f;
                this->rem.Y = 0.f;
                return;
            }
            this->y += (float)num;
            num2++;
        }
        return;
    }
    this->y += (float)amount;
}

Classic::ClassicObject::ClassicObject() : type(0), collideable(true), solids(true), spr(0), flipX(false), flipY(false)
    , x(0), y(0), hitbox(Microsoft::Xna::Framework::Rectangle(0, 0, 8, 8))
    , spd(Microsoft::Xna::Framework::Vector2(0.f, 0.f)), rem(Microsoft::Xna::Framework::Vector2(0.f, 0.f))
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Classic::ClassicObject::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Pico8::Classic::ClassicObject::G", this->G);
    result.Add("Celeste::Pico8::Classic::ClassicObject::E", this->E);
    result.Add("Celeste::Pico8::Classic::ClassicObject::hitbox", this->hitbox);
    result.Add("Celeste::Pico8::Classic::ClassicObject::spd", this->spd);
    result.Add("Celeste::Pico8::Classic::ClassicObject::rem", this->rem);
}
#endif


RTTI_INFO_IMPL_HASH(3541357480u, ::Celeste::Pico8::Classic, ThisTypeBaseTypesInfo);

void Classic::Init(System::SharedPtr<Emulator> emulator)
{
    this->E = emulator;
    this->room = Microsoft::Xna::Framework::Point(0, 0);
    this->objects = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Classic::ClassicObject>>>();
    this->freeze = 0;
    this->will_restart = false;
    this->delay_restart = 0;
    this->got_fruit = System::MakeObject<System::Collections::Generic::HashSet<int32_t>>();
    this->has_dashed = false;
    this->sfx_timer = 0;
    this->has_key = false;
    this->pause_player = false;
    this->flash_bg = false;
    this->music_timer = 0;
    this->new_bg = false;
    this->room_just_loaded = false;
    this->frames = 0;
    this->seconds = 0;
    this->minutes = 0;
    this->deaths = 0;
    this->max_djump = 1;
    this->start_game = false;
    this->start_game_flash = 0;
    this->clouds = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Classic::Cloud>>>();
    for (int32_t i = 0; i <= 16; i++)
    {
        this->clouds->Add([&]{ auto tmp_0 = System::MakeObject<Classic::Cloud>(); tmp_0->x = this->E->rnd(128.f); tmp_0->y = this->E->rnd(128.f); tmp_0->spd = 1.f + this->E->rnd(4.f); tmp_0->w = 32.f + this->E->rnd(32.f); return tmp_0; }());
    }
    this->particles = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Classic::Particle>>>();
    for (int32_t j = 0; j <= 32; j++)
    {
        this->particles->Add([&]{ auto tmp_1 = System::MakeObject<Classic::Particle>(); tmp_1->x = this->E->rnd(128.f); tmp_1->y = this->E->rnd(128.f); tmp_1->s = this->E->flr(this->E->rnd(5.f) / 4.f); tmp_1->spd = 0.25f + this->E->rnd(5.f); tmp_1->off = this->E->rnd(1.f); tmp_1->c = 6 + this->E->flr(0.5f + this->E->rnd(1.f)); return tmp_1; }());
    }
    this->dead_particles = System::MakeObject<System::Collections::Generic::List<System::SharedPtr<Classic::DeadParticle>>>();
    this->title_screen();
}

void Classic::title_screen()
{
    this->got_fruit = System::MakeObject<System::Collections::Generic::HashSet<int32_t>>();
    this->frames = 0;
    this->deaths = 0;
    this->max_djump = 1;
    this->start_game = false;
    this->start_game_flash = 0;
    this->E->music(40, 0, 7);
    this->load_room(7, 3);
}

void Classic::begin_game()
{
    this->frames = 0;
    this->seconds = 0;
    this->minutes = 0;
    this->music_timer = 0;
    this->start_game = false;
    this->E->music(0, 0, 7);
    this->load_room(0, 0);
}

int32_t Classic::level_index()
{
    return this->room.X % 8 + this->room.Y * 8;
}

bool Classic::is_title()
{
    return this->level_index() == 31;
}

void Classic::psfx(int32_t num)
{
    if (this->sfx_timer <= 0)
    {
        this->E->sfx(num);
    }
}

void Classic::draw_player(System::SharedPtr<Classic::ClassicObject> obj, int32_t djump)
{
    int32_t num = 0;
    if (djump == 2)
    {
        if (this->E->flr((float)(this->frames / 3 % 2)) == 0)
        {
            num = 160;
        }
        else
        {
            num = 144;
        }
    }
    else if (djump == 0)
    {
        num = 128;
    }
    this->E->spr(obj->spr + (float)num, obj->x, obj->y, 1, 1, obj->flipX, obj->flipY);
}

void Classic::break_spring(System::SharedPtr<Classic::spring> obj)
{
    obj->hide_in = 15;
}

void Classic::break_fall_floor(System::SharedPtr<Classic::fall_floor> obj)
{
    if (obj->state == 0)
    {
        this->psfx(15);
        obj->state = 1;
        obj->delay = 15;
        this->init_object<System::SharedPtr<Classic::smoke> >(System::MakeObject<Classic::smoke>(), obj->x, obj->y, nullptr);
        System::SharedPtr<Classic::spring> spring = obj->collide<System::SharedPtr<Classic::spring> >(0, -1);
        if (spring != nullptr)
        {
            this->break_spring(spring);
        }
    }
}

void Classic::destroy_object(System::SharedPtr<Classic::ClassicObject> obj)
{
    int32_t num = this->objects->IndexOf(obj);
    if (num >= 0)
    {
        this->objects->idx_set(num, nullptr);
    }
}

void Classic::kill_player(System::SharedPtr<Classic::player> obj)
{
    this->sfx_timer = 12;
    this->E->sfx(0);
    this->deaths++;
    this->shake = 10;
    this->destroy_object(obj);
    Stats::Increment(Celeste::Stat::PICO_DEATHS, 1);
    this->dead_particles->Clear();
    for (int32_t i = 0; i <= 7; i++)
    {
        float num = (float)i / 8.f;
        this->dead_particles->Add([&]{ auto tmp_2 = System::MakeObject<Classic::DeadParticle>(); tmp_2->x = obj->x + 4.f; tmp_2->y = obj->y + 4.f; tmp_2->t = 10; tmp_2->spd = Microsoft::Xna::Framework::Vector2(this->E->cos(num) * 3.f, this->E->sin(num + 0.5f) * 3.f); return tmp_2; }());
    }
    this->restart_room();
}

void Classic::restart_room()
{
    this->will_restart = true;
    this->delay_restart = 15;
}

void Classic::next_room()
{
    if (this->room.X == 2 && this->room.Y == 1)
    {
        this->E->music(30, 500, 7);
    }
    else if (this->room.X == 3 && this->room.Y == 1)
    {
        this->E->music(20, 500, 7);
    }
    else if (this->room.X == 4 && this->room.Y == 2)
    {
        this->E->music(30, 500, 7);
    }
    else if (this->room.X == 5 && this->room.Y == 3)
    {
        this->E->music(30, 500, 7);
    }
    if (this->room.X == 7)
    {
        this->load_room(0, this->room.Y + 1);
        return;
    }
    this->load_room(this->room.X + 1, this->room.Y);
}

void Classic::load_room(int32_t x, int32_t y)
{
    this->room_just_loaded = true;
    this->has_dashed = false;
    this->has_key = false;
    for (int32_t i = 0; i < this->objects->get_Count(); i++)
    {
        this->objects->idx_set(i, nullptr);
    }
    this->room.X = x;
    this->room.Y = y;
    for (int32_t j = 0; j <= 15; j++)
    {
        for (int32_t k = 0; k <= 15; k++)
        {
            int32_t num = this->E->mget(this->room.X * 16 + j, this->room.Y * 16 + k);
            if (num == 11)
            {
                this->init_object<System::SharedPtr<Classic::platform> >(System::MakeObject<Classic::platform>(), (float)(j * 8), (float)(k * 8), nullptr)->dir = -1.f;
            }
            else if (num == 12)
            {
                this->init_object<System::SharedPtr<Classic::platform> >(System::MakeObject<Classic::platform>(), (float)(j * 8), (float)(k * 8), nullptr)->dir = 1.f;
            }
            else
            {
                System::SharedPtr<Classic::ClassicObject> classicObject;
                if (num == 1)
                {
                    classicObject = System::MakeObject<Classic::player_spawn>();
                }
                else if (num == 18)
                {
                    classicObject = System::MakeObject<Classic::spring>();
                }
                else if (num == 22)
                {
                    classicObject = System::MakeObject<Classic::balloon>();
                }
                else if (num == 23)
                {
                    classicObject = System::MakeObject<Classic::fall_floor>();
                }
                else if (num == 86)
                {
                    classicObject = System::MakeObject<Classic::message>();
                }
                else if (num == 96)
                {
                    classicObject = System::MakeObject<Classic::big_chest>();
                }
                else if (num == 118)
                {
                    classicObject = System::MakeObject<Classic::flag>();
                }
                else if (!this->got_fruit->Contains(1 + this->level_index()))
                {
                    if (num == 26)
                    {
                        classicObject = System::MakeObject<Classic::fruit>();
                    }
                    else if (num == 28)
                    {
                        classicObject = System::MakeObject<Classic::fly_fruit>();
                    }
                    else if (num == 64)
                    {
                        classicObject = System::MakeObject<Classic::fake_wall>();
                    }
                    else if (num == 8)
                    {
                        classicObject = System::MakeObject<Classic::key>();
                    }
                    else if (num == 20)
                    {
                        classicObject = System::MakeObject<Classic::chest>();
                    }
                }
                if (classicObject != nullptr)
                {
                    this->init_object<System::SharedPtr<Classic::ClassicObject> >(classicObject, (float)(j * 8), (float)(k * 8), System::Nullable<int32_t>(num));
                }
            }
        }
    }
    if (!this->is_title())
    {
        this->init_object<System::SharedPtr<Classic::room_title> >(System::MakeObject<Classic::room_title>(), 0.f, 0.f, nullptr);
    }
}

void Classic::Update()
{
    this->frames = (this->frames + 1) % 30;
    if (this->frames == 0 && this->level_index() < 30)
    {
        this->seconds = (this->seconds + 1) % 60;
        if (this->seconds == 0)
        {
            this->minutes++;
        }
    }
    if (this->music_timer > 0)
    {
        this->music_timer--;
        if (this->music_timer <= 0)
        {
            this->E->music(10, 0, 7);
        }
    }
    if (this->sfx_timer > 0)
    {
        this->sfx_timer--;
    }
    if (this->freeze > 0)
    {
        this->freeze--;
        return;
    }
    if (this->shake > 0 && Settings::Instance->ScreenShake != Celeste::ScreenshakeAmount::Off)
    {
        this->shake--;
        this->E->camera();
        if (this->shake > 0)
        {
            if (Settings::Instance->ScreenShake == Celeste::ScreenshakeAmount::On)
            {
                this->E->camera(-2.f + this->E->rnd(5.f), -2.f + this->E->rnd(5.f));
            }
            else
            {
                this->E->camera(-1.f + this->E->rnd(3.f), -1.f + this->E->rnd(3.f));
            }
        }
    }
    if (this->will_restart && this->delay_restart > 0)
    {
        this->delay_restart--;
        if (this->delay_restart <= 0)
        {
            this->will_restart = true;
            this->load_room(this->room.X, this->room.Y);
        }
    }
    this->room_just_loaded = false;
    int32_t num = 0;
    IL_233:
    while (num != -1)
    {
        int32_t i = num;
        num = -1;
        while (i < this->objects->get_Count())
        {
            System::SharedPtr<Classic::ClassicObject> classicObject = this->objects->idx_get(i);
            if (classicObject != nullptr)
            {
                classicObject->move(classicObject->spd.X, classicObject->spd.Y);
                classicObject->update();
                if (this->room_just_loaded)
                {
                    this->room_just_loaded = false;
                    num = i;
                    IL_224:
                    while (this->objects->IndexOf(nullptr) >= 0)
                    {
                        this->objects->Remove(nullptr);
                    }
                    goto IL_233;
                }
            }
            i++;
        }
        goto IL_224;
    }
    if (this->is_title())
    {
        if (!this->start_game && (this->E->btn(this->k_jump) || this->E->btn(this->k_dash)))
        {
            this->E->music(-1, 0, 0);
            this->start_game_flash = 50;
            this->start_game = true;
            this->E->sfx(38);
        }
        if (this->start_game)
        {
            this->start_game_flash--;
            if (this->start_game_flash <= -30)
            {
                this->begin_game();
            }
        }
    }
}

void Classic::Draw()
{
    this->E->pal();
    if (this->start_game)
    {
        int32_t num = 10;
        if (this->start_game_flash > 10)
        {
            if (this->frames % 10 < 5)
            {
                num = 7;
            }
        }
        else if (this->start_game_flash > 5)
        {
            num = 2;
        }
        else if (this->start_game_flash > 0)
        {
            num = 1;
        }
        else
        {
            num = 0;
        }
        if (num < 10)
        {
            this->E->pal(6, num);
            this->E->pal(12, num);
            this->E->pal(13, num);
            this->E->pal(5, num);
            this->E->pal(1, num);
            this->E->pal(7, num);
        }
    }
    int32_t num2 = 0;
    if (this->flash_bg)
    {
        num2 = this->frames / 5;
    }
    else if (this->new_bg)
    {
        num2 = 2;
    }
    this->E->rectfill(0.f, 0.f, 128.f, 128.f, (float)num2);
    if (!this->is_title())
    {
        auto cloud_enumerator = (this->clouds)->GetEnumerator();
        while (cloud_enumerator->MoveNext())
        {
            auto&& cloud = cloud_enumerator->get_Current();
            
            cloud->x += cloud->spd;
            this->E->rectfill(cloud->x, cloud->y, cloud->x + cloud->w, cloud->y + 4.f + (1.f - cloud->w / 64.f) * 12.f, (float)(this->new_bg ? 14 : 1));
            if (cloud->x > 128.f)
            {
                cloud->x = -cloud->w;
                cloud->y = this->E->rnd(120.f);
            }
        }
    }
    this->E->map(this->room.X * 16, this->room.Y * 16, 0, 0, 16, 16, 2);
    for (int32_t i = 0; i < this->objects->get_Count(); i++)
    {
        System::SharedPtr<Classic::ClassicObject> classicObject = this->objects->idx_get(i);
        if (classicObject != nullptr && (System::ObjectExt::Is<Classic::platform>(classicObject) || System::ObjectExt::Is<Classic::big_chest>(classicObject)))
        {
            this->draw_object(classicObject);
        }
    }
    int32_t tx = this->is_title() ? -4 : 0;
    this->E->map(this->room.X * 16, this->room.Y * 16, tx, 0, 16, 16, 1);
    for (int32_t j = 0; j < this->objects->get_Count(); j++)
    {
        System::SharedPtr<Classic::ClassicObject> classicObject2 = this->objects->idx_get(j);
        if (classicObject2 != nullptr && !(System::ObjectExt::Is<Classic::platform>(classicObject2)) && !(System::ObjectExt::Is<Classic::big_chest>(classicObject2)))
        {
            this->draw_object(classicObject2);
        }
    }
    this->E->map(this->room.X * 16, this->room.Y * 16, 0, 0, 16, 16, 3);
    
    {
        auto particle_enumerator = (this->particles)->GetEnumerator();
        while (particle_enumerator->MoveNext())
        {
            auto&& particle = particle_enumerator->get_Current();
            
            particle->x += particle->spd;
            particle->y += this->E->sin(particle->off);
            particle->off += this->E->min(0.05f, particle->spd / 32.f);
            this->E->rectfill(particle->x, particle->y, particle->x + (float)particle->s, particle->y + (float)particle->s, (float)particle->c);
            if (particle->x > 132.f)
            {
                particle->x = -4.f;
                particle->y = this->E->rnd(128.f);
            }
        }
    }
    for (int32_t k = this->dead_particles->get_Count() - 1; k >= 0; k--)
    {
        System::SharedPtr<Classic::DeadParticle> deadParticle = this->dead_particles->idx_get(k);
        deadParticle->x += deadParticle->spd.X;
        deadParticle->y += deadParticle->spd.Y;
        deadParticle->t--;
        if (deadParticle->t <= 0)
        {
            this->dead_particles->RemoveAt(k);
        }
        this->E->rectfill(deadParticle->x - (float)(deadParticle->t / 5), deadParticle->y - (float)(deadParticle->t / 5), deadParticle->x + (float)(deadParticle->t / 5), deadParticle->y + (float)(deadParticle->t / 5), (float)(14 + deadParticle->t % 2));
    }
    this->E->rectfill(-5.f, -5.f, -1.f, 133.f, 0.f);
    this->E->rectfill(-5.f, -5.f, 133.f, -1.f, 0.f);
    this->E->rectfill(-5.f, 128.f, 133.f, 133.f, 0.f);
    this->E->rectfill(128.f, -5.f, 133.f, 133.f, 0.f);
    if (this->is_title())
    {
        this->E->print(u"press button", 42.f, 96.f, 5.f);
    }
    if (this->level_index() == 30)
    {
        System::SharedPtr<Classic::ClassicObject> classicObject3;
        
        {
            auto classicObject4_enumerator = (this->objects)->GetEnumerator();
            while (classicObject4_enumerator->MoveNext())
            {
                auto&& classicObject4 = classicObject4_enumerator->get_Current();
                
                if (System::ObjectExt::Is<Classic::player>(classicObject4))
                {
                    classicObject3 = classicObject4;
                    break;
                }
            }
        }
        if (classicObject3 != nullptr)
        {
            float num3 = this->E->min(24.f, 40.f - this->E->abs(classicObject3->x + 4.f - 64.f));
            this->E->rectfill(0.f, 0.f, num3, 128.f, 0.f);
            this->E->rectfill(128.f - num3, 0.f, 128.f, 128.f, 0.f);
        }
    }
}

void Classic::draw_object(System::SharedPtr<Classic::ClassicObject> obj)
{
    obj->draw();
}

void Classic::draw_time(int32_t x, int32_t y)
{
    int32_t num = this->seconds;
    int32_t num2 = this->minutes % 60;
    int32_t num3 = this->E->flr((float)(this->minutes / 60));
    this->E->rectfill((float)x, (float)y, (float)(x + 32), (float)(y + 6), 0.f);
    this->E->print(System::StringExtra::Concat(System::MakeArray<System::SharedPtr<System::Object>>({System::ExplicitCast<System::Object>((num3 < 10) ? System::String(u"0") : System::String(u"")), System::ExplicitCast<System::Object>(num3), System::ExplicitCast<System::Object>(u":"), System::ExplicitCast<System::Object>((num2 < 10) ? System::String(u"0") : System::String(u"")), System::ExplicitCast<System::Object>(num2), System::ExplicitCast<System::Object>(u":"), System::ExplicitCast<System::Object>((num < 10) ? System::String(u"0") : System::String(u"")), System::ExplicitCast<System::Object>(num)})), (float)(x + 1), (float)(y + 1), 7.f);
}

float Classic::clamp(float val, float a, float b)
{
    return this->E->max(a, this->E->min(b, val));
}

float Classic::appr(float val, float target, float amount)
{
    if (val <= target)
    {
        return this->E->min(val + amount, target);
    }
    return this->E->max(val - amount, target);
}

int32_t Classic::sign(float v)
{
    if (v > 0.f)
    {
        return 1;
    }
    if (v >= 0.f)
    {
        return 0;
    }
    return -1;
}

bool Classic::maybe()
{
    return this->E->rnd(1.f) < 0.5f;
}

bool Classic::solid_at(float x, float y, float w, float h)
{
    return this->tile_flag_at(x, y, w, h, 0);
}

bool Classic::ice_at(float x, float y, float w, float h)
{
    return this->tile_flag_at(x, y, w, h, 4);
}

bool Classic::tile_flag_at(float x, float y, float w, float h, int32_t flag)
{
    int32_t num = (int32_t)this->E->max(0.f, (float)this->E->flr(x / 8.f));
    while ((float)num <= this->E->min(15.f, (x + w - 1.f) / 8.f))
    {
        int32_t num2 = (int32_t)this->E->max(0.f, (float)this->E->flr(y / 8.f));
        while ((float)num2 <= this->E->min(15.f, (y + h - 1.f) / 8.f))
        {
            if (this->E->fget(this->tile_at(num, num2), flag))
            {
                return true;
            }
            num2++;
        }
        num++;
    }
    return false;
}

int32_t Classic::tile_at(int32_t x, int32_t y)
{
    return this->E->mget(this->room.X * 16 + x, this->room.Y * 16 + y);
}

bool Classic::spikes_at(float x, float y, int32_t w, int32_t h, float xspd, float yspd)
{
    int32_t num = (int32_t)this->E->max(0.f, (float)this->E->flr(x / 8.f));
    while ((float)num <= this->E->min(15.f, (x + (float)w - 1.f) / 8.f))
    {
        int32_t num2 = (int32_t)this->E->max(0.f, (float)this->E->flr(y / 8.f));
        while ((float)num2 <= this->E->min(15.f, (y + (float)h - 1.f) / 8.f))
        {
            int32_t num3 = this->tile_at(num, num2);
            if (num3 == 17 && (this->E->mod(y + (float)h - 1.f, 8.f) >= 6.f || y + (float)h == (float)(num2 * 8 + 8)) && yspd >= 0.f)
            {
                return true;
            }
            if (num3 == 27 && this->E->mod(y, 8.f) <= 2.f && yspd <= 0.f)
            {
                return true;
            }
            if (num3 == 43 && this->E->mod(x, 8.f) <= 2.f && xspd <= 0.f)
            {
                return true;
            }
            if (num3 == 59 && (System::Math::Modulus((x + (float)w - 1.f),8.f) >= 6.f || x + (float)w == (float)(num * 8 + 8)) && xspd >= 0.f)
            {
                return true;
            }
            num2++;
        }
        num++;
    }
    return false;
}

Classic::Classic() : freeze(0), shake(0), will_restart(false), delay_restart(0), has_dashed(false), sfx_timer(0)
    , has_key(false), pause_player(false), flash_bg(false), music_timer(0), new_bg(false), k_left(0), k_right(1)
    , k_up(2), k_down(3), k_jump(4), k_dash(5), frames(0), seconds(0), minutes(0), deaths(0), max_djump(0)
    , start_game(false), start_game_flash(0), room_just_loaded(false)
{
}

Classic::~Classic()
{
}

#ifdef ASPOSE_GET_SHARED_MEMBERS
void Classic::GetSharedMembers(System::Object::shared_members_type& result) const
{
    System::Object::GetSharedMembers(result);
    
    result.Add("Celeste::Pico8::Classic::E", this->E);
    result.Add("Celeste::Pico8::Classic::room", this->room);
    result.Add("Celeste::Pico8::Classic::objects", this->objects);
    result.Add("Celeste::Pico8::Classic::got_fruit", this->got_fruit);
    result.Add("Celeste::Pico8::Classic::clouds", this->clouds);
    result.Add("Celeste::Pico8::Classic::particles", this->particles);
    result.Add("Celeste::Pico8::Classic::dead_particles", this->dead_particles);
}
#endif

} // namespace Pico8
} // namespace Celeste
