    .syntax unified
    .text
    .global func_02065078
    arm_func_start func_02065078
    push {r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #0x1c
    bl func_02063a60
    mov r6, r0
    ldr r7, [r6, #0x0]
    ldr r0, [r6, #0x50]
    add r8, r7, #0x50
    cmp r0, #0x0
    addeq sp, sp, #0x1c
    popeq {r4, r5, r6, r7, r8, r9, r10, r11, pc}
    cmp r0, #0x1
    beq .L_020650b8
    cmp r0, #0x2
    beq .L_020650ec
    add sp, sp, #0x1c
    pop {r4, r5, r6, r7, r8, r9, r10, r11, pc}
.L_020650b8:
    mov r0, #0x0
    str r0, [sp, #0x0]
    mov r0, #0x14
    str r0, [sp, #0x4]
    ldrsh r2, [r6, #0x10]
    ldrsh r0, [r6, #0x12]
    mov r1, r7
    add r2, r2, #0x16
    add r3, r0, #0x93
    mov r0, #0x1
    bl func_02060b60
    add sp, sp, #0x1c
    pop {r4, r5, r6, r7, r8, r9, r10, r11, pc}
.L_020650ec:
    bl func_020babdc
    mov r4, r0
    mvn r0, #0x0
    bl func_02057ddc
    ldrsh r2, [r6, #0x12]
    ldr r1, [r8, #0x3c]
    mvn r0, #0x0
    cmp r1, r0
    add r9, r2, #0x93
    ldrsh r0, [r6, #0x10]
    ldrbeq r1, [r8, #0x9]
    beq .L_02065158
    cmp r1, #0x2
    bne .L_02065148
    ldrb r1, [r8, #0x40]
    lsr r2, r1, #0x1
    tst r1, #0x1
    addne r1, r2, #0x1
    andne r2, r1, #0xff
    ldrsb r1, [r8, #0x41]
    add r1, r1, r2
    and r1, r1, #0xff
    b .L_02065158
.L_02065148:
    ldrsb r2, [r8, #0x41]
    ldrb r1, [r8, #0x40]
    add r1, r2, r1
    and r1, r1, #0xff
.L_02065158:
    cmp r1, #0x3
    blo .L_02065168
    cmp r1, #0x5
    bls .L_02065170
.L_02065168:
    mov r2, #0x0
    b .L_02065178
.L_02065170:
    sub r1, r1, #0x3
    and r2, r1, #0xff
.L_02065178:
    cmp r2, #0x0
    movne r1, #0xd
    mulne r1, r2, r1
    subne r9, r9, r1
    ldrsb r1, [r8, #0x41]
    cmp r1, #0x0
    ble .L_020651b8
    mov r2, #0x0
    mov r1, r7
    mov r3, r9
    str r2, [sp, #0x0]
    mov r5, #0x14
    add r2, r0, #0x16
    mov r0, #0x1
    str r5, [sp, #0x4]
    bl func_02060b60
.L_020651b8:
    mov r0, r7
    bl func_02062a3c
    cmp r0, #0x0
    bne .L_020651d4
    bl func_02057df8
    add sp, sp, #0x1c
    pop {r4, r5, r6, r7, r8, r9, r10, r11, pc}
.L_020651d4:
    ldrsb r2, [r8, #0x41]
    mov r1, #0xd
    mov r0, r6
    mla r9, r2, r1, r9
    bl func_02064268
    cmp r0, #0x0
    beq .L_020652e4
    ldr r0, [r6, #0x8]
    ldr r11, [r6, #0x28]
    cmp r0, #0x5
    mov r5, #0x0
    bne .L_02065228
    ldr r0, [r6, #0xc]
    mov r11, r5
    cmp r0, #0x5
    ble .L_02065228
    lsr r1, r0, #0x1f
    rsb r0, r1, r0, lsl #0x1e
    add r0, r1, r0, ror #0x1e
    cmp r0, #0x2
    movlt r5, #0x1
.L_02065228:
    ldr r0, [r8, #0x3c]
    add r10, r9, #0x1
    cmp r0, #0x2
    bne .L_0206529c
    ldr r0, [r6, #0x0]
    mov r1, #0xa
    bl func_0206232c
    add r3, r4, r4, lsr #0x1f
    and r1, r4, #0x1
    ldrsb r2, [r8, #0x41]
    and r4, r4, #0xff
    asr r3, r3, #0x1
    add r2, r2, r4
    and r2, r2, #0xff
    mov ip, #0xd
    mul r4, r0, r1
    mul r1, r3, ip
    cmp r2, #0xa
    addlo r0, r8, r2
    movhs r3, #0x0
    ldrblo r3, [r0, #0x43]
    mov r2, r11
    add r0, r4, #0x1d
    cmp r3, #0x8
    movhs r3, #0x8
    add r1, r10, r1
    str r5, [sp, #0x0]
    bl func_020644c0
    b .L_020652e4
.L_0206529c:
    str r5, [sp, #0x0]
    ldrsb r0, [r8, #0x41]
    mov r2, #0xd
    ldr ip, .L_02065370
    add r0, r0, r4
    lsr r3, r0, #0x1f
    smull r5, r1, ip, r0
    add r1, r3, r1, asr #0x1
    mov r5, #0x5
    smull r1, r3, r5, r1
    sub r1, r0, r1
    and r0, r1, #0xff
    add r0, r8, r0
    mla r1, r4, r2, r10
    ldrb r3, [r0, #0x20]
    mov r2, r11
    mov r0, #0x1d
    bl func_020644c0
.L_020652e4:
    mov r0, #0x9500
    rsb r0, r0, #0x0
    ldrsh r5, [r6, #0x10]
    bl func_02057ddc
    ldrb r0, [r8, #0x40]
    mov r10, #0x0
    cmp r0, #0x0
    ble .L_02065364
    mov r11, #0x14
    add r4, sp, #0xc
.L_0206530c:
    str r11, [sp, #0x0]
    ldrsb r2, [r8, #0x41]
    ldr r1, [r6, #0x0]
    mov r0, r4
    add r3, r10, r2
    mov r2, #0x0
    bl func_02060dd4
    str r4, [sp, #0x0]
    mov r0, #0x0
    str r0, [sp, #0x4]
    mov r0, #0x14
    str r0, [sp, #0x8]
    ldr r0, [r7, #0x0]
    mov r1, #0x0
    add r2, r5, #0x21
    mov r3, r9
    bl func_02059f70
    ldrb r0, [r8, #0x40]
    add r10, r10, #0x1
    add r9, r9, #0xd
    cmp r10, r0
    blt .L_0206530c
.L_02065364:
    bl func_02057df8
    add sp, sp, #0x1c
    pop {r4, r5, r6, r7, r8, r9, r10, r11, pc}
.L_02065370: .word 0x66666667
    arm_func_end func_02065078
