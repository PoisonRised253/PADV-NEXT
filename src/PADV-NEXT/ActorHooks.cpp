#include "PADV-NEXT/ActorHooks.hpp"
//This is to be used for per-actor-per-function hooks in hot to semi-hot functions
//More Specifically Functions which you wish to conditionally exchange for another, using logic.
//I realize this can be achieved via livepatch, however, that feels cheap and flimsy.
//I want something that can just be there statically, if you decide to apply it at that time.
//Works similarly to KM Hook + RE, but provides a public interface for the toggling,
//but also provides the advantage of per-runtime-eval decision

//saveGPR specifics:
//Contains: r0-r31+LR
//Functions as an array, note that saveAllGPRs() will override the last buffer.
//Single Object extraction can be achieved via getGPRFromBackup(), returns void**
//Reinserting r1-r31 (non-range, specific int) can be achieved by restGPR(<3-31>) and restSP() and restRTOC
//A total restore can be achieved by restAllGPRs(), this will NOT set LR.

//blAbsolute: Overwrites r3='this'(from any available source) and r4 destinationAbsoluteAddress
//uses bctrl and therefore temporarily replaces the ctr, which it does however restore after returning from the jump.
//This is for-loop proof and should never cause issues, unless a nintendo vanilla function,
//for some god aweful reason decides that it is allowed to write in YOUR STACK FRAME. Fuck you nintendo :(

bool ActorHookState[HOOKS_SIZE] = {true};

ext void BlooperNannySpawnChildren(dActor_c* ptr, int iter) {
    OSReport("Found Me at: %p\n", FindMe());
    dActor_c* injected = NULL;
    int id = EN_ITEM;
    int settings = 0xF9;
    mVec3_c pos = ptr->mPos;
    injected = dActor_c::construct(id, settings, &pos, &mAng3_c::Zero, 0);
    daBlooperNanny_c* thisButNotReallyThisButKindaThis = (daBlooperNanny_c*)ptr;
    *thisButNotReallyThisButKindaThis->getChildHandle(iter) = *(u32*)injected;

    return;
}

kmCallDefCpp(0x809a91c0, void, register void* ptr, register void* iter) {
    saveAllGPRs();
    if(ActorHookState[0]) {
        asm("mr ptr, r28");
        asm("mr iter, r31");
        BlooperNannySpawnChildren((dActor_c*)ptr, (int)iter);
        return;
    }
    else {
        restAllGPRs();
        blAbsolute(*(void**)getGPRFromBackup(3), 0x809a8ec0);
    }
}