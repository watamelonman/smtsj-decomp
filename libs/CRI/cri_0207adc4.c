extern void func_020821e0(void);
extern void func_020821f0(void);
extern void func_0207c1e0(const char *message);
extern void func_0207c720(void);
extern void func_0207f308(void);

/** Enter the pair used around the work at 0207c3e4 via the CRI platform hook. */
void func_0207ae14(void)
{
    func_020821e0();
}

/** Leave through the companion platform hook on both paths at 0207c3f8 and 0207c408. */
void func_0207ae20(void)
{
    func_020821f0();
}

/** Opening hook before 0207c734 in 0207c720. The original returns immediately. */
void func_0207ae2c(void)
{
    return;
}

/** Closing hook after 0207c734 in 0207c720. The original returns immediately. */
void func_0207ae30(void)
{
    return;
}

/** Callback referenced at 0207c620 forwards only the borrowed message in r1. */
void func_0207c4ac(void *context, const char *message)
{
    func_0207c1e0(message);
}

/** The separate callback at 0207c624 also discards the context and reports the message. */
void func_0207c4bc(void *context, const char *message)
{
    func_0207c1e0(message);
}

/** Adapt 0207c720 to the callback referenced at 0207c63c, always returning zero. */
int func_0207c4cc(void)
{
    func_0207c720();
    return 0;
}

/** Adapt 0207f308 to the callback referenced at 0207c630, always returning zero. */
int func_0207c4dc(void)
{
    func_0207f308();
    return 0;
}
