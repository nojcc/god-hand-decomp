/* NON_MATCHING draft, from work before the rebuild on main cd287e4b6.
 * Matched on work inside src/cod/003260.c, which main still carries as
 * INCLUDE_ASM; main's unit wins, so the body waits here for a PR to 003260.c.
 * Retail: 0x326370, `j PS2RNA_GetNumRoom` (20 bytes with its pad). */
extern int PS2RNA_GetNumRoom(int *rna);

/* Forward to PS2RNA_GetNumRoom. */
__attribute__((section(".text.func_00326370")))
int func_00326370(void *rna) {
    return PS2RNA_GetNumRoom((int *)rna);
}
