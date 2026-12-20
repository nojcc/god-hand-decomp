/* include/godhand/rand.h - the game's random numbers. */
#ifndef GODHAND_RAND_H
#define GODHAND_RAND_H

/* A random float in [0, 1) (assembly). */
float func_0030F518(void);

/* A random float in [0, 1) and in [-1, 1). */
float fRand0_1(void);
float fRand1_1(void);

/* A random float between minimum and maximum. */
float frand(float minimum, float maximum);

/* func_0030F348's value (src/cod/001004c8.c:563). */
int irand(void);

/* The next value of the D_00747B10 generator (src/cod/001fd308.c:8). */
int Rnd(void);

/* Seeded generator: *seed = *seed * 0x19660D + 0x3C6EF35F, then the new seed
 * (src/cod/002744b8.c:24), a float in [0, 1) (src/cod/0031d0c0.c:2), a float in
 * [-1, 1) (src/cod/001ff0d8.c:21), or a float between minimum and maximum
 * (src/cod/0031d168.c:4). */
unsigned int func_0031D098(unsigned int *seed);
float func_0031D0C0(unsigned int *seed);
float func_0031D108(unsigned int *seed);
float func_0031D168(unsigned int *seed, float minimum, float maximum);

#endif /* GODHAND_RAND_H */
