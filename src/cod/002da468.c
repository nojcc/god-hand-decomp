/* sn-2.95.3-136 matched TU. */
#include "godhand/angle.h"

#define PI_F 3.1415927f
#define ABS_F(x) (0.0f < (x) ? (x) : -(x))

extern float capVu0MagnitudeXZ(const float *from, const float *to);
extern float func_003A1648(float x);

__attribute__((section(".text.Turn_dest_Y")))
void Turn_dest_Y(const float *from, const float *to, float *outYaw, float *outPitch,
                 float curYaw, float curPitch, float maxYaw, float maxPitch)
{
    float dx;
    float dz;
    float dy;
    float dist;
    float ang;
    float d;
    float sign;

    dx = to[0] - from[0];
    dz = to[2] - from[2];
    dy = to[1] - from[1];
    dist = capVu0MagnitudeXZ(from, to);

    if (dz != 0.0f) {
        ang = func_003A1648(dx / dz);
        if (dz < 0.0f) {
            ang -= PI_F;
        }
    } else {
        ang = -1.5707964f;
        if (0.0f < dx) {
            ang = 1.5707964f;
        }
    }
    d = ang - curYaw;
    if (PI_F < d) {
        d -= 2.0f * PI_F;
    }
    if (d < -PI_F) {
        d += 2.0f * PI_F;
    }
    sign = -1.0f;
    if (0.0f < d) {
        sign = 1.0f;
    }
    d = maxYaw < ABS_F(d) ? maxYaw : ABS_F(d);
    d *= sign;
    *outYaw = d;

    if (dist != 0.0f) {
        ang = func_003A1648(dy / -dist);
        if (dist < 0.0f) {
            ang -= PI_F;
        }
    } else {
        ang = -1.5707964f;
        if (0.0f < dy) {
            ang = 1.5707964f;
        }
    }
    d = ang - curPitch;
    if (PI_F < d) {
        d -= 2.0f * PI_F;
    }
    if (d < -PI_F) {
        d += 2.0f * PI_F;
    }
    sign = -1.0f;
    if (0.0f < d) {
        sign = 1.0f;
    }
    d = maxPitch < ABS_F(d) ? maxPitch : ABS_F(d);
    d *= sign;
    *outPitch = d;
}
