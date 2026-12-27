#include "common.h"

void chscorepoints_update(Actor *arg0);
void func_80105834(Actor *);
void chscorepoints_draw(Actor *this, Gfx **gfx);
void chscorepoints_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);

ActorData D_808003C0_chscorepoints = {
    /*0x0*/ 0x33D,
    /*0x2*/ 0x14E,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chscorepoints_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chscorepoints_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chscorepoints_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chscorepoints_getActorData()
{
    return &D_808003C0_chscorepoints;
}
void *actor_getAdditionalMem(Actor *, u32);

void chscorepoints_init(Actor *this) {
    char text[32];
    s32 length;

    string_setNull(text);
    string_IToA(text, this->actorData[4]);
    length = string_length(text);
    actor_resizeAdditionalMem(this, 0, length + 1);
    rare_memcpy(actor_getAdditionalMem(this, 0), text, length + 1);
    this->unk58 = 0.8f;
    if (this->actorData[5] & 1) {
        if ((s32)this->actorData[4] < 0) {
            soundEffect_play(0xF);
        } else {
            soundEffect_play(0xE);
        }
    }
}

s32 timer_reachedZero(void *);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
f32 func_80013970(f32);
f32 time_getDelta(void);
void func_80101FDC(Actor *, u32);
void _subaddiefade_startFadeOut(Actor *);

void chscorepoints_update(Actor *arg0) {
    s32 done;
    f32 scale;

    switch (arg0->unk70_10) {
        case 1:
            done = timer_reachedZero(&arg0->unk58);
            scale = ml_mapEaseInOut_f(arg0->unk58, 0.0f, 0.8f, 0.0f, 720.0f);
            scale = func_80013970(scale);
            arg0->actorDataf[6] = scale * 50.0f;
            if (done != 0) {
                _subaddiefade_startFadeOut(arg0);
                func_80101FDC(arg0, 2);
            }
            break;
        case 2:
            arg0->actorDataf[6] = 0.0f;
            arg0->position[1] += time_getDelta() * 120.0f;
            break;
    }
}

s32 map_getActiveViewport();
void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32);
void graphics_setTextFont(s32);
void graphics_setTextPattern(s32);
void graphics_startTextDraw(Gfx **);
void graphics_stopTextDraw(Gfx **);
s32 gcbound_getViewport(s32);
s32 camera_projectPoint(s32, f32 *, f32 *, s32 *);
void graphics_drawString(Gfx **, s32, s32, char *);
s32 _subaddiefade_getAlpha(Actor *);

void chscorepoints_draw(Actor *this, Gfx **gfx) {
    s32 player = *(s32 *)((u8 *)this + 0x54);
    s32 cam;
    f32 screen[2];
    f32 pos[3];
    s32 pad;
    s32 visible;
    s32 pad2;
    s32 r;

    cam = map_getActiveViewport();
    graphics_resetTextParams();
    graphics_setTextAlpha(_subaddiefade_getAlpha(this));
    graphics_setTextFont(1);
    graphics_setTextPattern(*(s32 *)((u8 *)this + 0x50));
    graphics_startTextDraw(gfx);
    if ((player == -1) || (gcbound_getViewport(player) == cam)) {
        ml_vec3f_copy(pos, this->position);
        pos[1] += *(f32 *)((u8 *)this + 0x30);
        r = camera_projectPoint(cam, pos, screen, &visible);
        if (visible && r) {
            graphics_drawString(gfx, screen[0], screen[1], actor_getAdditionalMem(this, 0));
        }
    }
    graphics_stopTextDraw(gfx);
}

s32 game_getControllerIndex(s32);
void *actor_spawnWithYaw_f32(s32, s32 *, s32);
s32 ml_vec3f_assign_value(s32 *, f32, f32, f32);

void chscorepoints_spawn(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
  void *temp_v0;
  s32 *new_var;
  s32 sp1C;
  void *sp18;
  ml_vec3f_assign_value(&sp1C, (f32) arg2, (f32) arg3, (f32) arg4);
  temp_v0 = actor_spawnWithYaw_f32(0x14E, &sp1C, 0);
  sp18 = temp_v0;
  new_var = (s32 *) (((s8 *) temp_v0) + 0x54);
  *((s32 *) (((s8 *) temp_v0) + 0x28)) = arg0;
  *((s32 *) (((s8 *) temp_v0) + 0x2C)) = arg5;
  *new_var = arg1;
  *((s32 *) (((s8 *) sp18) + 0x50)) = (s32) (game_getControllerIndex(arg1) + 0xC29);
}

extern s32 _chscorepoints_spawn;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} Struct_ch_scorepoints_arg2;

void chscorepoints_queueSpawn(s32 arg0, s32 arg1, Struct_ch_scorepoints_arg2 *arg2, s32 arg3) {
    _chbaddiesetup_addCallbackWithSixArgs(&_chscorepoints_spawn, arg0, arg1, (s32) arg2->unk0, (s32) arg2->unk4, (s32) arg2->unk8, arg3);
}
