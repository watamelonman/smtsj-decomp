/* Without interworking the tail call is a plain `b`, not an `ldr ip`/`bx ip` veneer. */
#pragma interworking off

extern void func_0212f634(void);

/**
 * Tail-branches to the routine at 0x0212f634 and returns to the caller from there.
 * That routine has no symbol in config/arm9/symbols.txt and its purpose is unknown,
 * so both names are neutral. Its only recorded caller is at 0x0208fed8
 * (config/arm9/relocs.txt).
 */
void func_0212ee24(void) {
    func_0212f634();
}
