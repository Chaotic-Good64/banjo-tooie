#include "ch/temple/bossdoor.h"

extern ActorData D_808001C0_chtemplebossdoor;
ActorData* chtemplebossdoor_getActorData()
{
    return &D_808001C0_chtemplebossdoor;
}
#include "ch/doormake.h"

void chtemplebossdoor_init(Actor *actor) {
    s32 sp2C;
    s32 sp28;

    sp28 = 0;
    switch (actor->unk74_7 - 0x32) {
        case 0:
            sp2C = 10;
            break;
        case 1:
            sp2C = 20;
            sp28 = 2;
            break;
    }
    if (collectable_getCollected(5) < sp2C) {
        if (_chdoormake_openToOffset(actor, 0.0f, 90.0f, 190.0f, 0x40, -1)) {
            _chdoormake_setMotionSpeed(actor, 1.5f);
            _chdoormake_setPreset(actor, 5);
            _chdoormake_entrypoint_9(actor, 0, sp28, 0x30);
        }
    } else {
        actorMarker_mark_delete(actor->marker);
    }
}

typedef struct {
    u8 pad0[0x76];
    u16 unk76_7 : 9;
    u16 pad76_0 : 7;
} Struct_chtemplebossdoor_eh;

s32 _chdoor_eventHandler(Actor *, s32, s32);

s32 chtemplebossdoor_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    s32 v;

    switch (arg1) {
        case 7:
            v = ((Struct_chtemplebossdoor_eh *)this)->unk76_7 - 0x32;
            if (arg2 != v) {
                return 0;
            }
            _subaddiedialog_show(this->marker, v ? 0xF3B : 0xF3A, 0x106, this->position, 0xB2);
            break;
        case 0x2E:
            actor_scheduleEventToMarker(this, 0);
            return 1;
        case 0x59:
            _capod_entrypoint_14();
            actorMarker_mark_delete(this->marker);
            return 1;
    }
    return _chdoor_eventHandler(this, arg1, arg2);
}
