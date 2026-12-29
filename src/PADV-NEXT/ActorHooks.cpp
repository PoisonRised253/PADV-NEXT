#include "PADV-NEXT/ActorHooks.hpp"
//This Technical Documentation has been de-nerdified in hopes of making normal people understand it. This means to convey these ideas, i am only half-accurate, to get the point across without explaining 30 rules.
//The '[i*,<TextHere>]' Informs you that this sentence is supposed to start with "In Laymans' terms" in place of the 'i*' and clear up the explaination further for people who do not infact know all of the things about Computing.
//Also this is a joke i stole form Portal 1. Glados says "In Laymans' Terms, Speedy thing goes in, Speedy thing comes out."

//This is to be used for per-actor-per-function hooks in hot to semi-hot functions [i*, things that run relatively often, and are part of an entity such as goombas]
//More Specifically Functions which you wish to conditionally exchange for another, using logic. [i*, if setting is true, make run different code]
//I realize this can be achieved via livepatch, however, that feels cheap and flimsy.
//I want something that can just be there statically, if you decide to apply it at that time. 
//Works similarly to KM Hook + RE, but provides a public interface for the toggling, 
//but also provides the advantage of per-runtime-eval decision. [i*, basically a thing where you tell code to go to your code, but with a condition, as opposed to "Kamek Patches", which are static-only versions of this.]

//saveGPR specifics:
//Contains: r0-r31+LR [i*, r* refers to "CPU Registers", imagine a little box of 32 numbers that are 0 or 1. Thats your register. It can hold any 32-bit long variable (Except floats lol [i*, Floats are numbers that have decimal points, such as 0.125 or 0.253124232. They have a limited length and get less precise the further out from 0 you go])]
//Functions as an array, note that saveAllGPRs() will override the last buffer. [i*, We put all the registers into memory, so we can use their contents on their own in C++, overwriting the buffer meaning that the last backup of our GPRs [i*, GPRs refer to Non-Float-holding registers, and a few other specific ones] will be wiped out entirely, and replaced with the new set.]
//Single Object extraction can be achieved via getGPRFromBackup(), returns void** [i*, We can get the value of one specific GPR from our backup, by using that function. Thats pretty much all you gotta know for this one]
//Reinserting r1-r31 (non-range, specific int) can be achieved by restGPR(<3-31>) and restSP() and restRTOC [i* Takes one specific register and shoves it from our backup into the CPU]
//A total restore can be achieved by restAllGPRs(), this will NOT set LR. [i*, short for reset, takes our backup, and shoves it back into the CPU registers, overwriting them reguardless of their contents. However the Special Register called "Link-Register" or "LR" for short, will NOT be reinserted into the CPU, because that will make things blow up.]

//blAbsolute: Overwrites r3='this'(from any available source) and r4 destinationAbsoluteAddress [i* Its like jumping 10 meters when the hardware can only jump 5 meters by traditional means (branch instructions [i*, instructions which cause the CPU to jump elsewhere, but there's a maximum range :( ])]
//uses bctrl and therefore temporarily replaces the ctr, which it does however restore after returning from the jump. [Special register CTR, or "Counter Register" i believe, is temporarily replaced with our destination, but later restored upon returning.]
//This is for-loop proof and should never cause issues, 
//unless a nintendo vanilla function, 
//for some god aweful reason decides that it is allowed to write in YOUR STACK FRAME. Fuck you nintendo :( [i*, A Nintendo function decided to overwrite my LR backup :( ]
//Anyone who read the entire thing, i respect the fuck outa you :sob:

bool ActorHookState[HOOKS_SIZE] = {true};

ext void OnBlooperNannySpawnChildren(dActor_c* ptr, int iter) {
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
        OnBlooperNannySpawnChildren((dActor_c*)ptr, (int)iter);
        return;
    }
    else {
        restAllGPRs();
        blAbsolute(*(void**)getGPRFromBackup(3), 0x809a8ec0);
    }
}