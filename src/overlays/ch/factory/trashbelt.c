#include "common.h"

typedef struct {
    s32 unk0;
    s16 unk4[7];
} Struct_chfactorytrashbelt;

void character_getCoords(s32, f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_800138D0(f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void character_addVelocityToPosition(s32, f32 *);
void _subaddieaudioloop_update(Actor *, f32 *, s32, s32 *);
f32 timer_countUp(f32 *);
void modelRender_drawModelToBuffer(GraphicsBuffers *, f32 *, f32 *, f32, f32 *, s32);
s32 actor_setSecondaryModel(ActorMarker *);
void actor_sendOnscreenEvent();
u32 character_getActiveIndex(void);
s32 character_isStable(s32);
void func_800DF830(s32);
void modelRender_setPreDrawCallback(s32 (*)(Actor *), Actor *);
void* actor_getAdditionalMem(Actor*, u32);
void vtxList_markBuffersForFree(s16);
void modelRender_setVertexList(s32);
void modelRender_setLighting(s32, s32, s32, s32);
void modelRender_setVertexColors(s32);
s32 vtxList_getColorList(s16);
s32 vtxList_getVertexBuffer(s16, s32);
s32 vtxList_createBuffers(s32, s32, s32, s32, s32, s32);

void chfactorytrashbelt_update(Actor *this);
void func_80105834(Actor *);
void chfactorytrashbelt_draw(Actor *this, GraphicsBuffers *gfx);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfactorytrashbelt_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

s32 D_808005C0_chfactorytrashbelt[5] = { 0x00130527, 0x000A0080, 0x00164650, 0x000100C8, 0x17700000 };
Vec3f D_808005D4_chfactorytrashbelt = { { -700.0f, 0.0f, 0.0f } };
Vec3f D_808005E0_chfactorytrashbelt = { { 0.0f, 90.0f, 0.0f } };

ActorData D_808005EC_chfactorytrashbelt = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x403,
    /*0x4*/ 0x87D,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactorytrashbelt_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chfactorytrashbelt_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x400,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x14,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chfactorytrashbelt_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfactorytrashbelt_update(Actor *this) {
    f32 position[3];
    f32 wave;
    f32 duration;

    character_getCoords(character_getActiveIndex(), position);
    if (position[0] < 500.0f && position[0] > -500.0f && position[2] < 600.0f && position[2] > -600.0f && character_isStable(character_getActiveIndex())) {
        wave = func_800138D0(ml_map_f(position[0], -700.0f, 700.0f, 0.0f, 1.5f) * 360.0f * 7.0f);
        ml_vec3f_assign_value(position, 200.0f / (this->unk74_7 / 70.0f), wave * 1.5f * 5.0f, 0.0f);
        character_addVelocityToPosition(character_getActiveIndex(), position);
    }
    _subaddieaudioloop_update(this, this->position, 1, D_808005C0_chfactorytrashbelt);
    wave = timer_countUp(&this->unk58);
    duration = this->unk74_7 / 70.0f;
    if (duration <= wave) {
        this->unk58 -= duration;
    }
}

void chfactorytrashbelt_draw(Actor *this, GraphicsBuffers *gfx) {
    Struct_chfactorytrashbelt *mem = actor_getAdditionalMem(this, 0);
    f32 offset = ml_map_f(this->unk58, 0.0f, this->unk74_7 / 70.0f, 0.0f, 200.0f);
    s32 i;
    f32 phase;

    for (i = 0; i < 7; i++) {
        Vec3f position = D_808005D4_chfactorytrashbelt;
        Vec3f rotation = D_808005E0_chfactorytrashbelt;

        position.f[0] += i * 200.0f + offset;
        phase = ml_map_f(position.f[0], -700.0f, 700.0f, 0.0f, 1.0f);
        position.f[1] = this->position[1] + func_800138D0(phase * 360.0f * 7.0f) * 1.5f;
        rotation.f[0] = func_800138D0(phase * 360.0f * 7.0f);
        mem->unk0 = i;
        func_800DF830(1);
        modelRender_setPreDrawCallback(actor_sendOnscreenEvent, this);
        modelRender_drawModelToBuffer(gfx, position.f, rotation.f, 1.0f, NULL, actor_setSecondaryModel(this->marker));
    }
}

s32 chfactorytrashbelt_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chfactorytrashbelt *mem;
    s32 i;
    s32 j;
    s32 k;
    s32 temp;
    void *unused = &arg2;
    s16 id;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x95:
            for (i = 0; i < 7; i++) {
                mem->unk4[i] = 0;
            }
            break;
        case 0x29:
            temp = arg2;
            for (j = 0; j < 7; j++) {
                mem->unk4[j] = vtxList_createBuffers(temp, arg0->marker->unk14, 1, 1, arg0->marker->unk16, 0);
            }
            break;
        case 0x2A:
            for (k = 0; k < 7; k++) {
                if (mem->unk4[k]) {
                    vtxList_markBuffersForFree(mem->unk4[k]);
                    mem->unk4[k] = 0;
                }
            }
            break;
        case 0x1F:
            id = mem->unk4[mem->unk0];
            modelRender_setVertexList(vtxList_getVertexBuffer(id, 0));
            modelRender_setLighting(2, -2, 0, arg0->alpha);
            modelRender_setVertexColors(vtxList_getColorList(id));
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chfactorytrashbelt_getActorData()
{
    return &D_808005EC_chfactorytrashbelt;
}
