#ifndef __CORE2_EMITTER_H__
#define __CORE2_EMITTER_H__

#include <ultra64.h>

// The particle emitters, see 1E8DFA0.c (update) and 1E93440.c (setup).
typedef struct {
    /* 0x00 */ s16 acceleration[3];
    /* 0x06 */ s16 position[3];
    /* 0x0C */ f32 fade;
    /* 0x10 */ f32 rotation[3];
    /* 0x1C */ f32 age;
    /* 0x20 */ s16 angularVelocity[3];
    /* 0x26 */ s16 velocity[3];
    /* 0x2C */ s16 frame; // 8.8 fixed point, like the other single values below
    /* 0x2E */ s16 framerate;
    /* 0x30 */ s16 size;
    /* 0x32 */ s16 initialSize;
    /* 0x34 */ s16 finalSizeDiff;
    /* 0x36 */ s16 lifetime;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 unk39_7 : 1;
    /* 0x39 */ u8 unk39_0 : 7;
} EmitterParticle;

// The limits of each random value of a new particle come in pairs: minimum, then maximum.
typedef struct {
    u16 unk0; // flags
    u16 unk2; // asset id
    u8 unk4; // which member of velocity is used
    u8 unk5; // shape of the area the particles appear in
    u8 unk6;
    u8 unk7; // 0: spawning, 1: reusing old particles, 2: done
    u8 unk8;
    u8 unk9;
    u8 unkA; // asset type
    u8 unkB;
    s16 unkC[3];
    s16 unk12[3]; // position
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    s16 unk28[3];
    s16 unk2E[3];
    s16 unk34[3];
    s16 unk3A[3];
    s16 unk40[3];
    s16 unk46[3];
    s16 unk4C[3];
    u8 unk52;
    u8 unk53;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60[3];
    f32 unk6C[3];
    f32 unk78;
    f32 unk7C;
    u8 unk80[4]; // color
    s16 unk84;
    s16 unk86;
    s32 unk88;
    EmitterParticle *unk8C; // first particle
    EmitterParticle *unk90; // end of the used particles
    EmitterParticle *unk94; // end of the memory for particles
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    u8 padA6[0xA8 - 0xA6];
    u16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    f32 unkB0;
    f32 unkB4;
    f32 unkB8;
    s32 unkBC;
    void (*unkC0)(); // called when a particle has bounced for the last time
    union {
        struct {
            s16 min[3];
            s16 max[3];
        } cartesian; // unk4 is 0
        struct {
            s16 yawMin;
            s16 yawMax;
            s16 pitchMin;
            s16 pitchMax;
            s16 radiusMin;
            s16 radiusMax;
        } spherical; // unk4 is 1
        struct {
            s16 min;
            s16 max;
            s16 target[3];
        } toPoint; // unk4 is 2
    } velocity;
    f32 unkD0;
} unkStruct800BA198;
typedef unkStruct800BA198 UNKD_80127F10;

#endif // __CORE2_EMITTER_H__
