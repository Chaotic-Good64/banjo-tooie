#include "common.h"

void _gcdialogcamera_setScaledView(f32 *, f32);
void activePlayer_setControlStateAtPosition(s32, f32 *);
s32 _subaddiedialog_tryStartConfiguredDialog(Actor *, f32 *, void *);

void chfaircoinbox_setState(Actor *, s32);

void func_80090708(s32);

typedef struct {
    s16 flag;
    s16 range;
    s16 textId;
    s16 unk6;
    s32 unk8;
    s16 unkC[8];
} Struct_chfaircoinbox_dialog;

typedef struct { s32 setFlag; s32 checkFlag; } Struct_coinboxFlags;

void chfaircoinbox_update(Actor *actor);
void func_80101870(Actor *, GraphicsBuffers *);
void chfaircoinbox_free(s32 arg0);
void chfaircoinbox_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfaircoinbox_eventHandler(Actor *, ActorEventId, s32);

Struct_coinboxFlags D_80800470_chfaircoinbox[3] = {
    { 0x695, 164 },
    { 0x696, 165 },
    { 0x697, 166 },
};

s16 D_80800488_chfaircoinbox[4] = { 0x9E3, 0x9E4, 0x9E5, 0 };

Struct_chfaircoinbox_dialog D_80800490_chfaircoinbox = {
    0, 300, 0, 0, 0x8000, { 0x10B4, 0x9E1, 0x8C, 0, 6, 0x732, 0, 0 },
};

s32 D_808004AC_chfaircoinbox[3] = { 0x10B5, 0x10B6, 0x10B7 };

f32 D_808004B8_chfaircoinbox[4] = { 40.0f, 50.0f, 40.0f, 0.0f };

ActorData D_808004C8_chfaircoinbox = {
    /*0x0*/ 0x277,
    /*0x2*/ 0x165,
    /*0x4*/ 0x7D3,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfaircoinbox_update,
    /*0x10*/ NULL,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x258,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0,
    /*0x28*/ chfaircoinbox_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfaircoinbox_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x412,
    /*0x40*/ chfaircoinbox_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chfaircoinbox_getItemValue(Actor *actor) {
    return D_80800488_chfaircoinbox[actor->unk74_7 - 0x32];
}

void chfaircoinbox_setCheckFlag(Actor *actor) {
    flag_setValueTrue(D_80800470_chfaircoinbox[actor->unk74_7 - 0x32].checkFlag);
}

s32 chfaircoinbox_getSetFlag(Actor *actor) {
    s32 index = ((u32)*(u16 *)((u8 *)actor + 0x76) >> 7) - 0x32;
    if (flag_getValue(D_80800470_chfaircoinbox[index].checkFlag)) flag_setValueTrue(D_80800470_chfaircoinbox[index].setFlag);
    return D_80800470_chfaircoinbox[index].setFlag;
}

void chfaircoinbox_setState(Actor *self, s32 arg1) {
    s32 index;

    func_80101FDC(self, arg1);
    switch (self->unk70_10) {
        case 2:
            activePlayer_checkInterruptWithMarker(0x46, self->marker);
            break;
        case 3:
            func_800C01A8(100, 0);
            chfaircoinbox_setCheckFlag(self);
            func_80090708(0);
            soundEffect_play(0x10);
            index = self->unk74_7 - 0x32;
            switch (index) {
            case 0:
                event_sendToActorsOfType(0x340, 0xA, 0);
                break;
            case 1:
                event_sendToActorsOfType(0x307, 0xA, 0);
                break;
            }
            break;
    }
}


void chfaircoinbox_free(s32 arg0) 
{
}

void chfaircoinbox_init(s32 arg0) {
    actor_enableMarkerCollision();
    if (flag_getValue(chfaircoinbox_getSetFlag(arg0)) != 0) {
        chfaircoinbox_setState(arg0, 4);
        return;
    }
    chfaircoinbox_setState(arg0, 1);
}

void chfaircoinbox_startDialogue(Actor *);
s32 activePlayer_pushOutOfCylinder(f32 *, f32, f32, f32);

void chfaircoinbox_update(Actor *actor) {
    activePlayer_pushOutOfCylinder(actor->position, 120.0f, 0.0f, 92.0f);
    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue(chfaircoinbox_getSetFlag(actor))) {
                chfaircoinbox_setState(actor, 3);
                break;
            }
            chfaircoinbox_startDialogue(actor);
            break;
        case 2:
        case 3:
        case 4:
            break;
    }
}

void chfaircoinbox_updateDialogue(s32 arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x10B4:
        func_80090708(0);
        return;
    case 0x10B5:
    case 0x10B6:
    case 0x10B7:
        chfaircoinbox_setState(arg0, 2);
        return;
    case 0x10B8:
        chfaircoinbox_setState(arg0, 3);
        /* fallthrough */
    default:
        return;
    }
}

void chfaircoinbox_startDialogue(Actor *this) {
    s32 result;

    D_80800490_chfaircoinbox.textId = D_808004AC_chfaircoinbox[this->unk74_7 - 0x32];
    result = chfaircoinbox_getItemValue(this);
    D_80800490_chfaircoinbox.flag = result;
    if (!flag_getValue((u16)result)) {
        result = _subaddiedialog_tryStartConfiguredDialog(this, this->position, &D_80800490_chfaircoinbox);
        if (result) {
            // the original compares with 0x10B5 but does nothing with it
            if (result != 0x10B5) {
                if (!result && !result && !result) {
                }
            }
            activePlayer_setControlStateAtPosition(1, this->position);
        }
    }
}

s32 chfaircoinbox_getPosition(s32 arg0, f32 *arg1) {
    ml_vec3f_copy(arg1, (f32 *)((u8 *)actorList_getFromMarker(arg0) + 4));
    return 1;
}

volatile unsigned int chfaircoinbox_startRewardDialogue(void)
{
  unsigned short new_var;
  unsigned int new_var2;
  s32 *temp_v0;
  temp_v0 = actorList_getFromMarker();
  new_var = 1;
  if (new_var)
  {
 goto dummy_label_905645; new_var = 4; dummy_label_905645: ; new_var2 = *temp_v0;
    _subaddiedialog_show(new_var2, 0x10B8, 4, temp_v0 + new_var, 0x8C);
  }
}

s32 chfaircoinbox_eventHandler(Actor *this, ActorEventId event, s32 arg2) {
    switch (event) {
        case 0x2E:
            chfaircoinbox_updateDialogue(this, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x52:
            _gcdialogcamera_setScaledView(D_808004B8_chfaircoinbox, this->scale);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chfaircoinbox_getActorData()
{
    return &D_808004C8_chfaircoinbox;
}
