#ifndef __CORE2_1EC9740_H__
#define __CORE2_1EC9740_H__

#include "common.h"
#include "core2/1EC8070.h"

void ml_getClosestPointOnTriangleEdges(f32*, f32[3][3], f32*);
void ml_vec3f_interpolate(f32*, f32*, f32*, f32);
int ml_vec3f_within_bounds(f32*, f32*, f32*);
int position_isWithinRangeOf(f32*, f32, f32[3]);
int ml_vec3f_within_horizontal_distance(f32*, f32, f32*);
int ml_isPointInCylinder(f32*, f32, f32, f32, f32*);
void ml_getClosestPointOnLine(f32*, f32*, f32*, f32*);
void ml_projectPointOntoPlane(f32*, f32*, f32*, f32*);

#endif 
