/* sn-2.95.3-136 */
/* func_00136A88: do boxes a and b overlap? The oriented-box separating-axis test, called by
 * func_00135040 (0x135088) and func_002BD828 (0x2BD9D0).
 * - Zeroes ax[0..2] (0x136B20..0x136B34) and *reach (0x136B38).
 * - For each axis i of a and j of b (0x136B98..0x136D28): r[i][j] is the dot product of
 *   their unit vectors (cVec_unitOf, sceVu0InnerProduct at 0x136CC8), absR[i][j] is
 *   |r[i][j]| + 0.001 (0x136CE8..0x136D18).
 * - T is b's centre minus a's (0x136D2C), turned into a's frame by dot products with a's
 *   three unit axes (0x136E00, 0x136E74, 0x136EE8), w = 1.0 (0x136F20).
 * - Tests a's three axes (0x136F40..0x136FD0), b's three (0x137008..0x1370C8), then the nine
 *   cross products a[i] x b[j] in order i, j (0x1370D0..0x137624). Each returns 0 when
 *   |t| > r (to 0x137630), and otherwise raises *reach to r.
 * - Returns 1 (0x13762C).
 * What differs from retail: retail hoists &a->axis[i].x, .y and .z into fp, s7 and s6 for
 *   the inner loop (0x136BA8..0x136BB4) and keeps &t[1] in a stack slot (0x136AB4, 0x136C5C);
 *   ours hoists only .z, copies i*16 to s3 and keeps &t[1] in s8, so its frame is 0x210 and
 *   two words shorter. The record stays local until the function matches. */
#ifdef NON_MATCHING
#include "include_asm.h"
#include "godhand/cCollisionSolid.h"
#include "godhand/sceVu0.h"
#include "godhand/vu0.h"
#include "godhand/vecInline.h"

extern float sceVu0InnerProduct(void *a, void *b);

/* The stack slots in retail's order (frame 0x220, 0x136A88). Rows are 0x10 apart
 * (sp + i*16 + j*4, 0x136CD0..0x136CD8), so r and absR have four rows. */
typedef struct BoxFrame {
    float r[4][4];                      /* 0x00 a's axis i . b's axis j */
    float absR[4][4];                   /* 0x40 |r| + 0.001 */
    cVec ax[3];                         /* 0x80 axes copied xyz before unitOf */
    cVec t[6];                          /* 0xB0 unit vectors and their copies */
} BoxFrame;

/* Separating-axis test on axis distance t and radius sum r: returns 0 when |t| > r,
 * else raises *reach to r (0x136F9C..0x136FC4). */
#define BOX_TEST(t, r, reach)                                   \
    {                                                           \
        float t_ = (t);                                         \
        float r_ = (r);                                         \
                                                                \
        if (t_ < 0.0f)                                          \
            t_ = -t_;                                           \
        if (r_ < t_)                                            \
            return 0;                                           \
        if (*(reach) < r_)                                      \
            *(reach) = r_;                                      \
    }

/* 1 when |t| > r. Retail keeps the result in a byte it masks with andi 0xFF before the
 * branch (0x13709C); an unsigned char return doesn't give the mask. */
static __inline__ int boxApart(float t, float r)
{
    if (t < 0.0f)
        t = -t;
    return r < t;
}

/* BOX_TEST through boxApart's byte (0x137090..0x1370BC). */
#define BOX_TEST2(t, r, reach)                                  \
    {                                                           \
        float r_ = (r);                                         \
        unsigned char a_ = boxApart((t), r_);                   \
                                                                \
        if (a_)                                                 \
            return 0;                                           \
        if (*(reach) < r_)                                      \
            *(reach) = r_;                                      \
    }

__attribute__((section(".text.func_00136A88")))
int func_00136A88(const cCollisionSolidBoxWorld *a, const cCollisionSolidBoxWorld *b,
                  float *reach)
{
    BoxFrame f;
    unsigned short i, j;
    float d0, d1, d2;
    float eps;
    const float *sa;
    const float *sb;
    cVec *v;
    int k;

    v = f.ax;
    k = 2;
    do {
        VU0_SQC2_VF0(v, 0);
        v++;
    } while (--k != -1);
    *reach = 0.0f;
    eps = 0.001f;
    sa = &a->size.x;
    for (i = 0; i < 3; i++) {
        float *row = f.r[i];

        for (j = 0; j < 3; j++) {
            float x;

            f.ax[0].x = a->axis[i].x;
            f.ax[0].y = a->axis[i].y;
            f.ax[0].z = a->axis[i].z;
            f.ax[1].x = b->axis[j].x;
            f.ax[1].y = b->axis[j].y;
            f.ax[1].z = b->axis[j].z;
            cVec_unitOf(&f.t[1], &f.ax[0]);
            VU0_LQC2(4, &f.t[1], 0);
            VU0_SQC2_MEM(4, &f.t[0], 0);
            cVec_unitOf(&f.t[2], &f.ax[1]);
            VU0_LQC2(4, &f.t[2], 0);
            VU0_SQC2_MEM(4, &f.t[1], 0);
            f.r[i][j] = sceVu0InnerProduct(&f.t[0], &f.t[1]);
            x = row[j];
            if (x < 0.0f)
                x = -x;
            f.absR[i][j] = x + eps;
        }
    }
    VU0_ZERO_VSUB_XYZ_MEM(&f.t[1], 0, &b->center, &a->center);
    VU0_LQC2(4, &f.t[1], 0);
    VU0_SQC2_MEM(4, &f.t[0], 0);
    f.ax[0].x = a->axis[0].x;
    f.ax[0].y = a->axis[0].y;
    f.ax[0].z = a->axis[0].z;
    f.ax[1].x = a->axis[1].x;
    f.ax[1].y = a->axis[1].y;
    f.ax[1].z = a->axis[1].z;
    f.ax[2].x = a->axis[2].x;
    f.ax[2].y = a->axis[2].y;
    f.ax[2].z = a->axis[2].z;
    cVec_unitOf(&f.t[3], &f.ax[0]);
    VU0_LQC2(4, &f.t[3], 0);
    VU0_SQC2_MEM(4, &f.t[2], 0);
    d0 = sceVu0InnerProduct(&f.t[0], &f.t[2]);
    cVec_unitOf(&f.t[4], &f.ax[1]);
    VU0_LQC2(4, &f.t[4], 0);
    VU0_SQC2_MEM(4, &f.t[3], 0);
    d1 = sceVu0InnerProduct(&f.t[0], &f.t[3]);
    cVec_unitOf(&f.t[5], &f.ax[2]);
    VU0_LQC2(4, &f.t[5], 0);
    VU0_SQC2_MEM(4, &f.t[4], 0);
    d2 = sceVu0InnerProduct(&f.t[0], &f.t[4]);
    vec4_set_point(&f.t[1].x, d0, d1, d2);
    f.t[0].x = f.t[1].x;
    f.t[0].y = f.t[1].y;
    f.t[0].z = f.t[1].z;

    for (i = 0; i < 3; i++)
        BOX_TEST((&f.t[0].x)[i],
                 sa[i] + (b->size.x * f.absR[i][0] + b->size.y * f.absR[i][1]
                                    + b->size.z * f.absR[i][2]), reach);
    sb = &b->size.x;
    for (j = 0; j < 3; j++)
        BOX_TEST2(f.t[0].x * f.r[0][j] + f.t[0].y * f.r[1][j] + f.t[0].z * f.r[2][j],
                 (a->size.x * f.absR[0][j] + a->size.y * f.absR[1][j]
                  + a->size.z * f.absR[2][j]) + sb[j], reach);
    BOX_TEST2(f.t[0].z * f.r[1][0] - f.t[0].y * f.r[2][0],
             (a->size.y * f.absR[2][0] + a->size.z * f.absR[1][0])
             + (b->size.y * f.absR[0][2] + b->size.z * f.absR[0][1]), reach);
    BOX_TEST2(f.t[0].z * f.r[1][1] - f.t[0].y * f.r[2][1],
             (a->size.y * f.absR[2][1] + a->size.z * f.absR[1][1])
             + (b->size.x * f.absR[0][2] + b->size.z * f.absR[0][0]), reach);
    BOX_TEST2(f.t[0].z * f.r[1][2] - f.t[0].y * f.r[2][2],
             (a->size.y * f.absR[2][2] + a->size.z * f.absR[1][2])
             + (b->size.x * f.absR[0][1] + b->size.y * f.absR[0][0]), reach);
    BOX_TEST2(f.t[0].x * f.r[2][0] - f.t[0].z * f.r[0][0],
             (a->size.x * f.absR[2][0] + a->size.z * f.absR[0][0])
             + (b->size.y * f.absR[1][2] + b->size.z * f.absR[1][1]), reach);
    BOX_TEST2(f.t[0].x * f.r[2][1] - f.t[0].z * f.r[0][1],
             (a->size.x * f.absR[2][1] + a->size.z * f.absR[0][1])
             + (b->size.x * f.absR[1][2] + b->size.z * f.absR[1][0]), reach);
    BOX_TEST2(f.t[0].x * f.r[2][2] - f.t[0].z * f.r[0][2],
             (a->size.x * f.absR[2][2] + a->size.z * f.absR[0][2])
             + (b->size.x * f.absR[1][1] + b->size.y * f.absR[1][0]), reach);
    BOX_TEST2(f.t[0].y * f.r[0][0] - f.t[0].x * f.r[1][0],
             (a->size.x * f.absR[1][0] + a->size.y * f.absR[0][0])
             + (b->size.y * f.absR[2][2] + b->size.z * f.absR[2][1]), reach);
    BOX_TEST2(f.t[0].y * f.r[0][1] - f.t[0].x * f.r[1][1],
             (a->size.x * f.absR[1][1] + a->size.y * f.absR[0][1])
             + (b->size.x * f.absR[2][2] + b->size.z * f.absR[2][0]), reach);
    BOX_TEST2(f.t[0].y * f.r[0][2] - f.t[0].x * f.r[1][2],
             (a->size.x * f.absR[1][2] + a->size.y * f.absR[0][2])
             + (b->size.x * f.absR[2][1] + b->size.y * f.absR[2][0]), reach);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatching", func_00136A88);
#endif
