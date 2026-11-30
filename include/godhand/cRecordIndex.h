/* include/godhand/cRecordIndex.h - a pool of 0x24-byte records addressed
 * through a byte index.
 *
 * The object at D_005FEC58 holds a pointer to a table of records, a record
 * count and a byte array at +0x14 that maps an index to a record number.
 * func_002C9008 reads it and the skill-slot helpers around 0x002C9AD0 read
 * the same byte array to get a skill id. Field names are ours, taken from
 * the methods that touch them; unkNNN stays where nobody has named a field.
 */
#ifndef GODHAND_CRECORDINDEX_H
#define GODHAND_CRECORDINDEX_H

#include "godhand/cCoreSave.h"

#define RECORDINDEX_RECORD_SIZE 0x24
#define RECORDINDEX_INDEX_NUM   0x80

/* One skill-table record, 0x24 bytes. */
typedef struct cRecordEntry {
    char unk00[0xC];
    union {
        unsigned int flags;         /* 0x0C bit 0: owned from the start */
        unsigned char flagByte;     /* 0x0C byte view for lbu checks */
    } u;
    char unk10[2];
    unsigned short stage;           /* 0x12 stage required to unlock, 0 = none */
    char unk14[6];
    short needSkill;                /* 0x1A prerequisite skill id, -1 = none */
    char unk1C[8];
} cRecordEntry;

typedef char cRecordEntry_size_check[sizeof(cRecordEntry) == RECORDINDEX_RECORD_SIZE ? 1 : -1];

typedef struct cRecordIndex {
    cRecordEntry *table;                    /* 0x00 first record, null while unloaded */
    int unk04;                              /* 0x04 */
    int unk08;                              /* 0x08 */
    unsigned int count;                     /* 0x0C number of valid indexes */
    int limit;                              /* 0x10 highest index the caller may ask for */
    signed char index[RECORDINDEX_INDEX_NUM]; /* 0x14 index -> record number (or skill id) */
    cCoreSaveCombo combo[CORESAVE_COMBO_SETS]; /* 0x94 combo copy saved during list modes 3/4 */
} cRecordIndex;

extern cRecordIndex D_005FEC58;

#endif
