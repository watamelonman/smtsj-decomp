.syntax unified
.arm
    .syntax unified
    .text
    .globl func_0208b4fc
    push {r3, r4, r5, r6, r7, r8, r9, r10, r11, lr}
    sub sp, sp, #0x18
    mov r9, r0
    ldr r4, [r9, #0x58]
    mov r8, r1
    cmp r4, #0x1
    ldrne r1, [r9, #0x5c]
    mov r7, r2
    str r3, [sp, #0x0]
    mov r5, #0x0
    cmpne r1, #0x1
    bne .L_0208b540
    ldr r0, .L_0208b848
    bl func_0208b494
    add sp, sp, #0x18
    mov r0, #0x0
    pop {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
.L_0208b540:
    bl func_0208be60
    mov r4, #0x1
    mov ip, r8
    str r4, [r9, #0x5c]
    add r11, r9, #0x80
    ldm ip!, {r0, r1, r2, r3}
    stm r11!, {r0, r1, r2, r3}
    ldm ip!, {r0, r1, r2, r3}
    stm r11!, {r0, r1, r2, r3}
    ldm ip, {r0, r1}
    stm r11, {r0, r1}
    add r10, sp, #0xc
    mov r6, r5
    str r6, [r10, #0x0]
    str r6, [r10, #0x4]
    str r6, [r10, #0x8]
    ldr r0, [r8, #0x4]
    str r0, [sp, #0xc]
    ldr r0, [r8, #0x1c]
    cmp r0, #0x1
    ldreq r0, [r8, #0xc]
    streq r0, [sp, #0x10]
    strne r4, [sp, #0x10]
    ldr r0, [r8, #0x24]
    str r0, [sp, #0x14]
    ldr r0, [r8, #0x18]
    cmp r0, #0x1
    movne r0, #0x0
    strne r0, [r9, #0x64]
    movne r0, #0x1
    bne .L_0208b5c8
    mov r0, #0x1
    str r0, [r9, #0x64]
    mov r0, #0x2
.L_0208b5c8:
    str r0, [r9, #0xa8]
    ldr r0, [r9, #0xa8]
    mov r4, #0x0
    cmp r0, #0x0
    ble .L_0208b798
    mov r6, r9
.L_0208b5e0:
    ldr r0, [r8, #0x1c]
    cmp r0, #0x0
    bne .L_0208b74c
    mov r1, #0xc
    add r0, r7, r5
    bl func_0208cf94
    str r0, [r9, r4, lsl #0x2]
    cmp r0, #0x0
    bne .L_0208b620
    ldr r0, .L_0208b84c
    bl func_0208b494
    mov r0, r9
    bl func_0208b868
    add sp, sp, #0x18
    mov r0, #0x0
    pop {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
.L_0208b620:
    add r5, r5, #0xc
    ldr r1, [r8, #0x24]
    cmp r1, #0x0
    beq .L_0208b68c
    ldr r1, [r8, #0x0]
    ldr ip, [r8, #0x8]
    ldr r10, .L_0208b850
    add r2, r1, #0x1
    smull r11, r1, r10, ip
    lsr r10, ip, #0x1f
    add r1, r10, r1, asr #0x6
    ldr r10, .L_0208b854
    ldr r3, [r8, #0x10]
    mul r10, r1, r10
    asr r1, r10, #0x3
    add r1, r10, r1, lsr #0x1c
    asr r1, r1, #0x4
    mul r1, r2, r1
    add r2, r1, #0x800
    asr r1, r2, #0xa
    add r1, r2, r1, lsr #0x15
    asr r1, r1, #0xb
    lsl r1, r1, #0xb
    add r1, r1, #0x24
    mul r1, r3, r1
    add r10, r1, #0x2900
    b .L_0208b704
.L_0208b68c:
    ldr r2, [r8, #0x4]
    ldr r1, .L_0208b858
    ldr r3, [r8, #0x8]
    mul r10, r2, r1
    ldr r1, .L_0208b854
    ldr lr, [r8, #0x10]
    mul r1, r2, r1
    str r1, [sp, #0x8]
    ldr r1, [r8, #0x0]
    add r11, r1, #0x1
    ldr r1, .L_0208b850
    smull r2, ip, r1, r3
    lsr r1, r3, #0x1f
    add ip, r1, ip, asr #0x6
    ldr r1, [sp, #0x8]
    str r2, [sp, #0x4]
    mul r2, ip, r1
    asr r1, r2, #0x3
    add r1, r2, r1, lsr #0x1c
    asr r1, r1, #0x4
    mul r1, r11, r1
    add r2, r1, #0x800
    asr r1, r2, #0xa
    add r1, r2, r1, lsr #0x15
    asr r1, r1, #0xb
    lsl r1, r1, #0xb
    add r1, r1, #0x24
    mul r1, lr, r1
    add r1, r1, r10, lsl #0x1
    add r10, r1, #0x40
.L_0208b704:
    ldr r11, [r0, #0x0]
    add r1, sp, #0xc
    ldr r11, [r11, #0x0]
    add r2, r7, r5
    mov r3, r10
    blx r11
    cmp r0, #0x0
    bne .L_0208b740
    ldr r0, .L_0208b85c
    bl func_0208b494
    mov r0, r9
    bl func_0208b868
    add sp, sp, #0x18
    mov r0, #0x0
    pop {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
.L_0208b740:
    add r5, r5, r10
    ldr r0, [r9, r4, lsl #0x2]
    str r0, [r6, #0x18]
.L_0208b74c:
    mov r1, #0x44
    add r0, r7, r5
    bl func_0208c7cc
    str r0, [r6, #0x20]
    cmp r0, #0x0
    bne .L_0208b780
    ldr r0, .L_0208b860
    bl func_0208b494
    mov r0, r9
    bl func_0208b868
    add sp, sp, #0x18
    mov r0, #0x0
    pop {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
.L_0208b780:
    ldr r0, [r9, #0xa8]
    add r5, r5, #0x44
    add r6, r6, #0xc
    add r4, r4, #0x1
    cmp r4, r0
    blt .L_0208b5e0
.L_0208b798:
    mov r1, #0x0
    mov r0, #0xc
    mla r0, r1, r0, r9
    str r1, [r9, #0x10]
    ldr r0, [r0, #0x18]
    str r0, [r9, #0x8]
    ldr r0, [r8, #0x20]
    cmp r0, #0x1
    bne .L_0208b7d0
    add r0, r7, r5
    str r0, [r9, #0x74]
    ldr r1, [r9, #0xa8]
    mov r0, #0x1800
    mla r5, r1, r0, r5
.L_0208b7d0:
    add r0, r7, r5
    str r0, [r9, #0x78]
    str r0, [r9, #0x34]
    ldr r0, [r8, #0x1c]
    add r5, r5, #0x100
    cmp r0, #0x1
    bne .L_0208b808
    add r0, r7, r5
    str r0, [r9, #0xc8]
    ldr r3, [r8, #0xc]
    mov r1, #0x0
    lsl r2, r3, #0x2
    add r5, r5, r3, lsl #0x2
    bl func_020119c0
.L_0208b808:
    ldr r0, [sp, #0x0]
    cmp r5, r0
    ble .L_0208b830
    ldr r0, .L_0208b864
    bl func_0208b494
    mov r0, r9
    bl func_0208b868
    add sp, sp, #0x18
    mov r0, #0x0
    pop {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
.L_0208b830:
    mov r0, #0x1
    str r0, [r9, #0x58]
    mov r1, #0x0
    str r1, [r9, #0x5c]
    add sp, sp, #0x18
    pop {r3, r4, r5, r6, r7, r8, r9, r10, r11, pc}
.L_0208b848: .word data_02148f68
.L_0208b84c: .word data_02148f98
.L_0208b850: .word 0x10624dd3
.L_0208b854: .word 0x9c4
.L_0208b858: .word 0x1460
.L_0208b85c: .word data_02148fd0
.L_0208b860: .word data_02149008
.L_0208b864: .word data_02149044
