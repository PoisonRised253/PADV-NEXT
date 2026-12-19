.data
.align 2
GPRBackup:
    .space 0x84

.text
.global fres__Ff
fres__Ff:
    fres f1, f1
    blr

.global fabs__Ff
fabs__Ff:
    fabs f1, f1
    blr

.global fnabs__Ff
fnabs__Ff:
    fnabs f1, f1
    blr

.global FindMe__Fv
FindMe__Fv:
    mflr r3
    blr

.global getTB__Fv
getTB__Fv:
    mftbu r3
    mftb r4
    blr

.global saveAllGPRs__Fv
saveAllGPRs__Fv:
    #This saves everything except r3, which in this case is the input, because well i cant just perform fucking magic lmfao.
    #The Prior comment is now here for historical reasons, i am going to save r3, wether you like it or not.
    stwu r1, -0x10(r1) #alloc 1 var
    stw r4, 0x4(r1) #save r4

    #get our data storage
    lis r4, GPRBackup@ha
    addi r4, r4, GPRBackup@l

    #start savin em gprs
    stw r0, 0x0(r4)
    addi r1, r1, 0x10
    stw r1, 0x4(r4)
    subi r1, r1, 0x10
    stw r2, 0x8(r4)
    stw r3, 0xC(r4)
    #r4 is last
    stw r5, 0x14(r4)
    stw r6, 0x18(r4)
    stw r7, 0x1C(r4)
    stw r8, 0x20(r4)
    stw r9, 0x24(r4)
    stw r10, 0x28(r4)
    stw r11, 0x2C(r4)
    stw r12, 0x30(r4)
    stw r13, 0x34(r4)
    stw r14, 0x38(r4)
    stw r15, 0x3C(r4)
    stw r16, 0x40(r4)
    stw r17, 0x44(r4)
    stw r18, 0x48(r4)
    stw r19, 0x4C(r4)
    stw r20, 0x50(r4)
    stw r21, 0x54(r4)
    stw r22, 0x58(r4)
    stw r23, 0x5C(r4)
    stw r24, 0x60(r4)
    stw r25, 0x64(r4)
    stw r26, 0x68(r4)
    stw r27, 0x6C(r4)
    stw r28, 0x70(r4)
    stw r29, 0x74(r4)
    stw r30, 0x78(r4)
    stw r31, 0x7C(r4)

    mflr r3
    stw r3, 0x80(r4)

    lwz r3, 0x4(r1)
    stw r3, 0x10(r4)

    addi r1, r1, 0x10
    blr

.global restAllGPRs__Fv
restAllGPRs__Fv:
    #get our data storage
    lis r4, GPRBackup@ha
    addi r4, r4, GPRBackup@l

    #lwz r3, 0x80(r4) nah we dont need this shit lmfao
    #mtlr r3

    #start savin em gprs
    lwz r0, 0x0(r4)
    lwz r1, 0x4(r4)
    lwz r2, 0x8(r4)
    lwz r3, 0xC(r4)
    lwz r5, 0x14(r4)
    lwz r6, 0x18(r4)
    lwz r7, 0x1C(r4)
    lwz r8, 0x20(r4)
    lwz r9, 0x24(r4)
    lwz r10, 0x28(r4)
    lwz r11, 0x2C(r4)
    lwz r12, 0x30(r4)
    lwz r13, 0x34(r4)
    lwz r14, 0x38(r4)
    lwz r15, 0x3C(r4)
    lwz r16, 0x40(r4)
    lwz r17, 0x44(r4)
    lwz r18, 0x48(r4)
    lwz r19, 0x4C(r4)
    lwz r20, 0x50(r4)
    lwz r21, 0x54(r4)
    lwz r22, 0x58(r4)
    lwz r23, 0x5C(r4)
    lwz r24, 0x60(r4)
    lwz r25, 0x64(r4)
    lwz r26, 0x68(r4)
    lwz r27, 0x6C(r4)
    lwz r28, 0x70(r4)
    lwz r29, 0x74(r4)
    lwz r30, 0x78(r4)
    lwz r31, 0x7C(r4)
    lwz r4,  0x10(r4)
    blr

.global blAbsolute__FPvUi
blAbsolute__FPvUi:
    stwu r1, -0x10(r1)
    mfctr r0
    stw r0, 0x8(r1)
    mflr r0
    stw r0, 0xC(r1)
    mtctr r4
    bctrl
    lwz r0, 0x8(r1)
    mtctr r0
    lwz r0, 0xC(r1)
    mtlr r0
    addi r1, r1, 0x10
    blr

.global getGPRBackup__Fv
getGPRBackup__Fv:
    lis r3, GPRBackup@ha
    addi r3, r3, GPRBackup@l
    blr

.global getGPRFromBackup__Fi
getGPRFromBackup__Fi:
    lis r8, GPRBackup@ha
    addi r8, r8, GPRBackup@l
    mulli r3, r3, 4
    add r3, r8, r3
    blr

.global restSP__Fv
restSP__Fv:
    lis r1, GPRBackup@ha
    addi r1, r1, GPRBackup@l
    addi r1, r1, 0x4
    blr

.global restRTOC__Fv
restRTOC__Fv:
    lis r2, GPRBackup@ha
    addi r2, r2, GPRBackup@l
    addi r2, r2, 0x8
    blr

.global restGPR3__Fv
restGPR3__Fv:
    lis r3, GPRBackup@ha
    addi r3, r3, GPRBackup@l
    addi r3, r3, 0xC
    blr

.global restGPR4__Fv
restGPR4__Fv:
    lis r4, GPRBackup@ha
    addi r4, r4, GPRBackup@l
    addi r4, r4, 0x10
    blr

.global restGPR5__Fv
restGPR5__Fv:
    lis r5, GPRBackup@ha
    addi r5, r5, GPRBackup@l
    addi r5, r5, 0x14
    blr

.global restGPR6__Fv
restGPR6__Fv:
    lis r6, GPRBackup@ha
    addi r6, r6, GPRBackup@l
    addi r6, r6, 0x18
    blr

.global restGPR7__Fv
restGPR7__Fv:
    lis r7, GPRBackup@ha
    addi r7, r7, GPRBackup@l
    addi r7, r7, 0x1C
    blr

.global restGPR8__Fv
restGPR8__Fv:
    lis r8, GPRBackup@ha
    addi r8, r8, GPRBackup@l
    addi r8, r8, 0x20
    blr

.global restGPR9__Fv
restGPR9__Fv:
    lis r9, GPRBackup@ha
    addi r9, r9, GPRBackup@l
    addi r9, r9, 0x24
    blr

.global restGPR10__Fv
restGPR10__Fv:
    lis r10, GPRBackup@ha
    addi r10, r10, GPRBackup@l
    addi r10, r10, 0x28
    blr

.global restGPR11__Fv
restGPR11__Fv:
    lis r11, GPRBackup@ha
    addi r11, r11, GPRBackup@l
    addi r11, r11, 0x2C
    blr

.global restGPR12__Fv
restGPR12__Fv:
    lis r12, GPRBackup@ha
    addi r12, r12, GPRBackup@l
    addi r12, r12, 0x30
    blr

.global restGPR13__Fv
restGPR13__Fv:
    lis r13, GPRBackup@ha
    addi r13, r13, GPRBackup@l
    addi r13, r13, 0x34
    blr

.global restGPR14__Fv
restGPR14__Fv:
    lis r14, GPRBackup@ha
    addi r14, r14, GPRBackup@l
    addi r14, r14, 0x38
    blr

.global restGPR15__Fv
restGPR15__Fv:
    lis r15, GPRBackup@ha
    addi r15, r15, GPRBackup@l
    addi r15, r15, 0x3C
    blr

.global restGPR16__Fv
restGPR16__Fv:
    lis r16, GPRBackup@ha
    addi r16, r16, GPRBackup@l
    addi r16, r16, 0x40
    blr

.global restGPR17__Fv
restGPR17__Fv:
    lis r17, GPRBackup@ha
    addi r17, r17, GPRBackup@l
    addi r17, r17, 0x44
    blr

.global restGPR18__Fv
restGPR18__Fv:
    lis r18, GPRBackup@ha
    addi r18, r18, GPRBackup@l
    addi r18, r18, 0x48
    blr

.global restGPR19__Fv
restGPR19__Fv:
    lis r19, GPRBackup@ha
    addi r19, r19, GPRBackup@l
    addi r19, r19, 0x4C
    blr

.global restGPR20__Fv
restGPR20__Fv:
    lis r20, GPRBackup@ha
    addi r20, r20, GPRBackup@l
    addi r20, r20, 0x50
    blr

.global restGPR21__Fv
restGPR21__Fv:
    lis r21, GPRBackup@ha
    addi r21, r21, GPRBackup@l
    addi r21, r21, 0x54
    blr

.global restGPR22__Fv
restGPR22__Fv:
    lis r22, GPRBackup@ha
    addi r22, r22, GPRBackup@l
    addi r22, r22, 0x58
    blr

.global restGPR23__Fv
restGPR23__Fv:
    lis r23, GPRBackup@ha
    addi r23, r23, GPRBackup@l
    addi r23, r23, 0x5C
    blr

.global restGPR24__Fv
restGPR24__Fv:
    lis r24, GPRBackup@ha
    addi r24, r24, GPRBackup@l
    addi r24, r24, 0x60
    blr

.global restGPR25__Fv
restGPR25__Fv:
    lis r25, GPRBackup@ha
    addi r25, r25, GPRBackup@l
    addi r25, r25, 0x64
    blr

.global restGPR26__Fv
restGPR26__Fv:
    lis r26, GPRBackup@ha
    addi r26, r26, GPRBackup@l
    addi r26, r26, 0x68
    blr

.global restGPR27__Fv
restGPR27__Fv:
    lis r27, GPRBackup@ha
    addi r27, r27, GPRBackup@l
    addi r27, r27, 0x6C
    blr

.global restGPR28__Fv
restGPR28__Fv:
    lis r28, GPRBackup@ha
    addi r28, r28, GPRBackup@l
    addi r28, r28, 0x70
    blr

.global restGPR29__Fv
restGPR29__Fv:
    lis r29, GPRBackup@ha
    addi r29, r29, GPRBackup@l
    addi r29, r29, 0x74
    blr

.global restGPR30__Fv
restGPR30__Fv:
    lis r30, GPRBackup@ha
    addi r30, r30, GPRBackup@l
    addi r30, r30, 0x78
    blr

.global restGPR31__Fv
restGPR31__Fv:
    lis r31, GPRBackup@ha
    addi r31, r31, GPRBackup@l
    addi r31, r31, 0x7C
    blr