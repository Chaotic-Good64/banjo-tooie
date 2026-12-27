#include "nc/pod.h"

UNKPODSTRUCT* ncpod_entrypoint_2(s16);
void ncpod_entrypoint_12(UNKPODSTRUCT*, s32);
void ncpod_setLetterbox(UNKPODSTRUCT*, s32, s32);
s32 ncpod_entrypoint_17(s32, s32);
void ncpod_entrypoint_19(UNKPODSTRUCT*, s32);



                 /* extern */
    /* extern */


void func_80800000_ncpod(UNKPODSTRUCT* arg0)
{
    if (arg0->unk42 == 0)
    {
        arg0->unk42 = 1U;
        character_setControlState(arg0->unk38, 2);
    }
}

void ncpod_resetPlayerControl(UNKPODSTRUCT* arg0)
{
    if (arg0->unk42 != 0) {
        arg0->unk42 = 0U;
        character_setControlState(arg0->unk38, 0);
    }
}

void ncpod_startTransitionCutscene(UNKPODSTRUCT* arg0)
{
    if (!(arg0->unk10 & 0x800))
    {
        arg0->unk43 = 1;
        _glcutDll_startCutscene(map_getCurrent(), 0x79U);
    }
}

void ncpod_finishMapTransition(UNKPODSTRUCT* arg0)
{
    if (arg0->unk43 != 0) {
        _glcutDll_finishMapTransition();
        arg0->unk43 = 0U;
    }
}

s32 ncpod_entrypoint_0(s32 arg0)
{
    s16 sp2E;
    s32 sp28;
    s32 sp24;
    UNKPODSTRUCT* temp_s0;

    sp2E = heap_allocHandle(0, 0x4C);
    temp_s0 = ncpod_entrypoint_2(sp2E);
    sp24 = gcbound_getViewport(arg0);
    temp_s0->unk0 = 0;
    temp_s0->unk2 = 0;
    temp_s0->unk4 = 0;
    temp_s0->unk8 = 0;
    temp_s0->unkC = -1;
    ml_vec3f_clear(temp_s0->unk18);
    ml_vec3f_clear(temp_s0->unk24);
    temp_s0->unk34 = 1.0f;
    temp_s0->unk30 = 40.0f;
    temp_s0->unk14 = video_getFrameInterval();
    temp_s0->unk3E = 0;
    temp_s0->unk42 = 0;
    temp_s0->unk40 = 0;
    temp_s0->unk43 = 0;
    temp_s0->unk3C = 0;
    temp_s0->unk38 = arg0;
    temp_s0->unk10 = 0;
    temp_s0->unk41 = 0;
    temp_s0->unk44 = camera_getZoom(sp24);
    temp_s0->unk48 = camera_getZoomScale(sp24);
    return sp2E;
}

void ncpod_entrypoint_1(s16 arg0)
{
    s32 var_a2;
    s32 sp20;
    UNKPODSTRUCT* temp_v0;
    f32 var_f0;
    f32 var_f0_2;

    temp_v0 = ncpod_entrypoint_2(arg0);
    sp20 = gcbound_getViewport(temp_v0->unk38);
    ncpod_entrypoint_12(temp_v0, 0);
    if (temp_v0->unk3E != 0)
    {

        if (temp_v0->unk10 & 0x4000)
        {
            var_a2 = 0;
        }
        else
        {
            var_a2 = 1;
        }
        ncpod_setLetterbox(temp_v0, 0, var_a2);
    }
    if (!(temp_v0->unk10 & 0x8000))
    {
        if (temp_v0->unk10 & 0x80000)
        {
            var_f0 = 40.0f;
        }
        else
        {
            var_f0 = temp_v0->unk44;
        }
        camera_setZoom(sp20, var_f0);
        if (temp_v0->unk10 & 0x80000)
        {
            var_f0_2 = 1.0f;
        }
        else
        {
            var_f0_2 = temp_v0->unk48;
        }
        camera_setZoomScale(sp20, var_f0_2);
    }
    video_setFrameInterval(temp_v0->unk14);
    ncpod_finishMapTransition(temp_v0);
    heap_freeHandle(arg0);
}

UNKPODSTRUCT* ncpod_entrypoint_2(s16 arg0) {
    return heap_getHandlePointer(arg0);
}

void ncpod_entrypoint_3(UNKPODSTRUCT* arg0, s32 arg1) {
    arg0->unk3C = arg1;
}

s32 ncpod_entrypoint_4(UNKPODSTRUCT* arg0) {
    return arg0->unk38;
}

int func_808002E8_ncpod(ActorMarker* arg0, s32 arg1) {
    int ret;
    if (arg1 == -1) {
        ret = 0;
    }
    else {
        ret = (arg1 == arg0->unk12_1);
    }
    return ret;
}

s32 ncpod_sendDefaultEvent(s32 arg0, UNKPODSTRUCT* arg1, s32 arg2, s32 arg3, s32 arg4)
{
    u32 sp1C;

    switch (arg1->unk3C)
    {
        case 1:
            sp1C = _ncpoducam_getFlags(_ncpoducam_getById(arg1->unk2));
            if (arg2 == 0xB)
            {
                if (sp1C & 0x100)
                {
                    _glcutDll_finishMapTransition();
                }
                if (!(sp1C & 0x20))
                {
                    return ncpod_entrypoint_17(arg0, 0);
                }
                return 3;
            }
            break;
        case 6:
            return _gcdialogcamera_updateEndEvent(arg2, arg3, arg4);
        case 0:
        case 11:
        default:
            break;
    }
    return -1;
}

s32 ncpod_entrypoint_5(s32 arg0, UNKPODSTRUCT* arg1, ActorEventId arg2, s32 arg3, void* arg4)
{
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v0;

    if (func_808002E8_ncpod(arg1->unk8, arg1->unkC) != 0)
    {
        if (arg1->unk8->unk18_16)
        {
            event_setPointerArg(arg4);
            temp_v0 = event_sendToActorByMarker(arg1->unk8, arg2, arg3);
            switch (temp_v0)
            {
                case 4:
                    return 4;
                case 5:
                    return temp_v0;
                default:
                    temp_v0_2 = ncpod_sendDefaultEvent(arg0, arg1, arg2, arg3, (s32)arg4);
                    if (temp_v0_2 == 4)
                    {
                        return 4;
                    }
                    return temp_v0_2;
            }
        }
        var_v0 = -1;
    }
    else
    {
        var_v0 = ncpod_sendDefaultEvent(arg0, arg1, arg2, arg3, (s32)arg4);
        return var_v0;
    }
    return var_v0;
}

s32 ncpod_sendEvent(s32 arg0, UNKPODSTRUCT* arg1, ActorEventId arg2, s32 arg3, void* arg4)
{
    if ((func_808002E8_ncpod(arg1->unk8, arg1->unkC) != 0) && (arg1->unk8->unk18_16))
    {
        event_setPointerArg(arg4);
        return event_sendToActorByMarker(arg1->unk8, arg2, arg3);
    }
    return -1;
}

void ncpod_setMarker(UNKPODSTRUCT* arg0, ActorMarker* arg1)
{
    arg0->unk8 = arg1;
    arg0->unkC = arg1->unk12_1;
}

void ncpod_entrypoint_8(UNKPODSTRUCT* arg0, f32* arg1, f32* arg2)
{
    ml_vec3f_copy(arg0->unk18, arg1);
    ml_vec3f_copy(arg0->unk24, arg2);
    arg0->unk40 = 1;
}

void ncpod_entrypoint_9(UNKPODSTRUCT* arg0, f32 arg1) {
    arg0->unk30 = arg1;
}

f32 ncpod_entrypoint_10(UNKPODSTRUCT* arg0) {
    return arg0->unk30;
}

void ncpod_entrypoint_11(UNKPODSTRUCT* arg0, f32 arg1) {
    arg0->unk34 = arg1;
}

void ncpod_entrypoint_12(UNKPODSTRUCT* arg0, s32 arg1)
{

    switch (arg0->unk41)
    {
        case 1:
            _ncpoddialog_free(arg0->unk0);
            arg0->unk0 = 0;
            break;
        case 2:
            _ncpoducam_free(arg0->unk2);
            arg0->unk2 = 0;
            break;
        case 3:
            _ncpodfixpos_free(arg0->unk4);
            arg0->unk4 = 0;
            break;
    }
    arg0->unk41 = arg1;
    switch (arg0->unk41)
    {
        case 1:
            arg0->unk0 = _ncpoddialog_new();
            return;
        case 2:
            arg0->unk2 = _ncpoducam_new();
            return;
        case 3:
            arg0->unk4 = _ncpodfixpos_new();
            return;
    }
}

s32 ncpod_entrypoint_13(UNKPODSTRUCT* arg0) {
    return arg0->unk41;
}

void ncpod_entrypoint_14(s16 arg0, s32 arg1)
{
    s32 var_a0;
    UNKPODSTRUCT* temp_v0;
    s32 sp24;
    temp_v0 = ncpod_entrypoint_2(arg0);
    var_a0 = 2;
    switch (temp_v0->unk41)
    {
    case 0:
        break;
    case 1:
        var_a0 = _ncpoddialog_updateByHandle(temp_v0->unk0, arg1);
        break;
    case 2:
        var_a0 = _ncpoducam_update(temp_v0->unk2, arg1);
        break;
    case 3:
        var_a0 = _ncpodfixpos_updateCamera(temp_v0->unk4, arg1);
        break;
    }
    if ((var_a0 != 4) && (temp_v0->unk40 != 0))
    {
        sp24 = gcbound_getViewport(temp_v0->unk38);
        camera_setPositionRotation(arg1, temp_v0->unk18, temp_v0->unk24);
        camera_setZoom(sp24, temp_v0->unk30);
        if (temp_v0->unk30 == 40.0f)
        {
            if (temp_v0->unk34 != 1.0f)
            {
                camera_setZoomScale(sp24, temp_v0->unk34);
                return;
            }
        }
        camera_setZoomScale(sp24, 1.0f);
    }
}

void func_808007D8_ncpod(UNKPODSTRUCT* arg0, s32 arg1)
{
    s32 var_a0;
    s32 var_a2;
    s32 var_a2_2;

    if (arg1 & 0x10)
    {
        func_80800000_ncpod(arg0);
    }
    else
    {
        ncpod_resetPlayerControl(arg0);
    }
    if (arg1 & 0x60000)
    {
        if (arg1 & 0x40000)
        {
            var_a0 = 4;
        }
        else if (arg1 & 0x20000)
        {
            var_a0 = 3;
        }
        else
        {
            var_a0 = arg0->unk14;
        }
        video_setFrameInterval(var_a0);
    }
    if (arg1 & 4)
    {
        if (arg1 & 0x4000)
        {
            var_a2 = 0;
        }
        else
        {
            var_a2 = 1;
        }
        ncpod_setLetterbox(arg0, 0, var_a2);
        return;
    }
    if (arg1 & 0x2000)
    {
        var_a2_2 = 0;
    }
    else
    {
        var_a2_2 = 1;
    }
    ncpod_setLetterbox(arg0, 1, var_a2_2);
}

void ncpod_setLetterbox(UNKPODSTRUCT *arg0, s32 arg1, s32 arg2) {
    if (arg1 == arg0->unk3E) {
        return;
    }
    if (arg1 != 0) {
        camera_startLetterbox(gcbound_getViewport(arg0->unk38), arg2 ? 2 : 0);
    } else {
        camera_stopLetterbox(gcbound_getViewport(arg0->unk38), arg2 ? 2 : 0);
    }
    arg0->unk3E = arg1;
}

s32 ncpod_entrypoint_16(s32 arg0, ActorMarker* arg1, s32 arg2, s32 arg3)
{
    UNKPODSTRUCT* sp1C;

    if (camera_getMode(arg0) == 8)
    {
        return 0;
    }
    camera_setMode(arg0, 8);
    sp1C = camera_getPod(arg0);
    ncpod_entrypoint_3(sp1C, arg2);
    if (arg1 != NULL)
    {
        ncpod_setMarker(sp1C, arg1);
    }
    ncpod_entrypoint_19(sp1C, arg3);
    ncpod_startTransitionCutscene(sp1C);
    return 1;
}

s32 ncpod_entrypoint_17(s32 arg0, s32 arg1)
{
    UNKPODSTRUCT* temp_v0;
    s32 sp20;
    s32 var_s0;

    temp_v0 = camera_getPod(arg0);
    sp20 = gcbound_getViewport(temp_v0->unk38);
    ncpod_entrypoint_12(temp_v0, 0);
    if (arg1 == 0)
    {
        if (!(temp_v0->unk10 & 0x8000))
        {
            ncpod_setLetterbox(temp_v0, 0, temp_v0->unk10 & 0x4000 ? 0 : 1);
            camera_setZoom(sp20, temp_v0->unk10 & 0x80000 ? 40.0f : temp_v0->unk44);
            camera_setZoomScale(sp20, temp_v0->unk10 & 0x80000 ? 1.0f : temp_v0->unk48);
        }
    }
    if (temp_v0->unk10 & 0x10)
    {
        ncpod_resetPlayerControl(temp_v0);
    }
    ncpod_finishMapTransition(temp_v0);
    if (arg1 != 0)
    {
        temp_v0->unk10 |= 0x8000;
    }
    video_setFrameInterval(temp_v0->unk14);
    if (temp_v0->unk10 & 0x200)
    {
        var_s0 = 0x200;
    }
    else
    {
        if (temp_v0->unk10 & 0x10000)
        {
            var_s0 = 0x10000;
        }
        else
        {
            var_s0 = 0;
        }
    }
    camera_setMode(arg0, 2);
    if (var_s0 == 0x200)
    {
        bacamera_resetToCurrentView(camera_getPlayerCamera(arg0));
    }
    else if (var_s0 == 0x10000)
    {
        bacamera_resetBehindCharacter(camera_getPlayerCamera(arg0));
    }
    if (arg1 == 0)
    {
        func_8010FD88(arg0);
    }
    return 4;
}

s32 ncpod_entrypoint_18(s32 arg0) {
    UNKPODSTRUCT* temp_v0;

    temp_v0 = camera_getPod(arg0);
    if (temp_v0 == NULL) {
        return -1;
    }
    return temp_v0->unk3C;
}
void ncpod_entrypoint_19(UNKPODSTRUCT* arg0, s32 arg1) {
    func_808007D8_ncpod(arg0, arg1);
    arg0->unk10 = arg1;
}

s32 ncpod_entrypoint_20(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    UNKPODSTRUCT* sp1C;
    s32 sp18;

    sp1C = camera_getPod(arg0);
    ncpod_entrypoint_12(sp1C, 2);
    sp18 = _ncpoducam_getById(sp1C->unk2);
    _ncpoducam_setFlags(sp18, arg3);
    ncpod_entrypoint_19(sp1C, arg3);
    if (arg1 != 0) {
        _ncpoducam_setMarker(sp18, arg1);
    }
    _ncpoducam_startAtNode(sp18, arg0, arg2);
    func_8010FD88(arg0);
    return 4;
}
void ncpod_setDialogState(s32 arg0, s32 arg1, s32 arg2) {
    _ncpoddialog_setState(_ncpoddialog_getFromHandle(((UNKPODSTRUCT*)camera_getPod(arg0))->unk0), arg0, arg1, arg2);
}

void ncpod_entrypoint_22(UNKPODSTRUCT* arg0, s32 arg1, s32 arg2) {
    _ncpoddialog_setSubjectBounds(_ncpoddialog_getFromHandle(arg0->unk0), arg1, arg2);
}

void ncpod_entrypoint_23(UNKPODSTRUCT* arg0, s32 arg1, s32 arg2) {
    _ncpoddialog_setSubjectPosition(_ncpoddialog_getFromHandle(arg0->unk0), arg1, arg2);
}

void ncpod_entrypoint_24(UNKPODSTRUCT* arg0, s32 arg1, s32 arg2) {
    _ncpoddialog_setSubjectRotation(_ncpoddialog_getFromHandle(arg0->unk0), arg1, arg2);
}

void ncpod_entrypoint_25(UNKPODSTRUCT* arg0, s32 arg1) {
    _ncpoddialog_setViewSideOverride(_ncpoddialog_getFromHandle(arg0->unk0), arg1);
}

s32 ncpod_entrypoint_26(s32 arg0, ActorMarker* arg1, ActorMarker* arg2, s32 arg3, s32 arg4)
{
    UNKPODSTRUCT* sp1C;
    s32 sp18;

    if (ncpod_entrypoint_16(arg0, NULL, 1, arg4) == 0) {
        return 0;
    }
    sp1C = camera_getPod(arg0);
    ncpod_entrypoint_12(sp1C, 2);
    if (arg2 != NULL) {
        ncpod_setMarker(sp1C, arg2);
    }
    else if (arg1 != NULL) {
        ncpod_setMarker(sp1C, arg1);
    }
    sp18 = _ncpoducam_getById(sp1C->unk2);
    if (arg1 != NULL) {
        _ncpoducam_setMarker(sp18, (s32)arg1);
    }
    _ncpoducam_setFlags(sp18, arg4);
    _ncpoducam_startAtNode(sp18, arg0, arg3);
    func_8010FD88(arg0);
    return 1;
}

s32 ncpod_stopAndResetCamera(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 sp18;

    camera_getPod(arg0);
    sp18 = ncpod_entrypoint_17(arg0, arg1);
    camera_setMode(arg0, 2);
    return sp18;
}

s32 ncpod_entrypoint_28(s32 arg0, s32 arg1) {
    return _ncpoducam_isWithinTimeRange(_ncpoducam_getById(((UNKPODSTRUCT*)camera_getPod(arg0))->unk2), arg1);
}

s32 ncpod_entrypoint_29(s32 arg0, s32 arg1)
{
    return _ncpoducam_hasPassedTime(_ncpoducam_getById(((UNKPODSTRUCT*)camera_getPod(arg0))->unk2), arg1);
}

f32 ncpod_entrypoint_30(s32 arg0) {
    return _ncpoducam_getTime(_ncpoducam_getById(((UNKPODSTRUCT*)camera_getPod(arg0))->unk2));
}

void ncpod_entrypoint_31(s32 arg0, f32 arg1[3]) {
    _ncpoducam_setTarget(_ncpoducam_getById(((UNKPODSTRUCT*)camera_getPod(arg0))->unk2), arg1);
}
s32 ncpod_entrypoint_32(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    UNKPODSTRUCT* sp1C;
    s32 sp18;

    sp1C = camera_getPod(arg0);
    ncpod_entrypoint_12(sp1C, 3);
    sp18 = _ncpodfixpos_getPointer(sp1C->unk4);
    _ncpodfixpos_setFlags(sp18, arg3);
    if (arg1 != 0) {
        _ncpodfixpos_setTarget(sp18, arg1);
    }
    _ncpodfixpos_setActor(sp18, arg0, arg2);
    return 4;
}

s32 ncpod_entrypoint_33(s32 arg0, ActorMarker* arg1, ActorMarker* arg2, s32 arg3, s32 arg4)
{
    UNKPODSTRUCT* sp1C;
    s32 sp18;

    if (ncpod_entrypoint_16(arg0, NULL, 0xB, arg4) == 0)
    {
        return 0;
    }
    sp1C = camera_getPod(arg0);
    ncpod_entrypoint_12(sp1C, 3);
    if (arg2 != NULL)
    {
        ncpod_setMarker(sp1C, arg2);
    }
    else if (arg1 != NULL)
    {
        ncpod_setMarker(sp1C, arg1);
    }
    sp18 = _ncpodfixpos_getPointer((s32)sp1C->unk4);
    _ncpodfixpos_setFlags(sp18, arg4);
    if (arg1 != NULL)
    {
        _ncpodfixpos_setTarget(sp18, (s32)arg1);
    }
    _ncpodfixpos_setActor(sp18, arg0, arg3);
    func_8010FD88(arg0);
    return 1;
}
