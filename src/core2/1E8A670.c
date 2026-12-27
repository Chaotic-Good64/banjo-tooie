#define MERGE_OWN_defrag
#include "core2/1E8A670.h"
void defrag(void);


// Header followed (at 0x18) by 0x10-byte entries.
typedef struct {
    u8 pad0[0x14];
    u32 unk14 : 16;
    u32 unk16_1 : 15; // entry count
    u32 unk16_0 : 1;
} Struct_1E8A670;

typedef struct {
    s16 minCoord[3];
    s16 maxCoord[3];
} VtxListBounds;

typedef struct { u8 pad0[0x16]; u16 count; } Struct_1E8A670_Header;
typedef struct { u8 pad0[0xC]; u8 color[4]; } VtxColorEntry;


void func_80019AA0(MtxF *, void *);
void *animMtxList_getBoneMtx(s32, s32);
void mlMtx_apply_vec3f(f32 arg0[3], f32 arg1[3]);

extern MtxF D_80127EA0;

typedef struct {
    s16 min[3];
    s16 max[3];
    s16 position[3];
    u8 rotation[3]; // half degrees
    u8 id;
    s8 bone;
    u8 pad17[1];
} HitboxCuboid_1E8A670;

typedef struct {
    s16 radius;
    s16 height;
    s16 position[3];
    u8 rotation[3]; // half degrees
    u8 id;
    s8 bone;
    u8 padF[1];
} HitboxCylinder_1E8A670;

typedef struct {
    s16 radius;
    s16 position[3];
    u8 id;
    s8 bone;
    u8 padA[2];
} HitboxSphere_1E8A670;

// Followed by the cuboids, the cylinders and the spheres.
typedef struct {
    s16 cuboidCount;
    s16 cylinderCount;
    s16 sphereCount;
    s16 pad6;
} HitboxList_1E8A670;

extern s16 D_80127EE0; // index of the last sphere that was hit

void mlMtx_apply_xyz(f32 dst[3], f32 x, f32 y, f32 z);
void mlMtx_applyInverseTransform(f32 position[3], f32 rotation[3], f32 scale, f32 arg3[3]);
void mlMtx_setTransform(f32 position[3], f32 rotation[3]);
void mlMtx_setInverseTransform(f32 position[3], f32 rotation[3]);
void mlMtx_rotateRPYAroundPoint(f32 position[3], f32 rotation[3]);
void mlMtx_inverseRotateRPYAroundPoint(f32 position[3], f32 rotation[3]);
void mlMtx_apply_vec3f_restricted(f32 arg0[3], f32 arg1[3]);

s32 vtxList_getSphere(HitboxList_1E8A670 *arg0, s32 arg1, f32 arg2[3], f32 arg3[3], f32 arg4, f32 arg5[3], s32 arg6, f32 arg7[3], f32 *arg8) {
    u8 *p;
    HitboxSphere_1E8A670 *e;
    HitboxSphere_1E8A670 *end;
    s32 pad;
    f32 sp24[3];

    p = arg0->cuboidCount * 0x18 + (u8 *)(arg0 + 1);
    e = (HitboxSphere_1E8A670 *)(p + arg0->cylinderCount * 0x10);
    end = e + arg0->sphereCount;
    for (; e < end; e++) {
        if (arg1 == e->id) {
            break;
        }
    }
    if (e == end) {
        return 0;
    }
    ml_vec3s_to_vec3f(arg7, e->position);
    ml_vec3f_assign_value(sp24, arg7[0], arg7[1] + e->radius, arg7[2]);
    func_80019CD4();
    mlMtx_applyTransform(arg2, arg3, arg4, arg5);
    mlMtxGet(&D_80127EA0);
    func_80019AA0(&D_80127EA0, animMtxList_getBoneMtx(arg6, e->bone));
    mlMtx_apply_vec3f(arg7, arg7);
    mlMtx_apply_vec3f(sp24, sp24);
    if (arg8 != NULL) {
        *arg8 = ml_vec3f_distance(arg7, sp24);
    }
    return 1;
}

s32 vtxList_checkCuboidHit(HitboxList_1E8A670 *list, f32 position[3], f32 rotation[3], f32 scale, f32 arg4[3], f32 point[3], f32 radius, s32 mask) {
    f32 localRadius;
    f32 boxPosition[3];
    f32 min[3];
    f32 max[3];
    f32 boxRotation[3];
    HitboxCuboid_1E8A670 *end;
    HitboxCuboid_1E8A670 *box;
    f32 local[3];
    s32 i;
    s32 bit;

    box = (HitboxCuboid_1E8A670 *)(list + 1);
    end = box + list->cuboidCount;
    for (; box < end; box++) {
        bit = box->id - 1;
        if ((1 << bit) & mask) {
            continue;
        }

        localRadius = radius / scale;
        ml_vec3s_to_vec3f(boxPosition, box->position);
        ml_vec3s_to_vec3f(min, box->min);
        ml_vec3s_to_vec3f(max, box->max);
        boxRotation[0] = box->rotation[0];
        boxRotation[1] = box->rotation[1];
        boxRotation[2] = box->rotation[2];
        ml_vec3f_apply_scale(boxRotation, 2.0f);
        func_80019CD4();
        mlMtx_inverseRotateRPYAroundPoint(boxPosition, boxRotation);
        mlMtx_applyInverseTransform(position, rotation, scale, arg4);
        mlMtx_apply_vec3f_restricted(local, point);
        for (i = 0; i < 3; i++) {
            if (local[i] + localRadius <= min[i] || max[i] <= local[i] - localRadius) {
                break;
            }
        }
        if (i == 3) {
            return box->id;
        }
    }
    return 0;
}

s32 vtxList_checkCylinderHit(HitboxList_1E8A670 *list, f32 position[3], f32 rotation[3], f32 scale, f32 arg4[3], f32 point[3], f32 radius, s32 mask) {
    HitboxCylinder_1E8A670 *cylinder;
    f32 cylinderPosition[3];
    f32 cylinderRotation[3];
    HitboxCuboid_1E8A670 *cuboids;
    HitboxCylinder_1E8A670 *end;
    f32 localRadius;
    s32 pad;
    f32 local[3];
    f32 height;
    f32 cylinderRadius;
    s32 bit;

    cuboids = (HitboxCuboid_1E8A670 *)(list + 1);
    cylinder = (HitboxCylinder_1E8A670 *)(cuboids + list->cuboidCount);
    end = cylinder + list->cylinderCount;
    for (; cylinder < end; cylinder++) {
        bit = cylinder->id - 1;
        if ((1 << bit) & mask) {
            continue;
        }

        localRadius = radius / scale;
        ml_vec3s_to_vec3f(cylinderPosition, cylinder->position);
        cylinderRotation[0] = cylinder->rotation[0] * 2;
        cylinderRotation[1] = cylinder->rotation[1] * 2;
        cylinderRotation[2] = cylinder->rotation[2] * 2;
        cylinderRadius = cylinder->radius;
        height = cylinder->height;
        func_80019CD4();
        mlMtx_setInverseTransform(cylinderPosition, cylinderRotation);
        mlMtx_applyInverseTransform(position, rotation, scale, arg4);
        mlMtx_apply_vec3f_restricted(local, point);
        if (!(height * 0.5f <= local[2] - localRadius) && !(local[2] + localRadius <= -(height * 0.5f)) &&
            !((localRadius + cylinderRadius) * (localRadius + cylinderRadius) <= local[0] * local[0] + local[1] * local[1])) {
            return cylinder->id;
        }
        if (1) {}
    }
    return 0;
}

s32 vtxList_checkSphereHit(HitboxList_1E8A670 *list, f32 position[3], f32 rotation[3], f32 scale, f32 arg4[3], f32 point[3], f32 radius, s32 mask) {
    HitboxCuboid_1E8A670 *cuboids;
    HitboxCylinder_1E8A670 *cylinders;
    f32 local[3];
    f32 sphereRadius;
    f32 spherePosition[3];
    HitboxSphere_1E8A670 *end;
    HitboxSphere_1E8A670 *sphere;
    f32 localRadius;
    f32 diff[3];
    s32 bit;

    func_80019CD4();
    mlMtx_applyInverseTransform(position, rotation, scale, arg4);
    mlMtx_apply_vec3f_restricted(local, point);
    cuboids = (HitboxCuboid_1E8A670 *)(list + 1);
    cylinders = (HitboxCylinder_1E8A670 *)(cuboids + list->cuboidCount);
    sphere = (HitboxSphere_1E8A670 *)(cylinders + list->cylinderCount);
    end = sphere + list->sphereCount;
    for (; sphere < end; sphere++) {
        bit = sphere->id - 1;
        if ((1 << bit) & mask) {
            continue;
        }

        localRadius = radius / scale;
        spherePosition[0] = sphere->position[0];
        spherePosition[1] = sphere->position[1];
        spherePosition[2] = sphere->position[2];
        sphereRadius = sphere->radius;
        diff[0] = spherePosition[0] - local[0];
        diff[1] = spherePosition[1] - local[1];
        diff[2] = spherePosition[2] - local[2];
        if (!(sqrtf(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]) >= localRadius + sphereRadius)) {
            D_80127EE0 = sphere - (HitboxSphere_1E8A670 *)(cylinders + list->cylinderCount);
            return sphere->id;
        }
    }
    return 0;
}

s32 vtxList_checkBoneCuboidHit(HitboxList_1E8A670 *list, f32 position[3], f32 rotation[3], f32 scale, f32 arg4[3], void *bones, f32 point[3], f32 radius, s32 mask) {
    f32 boxPosition[3];
    f32 min[3];
    f32 max[3];
    f32 boxRotation[3];
    HitboxCuboid_1E8A670 *end;
    HitboxCuboid_1E8A670 *box;
    f32 axis[3];
    f32 corner[3];
    f32 fromCorner[3];
    f32 cornerZ[3];
    f32 fromCornerZ[3];
    f32 cornerX[3];
    f32 fromCornerX[3];
    f32 cornerY[3];
    f32 fromCornerY[3];
    s32 bit;

    box = (HitboxCuboid_1E8A670 *)(list + 1);
    end = box + list->cuboidCount;
    for (; box < end; box++) {
        bit = box->id - 1;
        if ((1 << bit) & mask) {
            continue;
        }

        ml_vec3s_to_vec3f(boxPosition, box->position);
        ml_vec3s_to_vec3f(min, box->min);
        ml_vec3s_to_vec3f(max, box->max);
        boxRotation[0] = box->rotation[0];
        boxRotation[1] = box->rotation[1];
        boxRotation[2] = box->rotation[2];
        ml_vec3f_apply_scale(boxRotation, 2.0f);
        func_80019AA0(&D_80127EA0, animMtxList_getBoneMtx(bones, box->bone));
        mlMtx_rotateRPYAroundPoint(boxPosition, boxRotation);
        mlMtx_apply_xyz(corner, min[0], min[1], min[2]);
        mlMtx_apply_xyz(cornerZ, min[0], min[1], max[2]);
        ml_getdiff_vec3f(axis, corner, cornerZ);
        ml_vec3f_normalizeMagnitude(axis);
        ml_getdiff_vec3f(fromCorner, point, corner);
        if (!(radius <= fromCorner[0] * axis[0] + fromCorner[1] * axis[1] + fromCorner[2] * axis[2])) {
            if (1) {}
            ml_getdiff_vec3f(fromCornerZ, point, cornerZ);
            if (!(radius <= -(fromCornerZ[0] * axis[0] + fromCornerZ[1] * axis[1] + fromCornerZ[2] * axis[2]))) {
                if (1) {}
                mlMtx_apply_xyz(cornerX, max[0], min[1], min[2]);
                ml_getdiff_vec3f(axis, corner, cornerX);
                ml_vec3f_normalizeMagnitude(axis);
                if (!(radius <= fromCorner[0] * axis[0] + fromCorner[1] * axis[1] + fromCorner[2] * axis[2])) {
                    if (1) {}
                    fromCornerX[0] = point[0] - cornerX[0];
                    fromCornerX[1] = point[1] - cornerX[1];
                    fromCornerX[2] = point[2] - cornerX[2];
                    if (!(radius <= -(fromCornerX[0] * axis[0] + fromCornerX[1] * axis[1] + fromCornerX[2] * axis[2]))) {
                        mlMtx_apply_xyz(cornerY, min[0], max[1], min[2]);
                        axis[0] = corner[0] - cornerY[0];
                        axis[1] = corner[1] - cornerY[1];
                        axis[2] = corner[2] - cornerY[2];
                        ml_vec3f_normalizeMagnitude(axis);
                        if (!(radius <= fromCorner[0] * axis[0] + fromCorner[1] * axis[1] + fromCorner[2] * axis[2])) {
                            if (1) {}
                            fromCornerY[0] = point[0] - cornerY[0];
                            fromCornerY[1] = point[1] - cornerY[1];
                            fromCornerY[2] = point[2] - cornerY[2];
                            if (!(radius <= -(fromCornerY[0] * axis[0] + fromCornerY[1] * axis[1] + fromCornerY[2] * axis[2]))) {
                                return box->id;
                            }
                        }
                    }
                }
            }
        }
        mlMtxPop();
    }
    return 0;
}

s32 vtxList_checkBoneCylinderHit(HitboxList_1E8A670 *list, f32 position[3], f32 rotation[3], f32 scale, f32 arg4[3], void *bones, f32 point[3], f32 radius, s32 mask) {
    HitboxCuboid_1E8A670 *cuboids;
    f32 cylinderPosition[3];
    f32 cylinderRotation[3];
    HitboxCylinder_1E8A670 *end;
    HitboxCylinder_1E8A670 *cylinder;
    f32 bottom[3];
    f32 top[3];
    f32 axis[3];
    f32 diff[3];
    f32 rim[3];
    f32 distance;
    s32 bit;

    cuboids = (HitboxCuboid_1E8A670 *)(list + 1);
    cylinder = (HitboxCylinder_1E8A670 *)(cuboids + list->cuboidCount);
    end = cylinder + list->cylinderCount;
    for (; cylinder < end; cylinder++) {
        bit = cylinder->id - 1;
        if ((1 << bit) & mask) {
            continue;
        }

        cylinderPosition[0] = cylinder->position[0];
        cylinderPosition[1] = cylinder->position[1];
        cylinderPosition[2] = cylinder->position[2];
        cylinderRotation[0] = cylinder->rotation[0] * 2;
        cylinderRotation[1] = cylinder->rotation[1] * 2;
        cylinderRotation[2] = cylinder->rotation[2] * 2;
        func_80019AA0(&D_80127EA0, animMtxList_getBoneMtx(bones, cylinder->bone));
        mlMtx_setTransform(cylinderPosition, cylinderRotation);
        mlMtx_apply_xyz(bottom, 0.0f, 0.0f, -cylinder->height / 2.0f);
        mlMtx_apply_xyz(top, 0.0f, 0.0f, cylinder->height / 2.0f);
        mlMtx_apply_xyz(rim, cylinder->radius, 0.0f, -cylinder->height / 2.0f);
        ml_vec3f_subtract(rim, bottom);
        ml_getdiff_vec3f(axis, bottom, top);
        ml_vec3f_normalizeMagnitude(axis);
        ml_getdiff_vec3f(diff, point, bottom);
        distance = axis[0] * diff[0] + axis[1] * diff[1] + axis[2] * diff[2];
        if (!(radius < distance)) {
            if (1) {}
            ml_getdiff_vec3f(diff, point, top);
            if (!(radius < -(axis[0] * diff[0] + axis[1] * diff[1] + axis[2] * diff[2]))) {
                if (1) {}
                diff[0] = point[0] - (bottom[0] + axis[0] * distance);
                diff[1] = point[1] - (bottom[1] + axis[1] * distance);
                diff[2] = point[2] - (bottom[2] + axis[2] * distance);
                distance = sqrtf(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]);
                if (!(distance - radius > sqrtf(rim[0] * rim[0] + rim[1] * rim[1] + rim[2] * rim[2]))) {
                    return cylinder->id;
                }
            }
        }
        mlMtxPop();
    }
    return 0;
}

s32 vtxList_checkBoneSphereHit(HitboxList_1E8A670 *list, f32 position[3], f32 rotation[3], f32 scale, f32 arg4[3], void *bones, f32 point[3], f32 radius, s32 mask) {
    HitboxCuboid_1E8A670 *cuboids;
    HitboxCylinder_1E8A670 *cylinders;
    f32 local[3];
    f32 spherePosition[3];
    f32 edge[3];
    HitboxSphere_1E8A670 *end;
    HitboxSphere_1E8A670 *sphere;
    f32 sphereRadius;
    f32 diff[3];
    f32 radiusSq;
    f32 sphereRadiusSq;
    s32 bit;

    func_80019CD4();
    mlMtx_applyInverseTransform(position, rotation, scale, arg4);
    mlMtx_apply_vec3f_restricted(local, point);
    cuboids = (HitboxCuboid_1E8A670 *)(list + 1);
    cylinders = (HitboxCylinder_1E8A670 *)(cuboids + list->cuboidCount);
    sphere = (HitboxSphere_1E8A670 *)(cylinders + list->cylinderCount);
    end = sphere + list->sphereCount;
    radius /= scale;
    for (; sphere < end; sphere++) {
        bit = sphere->id - 1;
        if ((1 << bit) & mask) {
            continue;
        }

        radiusSq = radius * radius;
        ml_vec3s_to_vec3f(spherePosition, sphere->position);
        ml_vec3f_assign_value(edge, spherePosition[0] + sphere->radius, spherePosition[1], spherePosition[2]);
        mlMtxSet(animMtxList_getBoneMtx(bones, sphere->bone));
        mlMtx_apply_vec3f(spherePosition, spherePosition);
        mlMtx_apply_vec3f(edge, edge);
        diff[0] = edge[0] - spherePosition[0];
        diff[1] = edge[1] - spherePosition[1];
        diff[2] = edge[2] - spherePosition[2];
        sphereRadiusSq = ml_vec3f_magnitude_sq(diff);
        sphereRadius = sqrtf(sphereRadiusSq);
        if (ml_vec3f_distance_sq(spherePosition, local) <= radiusSq + sphereRadiusSq + 2.0f * sphereRadius * radius) {
            D_80127EE0 = sphere - (HitboxSphere_1E8A670 *)(cylinders + list->cylinderCount);
            return sphere->id;
        }
    }
    return 0;
}

s32 vtxList_findHitbox(HitboxList_1E8A670 *list, f32 position[3], f32 rotation[3], f32 scale, f32 arg4[3], void *bones, f32 point[3], f32 radius, f32 normal[3], s32 mask) {
    s32 id;

    if (bones != NULL) {
        func_80019CD4();
        mlMtx_applyTransform(position, rotation, scale, arg4);
        mlMtxGet(&D_80127EA0);
        id = vtxList_checkBoneSphereHit(list, position, rotation, scale, arg4, bones, point, radius, mask);
        if (id == 0) {
            id = vtxList_checkBoneCuboidHit(list, position, rotation, scale, arg4, bones, point, radius, mask);
        }
        if (id == 0) {
            if (1) {}
            id = vtxList_checkBoneCylinderHit(list, position, rotation, scale, arg4, bones, point, radius, mask);
        }
    } else {
        id = vtxList_checkSphereHit(list, position, rotation, scale, arg4, point, radius, mask);
        if (id == 0) {
            id = vtxList_checkCuboidHit(list, position, rotation, scale, arg4, point, radius, mask);
        }
        if (id == 0) {
            id = vtxList_checkCylinderHit(list, position, rotation, scale, arg4, point, radius, mask);
        }
    }
    if (id != 0) {
        ml_vec3f_assign_value(normal, 0.0f, 1.0f, 0.0f);
    }
    return id;
}

s32 vtxList_getVertices(s32 arg0) {
	return arg0 + 0x18;
}

void vtxList_getBounds_s32(VertexStore* arg0, s32* arg1, s32* arg2)
{
	arg1[0] = arg0->unk0;
	arg1[1] = arg0->unk2;
	arg1[2] = arg0->unk4;
	arg2[0] = arg0->unk6;
	arg2[1] = arg0->unk8;
	arg2[2] = arg0->unkA;
}

void vtxList_getBounds_f32(VtxListBounds *this, f32 min[3], f32 max[3]) {
    min[0] = this->minCoord[0];
    min[1] = this->minCoord[1];
    min[2] = this->minCoord[2];

    max[0] = this->maxCoord[0];
    max[1] = this->maxCoord[1];
    max[2] = this->maxCoord[2];
}

s32 vtxList_getMaxExtent(VertexStore* arg0)
{
	s32 sp1C;
	s32 temp;

	sp1C = mlAbsF(arg0->unk0);
	temp = mlAbsF(arg0->unk4);
	if (sp1C < temp)
	{
		sp1C = temp;
	}
	temp = mlAbsF(arg0->unk6);
	if (sp1C < temp)
	{
		sp1C = temp;
	}
	temp = mlAbsF(arg0->unkA);
	if (sp1C < temp)
	{
		sp1C = temp;
	}
	return sp1C;
}

void vtxList_getVertexRange(VertexStore *arg0, Vtx **begin, Vtx **end) {
    *begin = (Vtx *)(arg0 + 1);
    *end = *begin + ((u32)arg0->unk16 >> 1);
}

u32 vtxList_getVertexCount(Struct_1E8A670 *hdr) {
    return hdr->unk16_1;
}

f32 vtxList_getRadius(Struct_1E8A670 *hdr) {
    return hdr->unk14;
}

void vtxList_getBounds(VertexStore* arg0, f32* arg1, f32* arg2)
{
	arg1[0] = arg0->unkC;
	arg1[1] = arg0->unkE;
	arg1[2] = arg0->unk10;
	*arg2 = arg0->unk12;
}

void vtxList_freeBufferMemory(void* arg0) 
{
    heap_free(arg0);
}
void *vtxList_copy(Struct_1E8A670_Header *arg0, s32 arg1) {
    void *sp1C;
    u32 sp18;
    sp18 = ((u32)arg0->count >> 1) * 0x10 + 0x18;
    sp1C = heap_alloc_sided(sp18, arg1 != 0 ? 1 : 2);
    aligned4_memcpy(sp1C, arg0, sp18);
    return sp1C;
}

void vtxList_applyColor(VertexStore *arg0, s32 color[3], VertexStore *arg2) {
    Vtx *begin;
    Vtx *end;
    Vtx *dst;
    Vtx *src;
    s32 i;

    if (color[0] == 0xFF && color[1] == 0xFF && color[2] == 0xFF) {
        return;
    }
    begin = (Vtx *)(arg0 + 1);
    end = begin + ((u32)arg0->unk16 >> 1);
    dst = begin;
    src = (Vtx *)(arg2 + 1);
    for (; dst < end; dst++, src++) {
        for (i = 0; i < 3; i++) {
            dst->v.cn[i] = (src->v.cn[i] * color[i]) >> 8;
        }
    }
    osWritebackDCache(begin, (end - begin) * sizeof(Vtx));
}

void vtxList_setColor(Struct_1E8A670_Header *arg0, s32 *arg1) {
    VtxColorEntry *start = (VtxColorEntry *)((u8 *)arg0 + 0x18);
    VtxColorEntry *end = start + ((u32)arg0->count >> 1);
    VtxColorEntry *dst;
    s32 i;
    s32 size;
    for (dst = start; dst < end; dst++) {
        for (i = 0; i < 3; i++) dst->color[i] = (s8)arg1[i];
    }
    size = ((s32)((u8 *)end - (u8 *)start) >> 4) << 4;
    osWritebackDCache(start, size);
}

void vtxList_applyPalette(s32 arg0, VertexStore *arg1, void *arg2)
{
  s32 pad[2];
  s32 color[3];
  Vtx *begin;
  Vtx *end;
  Vtx *dst;
  Vtx *src;
  s32 i;
  begin = (Vtx *) (((VertexStore *) arg0) + 1);
  end = begin + (((u32) ((VertexStore *) arg0)->unk16) >> 1);
 if (1) { } if (1) { } if (1) { } if (1) { }
  dst = begin;
  src = (Vtx *) (arg1 + 1);
  while (dst < end)
  {
    _dbpalette_getColor(arg2, src->v.flag & 0x1FF, color);
    for (i = 0; i < 3; i++)
    {
      dst->v.cn[i] = (src->v.cn[i] * color[i]) >> 8;
    }

    dst++;
    src++;
  }

  osWritebackDCache(begin, (end - begin) * (sizeof(Vtx)));
}

void func_800B26C8(void) {
    defrag();
}
