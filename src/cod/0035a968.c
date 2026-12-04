/* cygnus-2.96 matched TU. */
extern long D_003EE308;
extern int D_003EE310;

typedef struct SftimAudioStart {
    char unk000[0x158];
    long pts;                           /* 0x158 start PTS in 90 kHz ticks */
} SftimAudioStart;

/* Converts the audio start PTS (90 kHz ticks) to a sample offset at sample
 * rate sfreq, caching the last PTS and result. Returns -1 when unset. */
__attribute__((section(".text.SFTIM_GetAudioStartSample")))
int SFTIM_GetAudioStartSample(SftimAudioStart *tim, int sfreq)
{
    long pts = tim->pts;
    int sample;

    if (pts < 0) {
        return -1;
    }
    sample = (pts * sfreq) / 90000;
    D_003EE308 = pts;
    D_003EE310 = sample;
    return sample;
}
