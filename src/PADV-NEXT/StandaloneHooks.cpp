#include "PADV-NEXT/defines.h"

#ifdef OLD_FPP
ext volatile void FallPlatformPatch()
{
    asm("rlwinm r0, r0, 12, 0, 3");
    asm("srwi r0, r0, 28");
    asm("cmpwi r0, 0\n beq+ zero");
    asm("cmpwi r0, 1\n beq+ one");
    asm("cmpwi r0, 2\n beq- two");
    asm("cmpwi r0, 3\n beq- three");
    asm("b zero");

    asm("zero:\n lfs f1, 0x0028(r4)\n lfs f0, 0x002C(r4)\n stfs f2, 0xF4(r3)\n stfs f1, 0xF8(r3)\n stfs f2, 0xFC(r3)\nstfs	f0, 0x114(r3)\n blr");
    asm("one:\n lis	r4, 0x8096\naddi r4, r4, 28668\nlfs	f0, 0x0010(r4)\nstfs f0, 0x00F8(r3)\nstfs f2, 0x00F4(r3)\nstfs f2, 0x00FC(r3)\nlfs f0, 0x000C(r4)\nstfs	f0, 0x0114(r3)\n blr");
    asm("two:\n lfs f1, 0x0028(r4)\n fneg f1, f1\nlfs f0, 0x002C(r4)\n stfs f2, 0xF4(r3)\n stfs f1, 0xF8(r3)\n stfs f2, 0xFC(r3)\nstfs f0, 0x114(r3)\n blr");
    asm("three:\n lis r4, 0x8096\naddi r4, r4, 28668\nlfs f0, 0x0010(r4)\nfneg f0, f0\nstfs f0, 0x00F8(r3)\nstfs f2, 0x00F4(r3)\nstfs f2, 0x00FC(r3)\nlfs f0, 0x000C(r4)\nstfs f0, 0x0114(r3)\n blr");
}
#else
ext volatile void FallPlatformPatch() {
    register void* base = &DAT_FALLPLATFORMSPEEDA;
    register float clipBugFixQuestionmark = 2.f;
    asm("rlwinm r0, r0, 12, 0, 3");
    asm("srwi r0, r0, 28");
    
    asm("cmpwi r0, 0\n beq+ zero");
    asm("cmpwi r0, 1\n beq+ one");
    asm("cmpwi r0, 2\n beq- two");
    asm("cmpwi r0, 3\n beq- three");
    asm("b zero");

    asm("zero: lfs f1, 0x0028(base)\n lfs f0, 0x002C(base)\n stfs f2, 0xF4(r3)\n stfs f1, 0xF8(r3)\n stfs f2, 0xFC(r3)\nstfs f0, 0x114(r3)\n blr");

    asm("one:");
    base = &DAT_FALLPLATFORMSPEEDB;
    asm("lfs f0, 0x0010(base)\nstfs f0, 0x00F8(r3)\nstfs f2, 0x00F4(r3)\nstfs f2, 0x00FC(r3)\nlfs f0, 0x000C(base)\nstfs f0, 0x0114(r3)\n blr");

    asm("two:\n lfs f1, 0x0028(base)\n fneg f1, f1\n fdivs f1, f1, clipBugFixQuestionmark\n lfs f0, 0x002C(base)\n stfs f2, 0xF4(r3)\n stfs f1, 0xF8(r3)\n stfs f2, 0xFC(r3)\nstfs f0, 0x114(r3)\n blr");

    asm("three:");
    base = &DAT_FALLPLATFORMSPEEDB;
    asm("lfs f0, 0x0010(base)\n fneg f0, f0\n stfs f0, 0x00F8(r3)\nstfs f2, 0x00F4(r3)\nstfs f2, 0x00FC(r3)\nlfs f0, 0x000C(base)\nstfs f0, 0x0114(r3)\n blr");
}
#endif

ext void DeathMushHandler(dAcPy_c *toucher)
{
    asm("lwz r25, +0x04(r31)\nandi. r25, r25, 0xFF\ncmpwi r25, 0xF9\n bne+ skip");
    Context.mDeathMushroomVictim = (dEn_c *)toucher;
    asm("skip:");
    return;
}

ext u32 GirderPatch(u32 buff, dActor_c* ac) {
    static float* up = (float*)&DAT_GIRDERUPSPEED;
    static float* down = (float*)&DAT_GIRDERDOWNSPEED;
    static const float defaultX = *up;
    static const float defaultY = *down;
    char speedUp = (ac->mParam & 0x00F00000) >> 20;
    char speedUpComma = (ac->mParam & 0x000F0000) >> 16;
    char speedDown = (ac->mParam & 0x0000F000) >> 12;
    char speedDownComma = (ac->mParam & 0x00000F00) >> 8;

    register float finalX = speedUp, finalY = -speedDown, finalXC = speedUpComma, finalYC = -speedDownComma;
    if(!speedUp && !speedUpComma) finalX = defaultX;
    if(!speedDown && !speedDownComma) finalY = defaultY;

    *up = finalX + (finalXC / 10.f);
    *down = finalY + (finalYC / 10.f);
    //The lines below are a Kamek2 specific fix that is required for unknown reasons.
    //In Short, the compiler would create a function which would loop forever, specifically in KM2,
    //because LR would for unknown reasons become 'actualLR - 0x4', which is what we in the business call "bad"
    #ifdef PADV_KM2
    asm("mflr r3");
    asm("addi r3, r3, 0x4");
    asm("mtlr r3");
    #endif
    return 1;
}


kmBranchDefCpp(0x80837a80, NULL, void, void) { FallPlatformPatch(); }

kmBranchDefCpp(0x80147600, NULL, void, dAcPy_c *player) { DeathMushHandler(player); }

kmBranchDefCpp(0x8083c43c, NULL, void, u32 buff, dActor_c* ac) { GirderPatch(buff, ac); };
