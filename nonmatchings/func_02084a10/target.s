.syntax unified
.arm
    .syntax unified
    .text
    .globl func_02084a10
    push {r3, r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #0x30
    mov r10, r0
    ldrsb r0, [r10, #0x3]
    cmp r0, #0x1
    bne .L_02084d80
    ldrh r0, [r10, #0x2c]
    cmp r0, #0x6
    blo .L_02084a50
    mov r0, #0x0
    str r0, [sp, #0x20]
    ldrh r0, [r10, #0x2e]
    ldr r1, [r10, #0x28]
    ldrh r4, [r10, #0x2c]
    add r5, r1, r0, lsl #0x1
    b .L_02084c04
.L_02084a50:
    ldr r0, [r10, #0x10]
    mov r1, #0x1
    ldr r2, [r0, #0x0]
    ldr r2, [r2, #0x24]
    blx r2
    mov r6, r0
    cmp r6, #0x0
    ble .L_02084be0
    ldr r0, [r10, #0x10]
    add r3, sp, #0x20
    ldr r1, [r0, #0x0]
    mov r2, r6
    ldr r4, [r1, #0x18]
    mov r1, #0x1
    blx r4
    ldrb r0, [r10, #0x5]
    ldr r5, [sp, #0x20]
    ldr r4, [sp, #0x24]
    cmp r0, #0x0
    beq .L_02084c04
    ldrh r1, [r10, #0x32]
    cmp r6, r1, lsl #0x1
    lsl r0, r1, #0x1
    blt .L_02084b48
    cmp r4, r0
    lslge r0, r0, #0x10
    mov r8, r1
    lsrge r7, r0, #0x10
    bge .L_02084b70
    ldr r0, .L_02084f48
    mov r1, r5
    ldr r0, [r0, #0x120]
    mov r2, r4
    bl func_020119a0
    ldr r0, [r10, #0x10]
    add r2, sp, #0x20
    ldr r3, [r0, #0x0]
    mov r1, #0x0
    ldr r3, [r3, #0x20]
    blx r3
    ldr r0, [r10, #0x10]
    rsb r1, r4, r8, lsl #0x1
    ldr r5, [r0, #0x0]
    lsl r1, r1, #0x10
    lsr r7, r1, #0x10
    ldr r5, [r5, #0x18]
    mov r1, #0x1
    mov r2, r7
    add r3, sp, #0x20
    blx r5
    ldr r1, .L_02084f48
    add r0, r4, r4, lsr #0x1f
    ldr r1, [r1, #0x120]
    asr r0, r0, #0x1
    add r0, r1, r0, lsl #0x1
    ldr r1, [sp, #0x20]
    ldr r2, [sp, #0x24]
    bl func_020119a0
    ldr r0, .L_02084f48
    ldr r4, [sp, #0x24]
    ldr r5, [r0, #0x120]
    b .L_02084b70
.L_02084b48:
    ldrb r0, [r10, #0x1]
    tst r0, #0x4
    moveq r5, #0x0
    moveq r4, r5
    moveq r7, r5
    beq .L_02084b70
    add r0, r4, r4, lsr #0x1f
    lsl r1, r4, #0x10
    asr r8, r0, #0x1
    lsr r7, r1, #0x10
.L_02084b70:
    cmp r4, #0x0
    beq .L_02084c04
    ldrb r0, [r10, #0x5]
    ldr r2, .L_02084f4c
    ldrh r4, [r10, #0x30]
    mul r1, r8, r0
    lsr r0, r1, #0x1f
    smull r1, r3, r2, r1
    add r3, r0, r3, asr #0x5
    bic r6, r3, #0x3
    ldr r2, [r10, #0x28]
    mov r0, r5
    mov r1, r8
    mov r3, r6
    add r2, r2, r4, lsl #0x1
    lsl r4, r6, #0x1
    bl func_0208d710
    ldrh r1, [r10, #0x30]
    lsl r0, r4, #0x10
    add r1, r1, r6
    strh r1, [r10, #0x30]
    ldrh r1, [r10, #0x2c]
    ldrh r2, [r10, #0x2e]
    ldr r3, [r10, #0x28]
    add r0, r1, r0, lsr #0x10
    strh r0, [r10, #0x2c]
    add r5, r3, r2, lsl #0x1
    b .L_02084c04
.L_02084be0:
    ldrh r4, [r10, #0x2c]
    cmp r4, #0x0
    addeq sp, sp, #0x30
    popeq {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldrh r1, [r10, #0x2e]
    ldr r2, [r10, #0x28]
    mov r0, #0x0
    str r0, [sp, #0x20]
    add r5, r2, r1, lsl #0x1
.L_02084c04:
    ldrsb r0, [r10, #0x2]
    cmp r0, #0x2
    bne .L_02084ce0
    ldrsb r0, [r10, #0x4]
    cmp r0, #0x1
    blt .L_02084ce0
    ldr r0, [r10, #0x20]
    add r2, sp, #0x2
    mov r1, r4
    bl func_02086184
    mov r6, r0
    ldr r0, [r10, #0x24]
    add r2, sp, #0x0
    mov r1, r4
    bl func_02086184
    cmp r6, r0
    ldrhls r0, [sp, #0x2]
    strhls r0, [sp, #0x4]
    bls .L_02084c5c
    ldrh r1, [sp, #0x0]
    mov r6, r0
    strh r1, [sp, #0x4]
.L_02084c5c:
    ldrh r2, [sp, #0x4]
    cmp r2, #0x0
    beq .L_02084d0c
    ldrh r0, [r10, #0x34]
    cmp r0, #0x0
    beq .L_02084cc0
    lsr r4, r6, #0x1
    mov r0, r10
    mov r1, r5
    mov r2, r4
    bl func_0208d95c
    add r3, sp, #0x8
    mov r0, r10
    mov r1, r5
    mov r2, r4
    bl func_0208d9bc
    ldrh r2, [sp, #0x4]
    ldr r0, [r10, #0x20]
    ldr r1, [sp, #0x8]
    bl func_0208636c
    ldrh r2, [sp, #0x4]
    ldr r0, [r10, #0x24]
    ldr r1, [sp, #0xc]
    bl func_0208636c
    b .L_02084d0c
.L_02084cc0:
    ldr r0, [r10, #0x20]
    mov r1, r5
    bl func_0208636c
    ldrh r2, [sp, #0x4]
    ldr r0, [r10, #0x24]
    mov r1, r5
    bl func_0208636c
    b .L_02084d0c
.L_02084ce0:
    ldr r0, [r10, #0x20]
    add r2, sp, #0x4
    mov r1, r4
    bl func_02086184
    ldrh r2, [sp, #0x4]
    mov r6, r0
    cmp r2, #0x0
    beq .L_02084d0c
    ldr r0, [r10, #0x20]
    mov r1, r5
    bl func_0208636c
.L_02084d0c:
    ldrb r0, [r10, #0x5]
    cmp r0, #0x0
    beq .L_02084d78
    ldrh r0, [r10, #0x2c]
    cmp r0, #0x0
    beq .L_02084e50
    ldrh r0, [r10, #0x2e]
    add r0, r0, r6, lsr #0x1
    strh r0, [r10, #0x2e]
    ldrh r0, [r10, #0x2c]
    sub r0, r0, r6
    strh r0, [r10, #0x2c]
    ldrh r2, [r10, #0x2c]
    cmp r2, #0x6
    bhs .L_02084e50
    cmp r2, #0x0
    beq .L_02084d60
    ldrh r1, [r10, #0x2e]
    ldr r0, [r10, #0x28]
    add r1, r0, r1, lsl #0x1
    bl func_020119a0
.L_02084d60:
    ldrh r1, [r10, #0x2c]
    mov r0, #0x0
    lsr r1, r1, #0x1
    strh r1, [r10, #0x30]
    strh r0, [r10, #0x2e]
    b .L_02084e50
.L_02084d78:
    mov r7, r6
    b .L_02084e50
.L_02084d80:
    ldr r0, [r10, #0x10]
    mov r1, #0x1
    ldr r2, [r0, #0x0]
    ldr r2, [r2, #0x24]
    blx r2
    mov r4, r0
    ldr r0, [r10, #0x14]
    mov r1, #0x1
    ldr r2, [r0, #0x0]
    ldr r2, [r2, #0x24]
    blx r2
    mov r5, r0
    ldr r0, [r10, #0x10]
    mov r2, r4
    ldr r1, [r0, #0x0]
    add r3, sp, #0x20
    ldr r4, [r1, #0x18]
    mov r1, #0x1
    blx r4
    ldr r0, [r10, #0x14]
    mov r2, r5
    ldr r4, [r0, #0x0]
    mov r1, #0x1
    ldr r4, [r4, #0x18]
    add r3, sp, #0x28
    blx r4
    ldr r0, [r10, #0x20]
    ldr r1, [sp, #0x24]
    add r2, sp, #0x2
    bl func_02086184
    mov r4, r0
    ldr r0, [r10, #0x24]
    ldr r1, [sp, #0x2c]
    add r2, sp, #0x0
    bl func_02086184
    mov r7, r0
    cmp r4, r7
    ldrhhi r0, [sp, #0x0]
    movls r7, r4
    strhhi r0, [sp, #0x4]
    ldrhls r0, [sp, #0x2]
    strhls r0, [sp, #0x4]
    ldrh r2, [sp, #0x4]
    cmp r2, #0x0
    beq .L_02084e50
    ldr r0, [r10, #0x20]
    ldr r1, [sp, #0x20]
    bl func_0208636c
    ldrh r2, [sp, #0x4]
    ldr r0, [r10, #0x24]
    ldr r1, [sp, #0x28]
    bl func_0208636c
.L_02084e50:
    ldr r0, [sp, #0x20]
    cmp r0, #0x0
    addeq sp, sp, #0x30
    popeq {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
    ldrsb r0, [r10, #0x3]
    mov r6, #0x0
    cmp r0, #0x0
    addle sp, sp, #0x30
    pople {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
    add r4, sp, #0x10
    mov r11, r6
    add r5, sp, #0x20
.L_02084e80:
    add r8, r5, r6, lsl #0x3
    ldr r0, [r8, #0x4]
    cmp r7, r0
    bne .L_02084eb0
    add r0, r10, r6, lsl #0x2
    ldr r0, [r0, #0x10]
    mov r1, r11
    ldr r3, [r0, #0x0]
    mov r2, r8
    ldr r3, [r3, #0x20]
    blx r3
    b .L_02084f28
.L_02084eb0:
    cmp r7, #0x0
    bne .L_02084ed8
    add r0, r10, r6, lsl #0x2
    ldr r0, [r0, #0x10]
    mov r1, #0x1
    ldr r3, [r0, #0x0]
    mov r2, r8
    ldr r3, [r3, #0x1c]
    blx r3
    b .L_02084f28
.L_02084ed8:
    add r9, r4, r6, lsl #0x3
    mov r0, r8
    mov r1, r7
    mov r2, r8
    mov r3, r9
    bl func_020820d8
    add r0, r10, r6, lsl #0x2
    ldr r0, [r0, #0x10]
    mov r2, r8
    ldr r3, [r0, #0x0]
    mov r1, #0x0
    ldr r3, [r3, #0x20]
    blx r3
    add r0, r10, r6, lsl #0x2
    ldr r0, [r0, #0x10]
    mov r2, r9
    ldr r3, [r0, #0x0]
    mov r1, #0x1
    ldr r3, [r3, #0x1c]
    blx r3
.L_02084f28:
    ldrsb r1, [r10, #0x3]
    add r0, r6, #0x1
    lsl r0, r0, #0x10
    cmp r1, r0, lsr #0x10
    lsr r6, r0, #0x10
    bgt .L_02084e80
    add sp, sp, #0x30
    pop {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
.L_02084f48: .word data_021750f4
.L_02084f4c: .word 0x51eb851f
