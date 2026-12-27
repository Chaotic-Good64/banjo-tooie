#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[0x39];
    u8 unk65;
    u8 pad66[0x6];
    s32 unk6C;
    u8 pad70[0x2];
    u16 unk72;
} Struct_lagoon_bits_arg0;

s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);

void func_80102EC0(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chlagoonbits_actor366_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlagoonbits_eventHandler(Actor *, ActorEventId, s32);
void chlagoonbits_removeCollected(Struct_lagoon_bits_arg0 *actor);
void chlagoonbits_updatePiece(Struct_lagoon_bits_arg0 *);
void chlagoonbits_breakPiece(Actor *this);
void chlagoonbits_breakJinjoPiece(u8 *arg0);
void chlagoonbits_breakLowerPiece(Actor *this);
void chlagoonbits_breakLargePiece(Actor *actor);
void chlagoonbits_breakJinjoBox(Actor *this);

void chlagoonbits_update(Struct_lagoon_bits_arg0 *arg0);
void chlagoonbits_init(s32 arg0);
void chlagoonbits_actor36C_init(Struct_lagoon_bits_arg0 *arg0);
void chlagoonbits_actor36D_init(Actor *actor);
void actor_mark_delete();

s32 D_808007D0_chlagoonbits[13] = {
    0x001D09DD, 0x002B0300, 0x04000022, 0x01800200, 0x04800600, 0x00150000, 0x00990019, 0x00000007,
    0x002D0032, 0x004B0020, 0x80C8C0C0, 0x000E0050, 0x00640000,
};

ActorData D_80800804_chlagoonbits = {
    /*0x0*/ 0x198,
    /*0x2*/ 0x366,
    /*0x4*/ 0x75F,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0xCE,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlagoonbits_actor366_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chlagoonbits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080084C_chlagoonbits = {
    /*0x0*/ 0x302,
    /*0x2*/ 0x367,
    /*0x4*/ 0x761,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlagoonbits_removeCollected,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chlagoonbits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800894_chlagoonbits = {
    /*0x0*/ 0x302,
    /*0x2*/ 0x368,
    /*0x4*/ 0x761,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlagoonbits_removeCollected,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chlagoonbits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808008DC_chlagoonbits = {
    /*0x0*/ 0x303,
    /*0x2*/ 0x369,
    /*0x4*/ 0x762,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlagoonbits_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0xCD,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlagoonbits_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chlagoonbits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800924_chlagoonbits = {
    /*0x0*/ 0x301,
    /*0x2*/ 0x36C,
    /*0x4*/ 0x786,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlagoonbits_actor36C_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chlagoonbits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080096C_chlagoonbits = {
    /*0x0*/ 0x2F9,
    /*0x2*/ 0x36D,
    /*0x4*/ 0x765,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x804,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlagoonbits_actor36D_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chlagoonbits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808009B4_chlagoonbits[6] = { 0x001B0013, 0x04F4000A, 0x00CC0016, 0x6D600001, 0x04E209C4, 0x00000000 };
s32 D_808009CC_chlagoonbits[6] = { 0x001B0013, 0x04C8000D, 0x00F3010C, 0x00166D60, 0x000104E2, 0x09C40000 };
s32 D_808009E4_chlagoonbits[6] = { 0x001B0013, 0x04C8000D, 0x00F3010C, 0x00166D60, 0x000104E2, 0x09C40000 };

s32 D_808009FC_chlagoonbits[13] = {
    0x001D09DD, 0x002B0300, 0x04000022, 0x01800200, 0x04800600, 0x00150000, 0x00990019, 0x00000007,
    0x002D0032, 0x004B0020, 0x80C0C0C0, 0x000E0050, 0x00640000,
};

s32 D_80800A30_chlagoonbits[13] = {
    0x001D09DD, 0x002B0300, 0x04000022, 0x01800200, 0x04800600, 0x00150000, 0x00990019, 0x00000007,
    0x002D0032, 0x004B0020, 0x788C80C0, 0x000E0050, 0x00640000,
};

s32 D_80800A64_chlagoonbits[6] = { 0x001B0013, 0x0413000A, 0x00E60016, 0x6D600001, 0x04E209C4, 0x00000000 };
s32 D_80800A7C_chlagoonbits[3] = { 0xC60AE800, 0x460F5C00, 0xC61C1800 };
s32 D_80800A88_chlagoonbits[4] = { 0xC60E5800, 0x460F5C00, 0xC61C1800, 0x00000000 };

ActorData* chlagoonbits_actor366_getActorData()
{
    return &D_80800804_chlagoonbits;
}

ActorData* chlagoonbits_actor367_getActorData()
{
    return &D_8080084C_chlagoonbits;
}

ActorData* chlagoonbits_actor368_getActorData()
{
    return &D_80800894_chlagoonbits;
}

ActorData* chlagoonbits_actor369_getActorData()
{
    return &D_808008DC_chlagoonbits;
}

ActorData* chlagoonbits_actor36C_getActorData()
{
    return &D_80800924_chlagoonbits;
}

ActorData* chlagoonbits_actor36D_getActorData()
{
    return &D_8080096C_chlagoonbits;
}

void chlagoonbits_actor366_init(s32 arg0) 
{
}

void chlagoonbits_removeCollected(Struct_lagoon_bits_arg0 *actor) {
    s32 flag = (((u32)(actor->unk6C << 11)) >> 20) == 0x368 ? 0xCB : 0xCC;

    if (flag_getValue(flag)) {
        actor_mark_delete((Actor *)actor);
    }
}

void chlagoonbits_init(s32 arg0) 
{
}

void chlagoonbits_actor36C_init(Struct_lagoon_bits_arg0 *arg0) {
    arg0->unk28 = _subaddiesect_findSection();
    if (flag_getValue(FLAG_0CF_UNK) != 0) {
        func_80108B04(arg0, 0);
        func_80101FDC(arg0, 3);
        arg0->unk65 = (u8) (arg0->unk65 & 0xFFFE);
    }
}

void collectable_spawnItem(u32, s32, f32 *, u32, ActorMarker *);
s32 collectable_isCollected(s32, s32);
void _subaddiesect_snapToSection();

s32 flag_getAndSetValue(GameFlag, s32);
s32 flag_getMultipleValue(GameFlag, s32);
void flag_setMultipleValue(GameFlag startIndex, s32 set, s32 length);
void actor_setScale(Actor*, f32);
s32 rand_iBounded(s32, s32);

void chlagoonbits_actor36D_init(Actor *actor) {
    s32 sp2C;
    s32 sp28;

    actor->actorData[4] = _subaddiesect_findSection(actor);
    actor_setScale(actor, 0.6f);
    if (!flag_getAndSetValue(FLAG_0D0_RANDOMISER_JINJO_BOX_SET, 1)) {
        flag_setMultipleValue(0xD1, rand_iBounded(0, 4), 2);
    }
    sp2C = flag_getMultipleValue(FLAG_0D1_RANDOMISER_JINJO_BOX_1, 2);
    sp28 = actor->unk74_7 - 0x32;
    if (flag_getValue(FLAG_045_PHYSICAL_JRL_SunkenShipJinjoBoxBroken) || (sp2C != sp28)) {
        if ((sp2C == sp28) && !collectable_isCollected(0x14, 0)) {
            collectable_spawnItem(0x14, 0, actor->position, 3, NULL);
        }
        actor_mark_delete(actor);
        return;
    }
    _subaddiesect_snapToSection(actor, actor->actorData[4], 1);
}

s32 _subaddieDll_offsetBoundsIfNotTargeted(Actor*, s32);

void chlagoonbits_update(Struct_lagoon_bits_arg0 *arg0) {
    if ((((u32) arg0->unk72 >> 0xA) == 2) && (_subaddieDll_offsetBoundsIfNotTargeted(arg0, 0xB) != 0)) {
        chlagoonbits_updatePiece(arg0);
    }
}

void chlagoonbits_updatePiece(Struct_lagoon_bits_arg0 *actor) {
    switch ((u32)(actor->unk6C << 11) >> 20) {
        case 0x366:
            chlagoonbits_breakPiece((Actor *)actor);
            break;
        case 0x367:
        case 0x368:
            chlagoonbits_breakJinjoPiece((u8 *)actor);
            break;
        case 0x369:
            chlagoonbits_breakLowerPiece((Actor *)actor);
            break;
        case 0x36C:
            chlagoonbits_breakLargePiece((Actor *)actor);
            break;
        case 0x36D:
            chlagoonbits_breakJinjoBox((Actor *)actor);
            break;
    }
}

void ml_translateAngleDist(f32 *, f32, f32);

void chlagoonbits_breakPiece(Actor *this) {
    f32 v[3];

    ml_vec3f_copy(v, this->position);
    ml_translateAngleDist(v, *(f32 *)((u8 *)this + 0x48), -100.0f);
    _chexploder_queueAtPosition(this, v, 0xE);
    particleEmitter_spawnFromCommands(this->position, v, 0.8f, 5, D_808007D0_chlagoonbits);
    _subaddieaudioquick_playSound(this, this->position, D_808009B4_chlagoonbits);
    flag_setValueTrue(FLAG_0CE_UNK);
}

void ml_translateAngleDist(f32 *, f32, f32);
void chlagoonbits_breakJinjoPiece(u8 *arg0) {
    s32 sp3C;
    f32 *sp2C;
    f32 *temp_a1;
    f32 sp30;
    if ((((u32)(*(s32 *)(arg0 + 0x6C) << 0xB)) >> 0x14) == 0x368) sp3C = 0xCB; else sp3C = 0xCC;
    temp_a1 = arg0 + 4;
    sp2C = temp_a1;
    ml_vec3f_copy(&sp30, temp_a1);
    ml_translateAngleDist(&sp30, *(f32 *)(arg0 + 0x48), -100.0f);
    _subaddieaudioquick_playSound(arg0, sp2C, D_808009CC_chlagoonbits);
    particleEmitter_spawnFromCommands(sp2C, &sp30, 0.8f, 5, D_808007D0_chlagoonbits);
    _chexploder_queueAtPosition(arg0, &sp30, 0xE);
    flag_setValueTrue(sp3C);
}

void chlagoonbits_breakLowerPiece(Actor *this) {
    f32 v[3];

    ml_vec3f_copy(v, this->position);
    v[1] -= 100.0f;
    _subaddieaudioquick_playSound(this, this->position, D_808009E4_chlagoonbits);
    particleEmitter_spawnFromCommands(this->position, v, 0.8f, 5, D_808009FC_chlagoonbits);
    _chexploder_queueAtPosition(this, v, 0xE);
    flag_setValueTrue(FLAG_0CD_UNK);
}

void chlagoonbits_breakLargePiece(Actor *actor) {
    _chexploder_queueAtPosition(actor, actor->position, 7);
    _subaddieaudioquick_playSound(actor, actor->position, D_80800A64_chlagoonbits);
    particleEmitter_spawnFromCommands(actor->position, actor->position, 2.0f, 6, D_80800A30_chlagoonbits);
    func_80108B04(actor, 0);
    func_80101FDC(actor, 3);
    actor->unk64_16 = FALSE;
    flag_setValueTrue(FLAG_0CF_UNK);
}

void chlagoonbits_breakJinjoBox(Actor *this) {
    f32 *pos = this->position;

    collectable_spawnItem(0x14, 0, pos, 1, NULL);
    _chexploder_queueAtPosition(this, pos, 7);
    particleEmitter_spawnFromCommands(pos, pos, 0.8f, 5, D_808007D0_chlagoonbits);
    flag_setValueTrue(FLAG_045_PHYSICAL_JRL_SunkenShipJinjoBoxBroken);
    actor_mark_delete(this);
}

void chlagoonbits_spawnPieces(Struct_lagoon_bits_arg0 *arg0, s32 arg1) {
    if (((u32) arg0->unk72 >> 0xA) == 3) {
        actor_mark_delete();
    }
    if (arg1 == 0) {
        actor_setScale(actor_spawnWithYaw_f32(0x156, D_80800A88_chlagoonbits, 0), 0.9f);
        actor_setScale(actor_spawnWithYaw_f32(0x157, D_80800A7C_chlagoonbits, 0), 0.9f);
    }
}

void chlagoonbits_updatePieceState();
void _chexploder_setVelocityRange(Actor *, f32, f32);
void _chexploder_setVerticalVelocityRange(Actor *, f32, f32);
void _chexploder_setScaledCollisionRadius(Actor *, s32);

s32 chlagoonbits_eventHandler(Actor *this, ActorEventId event, s32 arg2) {
    Actor *other;

    switch (event) {
        case 0x40:
            chlagoonbits_updatePieceState(this, *(s32 *)&arg2);
            break;
        case 0x3D:
            chlagoonbits_spawnPieces(this, *(s32 *)&arg2);
            break;
        case 0x90:
            other = actorList_getFromMarker(event_getPointerArg());
            switch (*(s32 *)&arg2) {
                case 0x761:
                    _chexploder_setVelocityRange(other, 500.0f, 600.0f);
                    _chexploder_setVerticalVelocityRange(other, -500.0f, -400.0f);
                    break;
                case 0x786:
                    _chexploder_setScaledCollisionRadius(other, 0x32);
                    break;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chlagoonbits_updatePieceState(Struct_lagoon_bits_arg0 *arg0) {
    if (((u32) (arg0->unk6C << 0xB) >> 0x14) == 0x369) {
        if (_subaddieDll_isPlayerTargetingActor() != 0) {
            func_80103110(arg0, 1);
            func_80101FDC(arg0, 2);
            return;
        }
        chlagoonbits_updatePiece(arg0);
        return;
    }
    chlagoonbits_updatePiece(arg0);
}
