#include "PADV-NEXT/Utils.h"

ext bool GetAllInputs() {
    dGameKey_c* keyBase = dGameKey_c::m_instance;
    if(!keyBase) return false;
    Inputs[0] = keyBase->mRemocon[0];
    Inputs[1] = keyBase->mRemocon[1];
    Inputs[2] = keyBase->mRemocon[2];
    Inputs[3] = keyBase->mRemocon[3];
    return true;
}

ext dGameKeyCore_c* CompareToInputs(const int mask) {
    if (Inputs[0] && (((Inputs[0]->mPrevHoldButtons & mask) == mask) || ((Inputs[0]->mPrevDownButtons & mask) == mask)))
        return Inputs[0];
    if (Inputs[1] && (((Inputs[1]->mPrevHoldButtons & mask) == mask) || ((Inputs[1]->mPrevDownButtons & mask) == mask)))
        return Inputs[1];
    if (Inputs[2] && (((Inputs[2]->mPrevHoldButtons & mask) == mask) || ((Inputs[2]->mPrevDownButtons & mask) == mask)))
        return Inputs[2];
    if (Inputs[3] && (((Inputs[3]->mPrevHoldButtons & mask) == mask) || ((Inputs[3]->mPrevDownButtons & mask) == mask)))
        return Inputs[3];

    return NULL;
}

ext bool CompareAgainstInput(int mask, int controller) {
    if(!Inputs[controller]) return false;
    return ((Inputs[controller]->mPrevHoldButtons & mask) == mask) || ((Inputs[controller]->mPrevDownButtons & mask) == mask);
}

ext bool GetPlayers()
{
    Players[0] = GetSpecificPlayerActor(0);
    Players[1] = GetSpecificPlayerActor(1);
    Players[2] = GetSpecificPlayerActor(2);
    Players[3] = GetSpecificPlayerActor(3);
    return Players[0];
}

ext dEn_c *GetNextOfType(Actors actorID, void* start) { return (dEn_c *)fManager_c::searchBaseByProfName(actorID, (fBase_c*)start); }

//Function converts Item-Setting into Powerup.
ext int GetPowerupType(u32 settings)
{
    u32 b = settings & 0xFF; // last two bits only
    switch (b)
    {
    case ITEM_MUSHROOM:
        return POWER_BIG;
    case ITEM_FIRE:
        return POWER_FIRE;
    case ITEM_ICE:
        return POWER_ICE;
    case ITEM_PENGUIN:
        return POWER_PENGUIN;
    case ITEM_PROPELLER:
        return POWER_PROPELLER;
    case ITEM_MINI:
        return POWER_MINI;
    case ITEM_STAR:
        return 0xFFFF; //I dont even have this one in the enum
    case ITEM_ONEUP:
        return 0xFFFF; //Actually i dont have this one either :sob:
    case ITEM_DEATHMUSH:
        return 0xFFFF; //this one just doesnt have an id outright as its my own
    default:
        return 0xFFFF;
    }
}

// Live-Patch
volatile void LivePatch(u32 newInstr, void *addr)
{
    *(u32*)addr = newInstr;
    DCFlushRange(addr, 4);
    ICInvalidateRange(addr, 4);
    #ifdef DEBUG_LP
    if (*addr != newInstr)
    {
        OSReport("LPIns Failure! Val: %p, At: %p\n", *addr, addr);
        return;
    }
    else
        OSReport("LPIns Success at: %p\n", addr);
    #endif

    return;
}

// Modes:
// 0 = Restore
// 1 = Disable Left
// 2 = Disable Right
// 3 = Disable Jump
// 4 = Inverse
// 5 = Maximum
ext void ModifyMovement(MovementModifier mode)
{
    if (mode == Context.mCurrentMoveMod)
        return;

    Context.mCurrentMoveMod = mode;
    switch(Context.mCurrentMoveMod) {
        case MOVE_NORMAL: {
            LivePatch(DEF_AUTOHOLDDOWN, &LP_AUTOHOLDDOWN);
            LivePatch(DEFAULT_SPEED_LEFT, &DAT_LEFTSPEED);
            LivePatch(DEFAULT_SPEED_RIGHT, &DAT_RIGHTSPEED);
            LivePatch(DEFAULT_SPEED_JUMP, &DAT_INITIALJUMPSPEED);
            break;
        }
        case MOVE_NOLEFT: {
            LivePatch(0, &DAT_LEFTSPEED);
            break;
        }
        case MOVE_NORIGHT: {
            LivePatch(0, &DAT_RIGHTSPEED);
            break;
        }
        case MOVE_NOLIFT: {
            LivePatch(0, &DAT_INITIALJUMPSPEED);
            break;
        }
        case MOVE_INVERSE: {
            LivePatch(DEFAULT_SPEED_LEFT, &DAT_RIGHTSPEED);
            LivePatch(DEFAULT_SPEED_RIGHT, &DAT_LEFTSPEED);
            break;
        }
        case MOVE_MAXIMIZE: {
            LivePatch(0xC6FFE000, &DAT_LEFTSPEED);
            LivePatch(0x46FFE000, &DAT_RIGHTSPEED);
            break;
        }
    }

    return;
}

// Triggers at L: 41, W: 1, A: 255, because funny!
// This will remove all instances of dAc_Py_c, which means the video game refuses to commit video game.
ext void NahFuckThat(bool delP1)
{
    if (delP1)
    {
        if (Players[0])
        {
            Players[0]->deleteActor(1);
            OSReport("NahFuckThat() ran. Which means a softlock, this is intentional, and Pretty Funny.\n");
#ifdef NO_MP
            OSReport("When this message appears, it likely means that you tried Playing with Multiple People.\n This is not supported in the current Build.");
#endif
        }
    }

    if (Players[1])
        Players[1]->deleteActor(1);
    if (Players[2])
        Players[2]->deleteActor(1);
    if (Players[3])
        Players[3]->deleteActor(1);

    return;
}

int FindNextFreeArrayEntry(void *arr[], int size)
{
    for (int i = 0; i < size; i++)
        if (arr[i] == NULL)
            return i;

    return 0xFFFF;
}

int FindPointerInArray(void *arr[], int size, void *ptr)
{
    for (int i = 0; i < size; i++)
        if (arr[i] == ptr)
            return i;

    return 0xFFFF;
}

ext bool *isDemo(dAcPy_c *player)               { return (bool*) GetMemberFromOffset(player, 0x1460); }
ext int *GetPlayerPowerState(dAcPy_c *player)   { return (int *) GetMemberFromOffset(player, 0x14E0); }
ext int *checkGrounded(dAcPy_c *player)         { return (int *) GetMemberFromOffset(player, 0x10D4); }
ext int *checkAllowedMoves(dAcPy_c *player)     { return (int *) GetMemberFromOffset(player, 0x10D8); }
ext int *GetPlayerState(dAcPy_c *player)        { return (int *) GetMemberFromOffset(player, 0x1478); }

ext bool isPause()
{
    PauseManager_c *instance = PauseManager_c::m_instance;
    if (!instance)
        return false;
    return (bool)*GetMemberFromOffset(instance, 0x4);
}

ext void DisableItem(u32 ItemID, u32 replaceWith)
{
    if(replaceWith == NULL) replaceWith = POWER_BIG;
    int *itm = NULL;
    for (int i = 0; i < 4; i++)
    {
        if (!Players[i])
            continue;
        itm = GetPlayerPowerState(Players[i]);
        if (*itm == ItemID)
            *itm = replaceWith;
    }
    return;
}

#ifdef DEBUG_PADV
ext void DumpPlayer(int which)
{
    if (!Players[which])
    {
        OSReport("DumpPlayer: Player %i does not Exist\n", which);
        return;
    }
    dBg_c *gm = dBg_c::m_bg_p;
    u16 x = ((u16)Players[which]->mPos.x) & 0xFFF0;
    u16 y = ((u16)(-Players[which]->mPos.y)) & 0xFFF0;
    y -= 16;
    u16 *NearestTiles[4] = {
            gm->__GetUnitPointer(x - 16, y, 0, NULL, NULL),
            gm->__GetUnitPointer(x + 16, y, 0, NULL, NULL),
            gm->__GetUnitPointer(x, y - 16, 0, NULL, NULL),
            gm->__GetUnitPointer(x, y + 16, 0, NULL, NULL)};

    OSReport(
        "\n--------------------------------------\n------Player %i Dump:------\n---Pointer: %p---\n---X: %f---\n---Y: %f---\n---Power: %p---\n---IsDemo: %i---\n---IsPause: %i---\n---IsGrounded: %i---\n---State: %p---\n---Level: %i---\n---World: %i---\n---Area: %i---\n\n------NearestTiles:------\n---Up: %p---\n---Down: %p---\n---Left: %p---\n---Right: %p---\n\n------Colliders: ------\n---mCc: %p---\n---mCc1: %p---\n---mAttCc1: %p---\n---mAttCc2: %p---\n---mAttCc3: %p---\n---mBc: %p---\n---mBgCtr: %p---\n--------------------------------------\n\n", 
        which,
        Players[which], 
        Players[which]->mPos.x, 
        Players[which]->mPos.y, 
        *GetPlayerPowerState(Players[which]), 
        *isDemo(Players[which]), 
        isPause(),
        (*checkGrounded(Players[which]) & 0x0000000F) == 1,
        *checkAllowedMoves(Players[which]), 
        dScStage_c::m_instance->mCurrCourse, 
        dScStage_c::m_instance->mCurrWorld, 
        dScStage_c::m_instance->mCurrAreaNo, 
        *NearestTiles[2], 
        *NearestTiles[3], 
        *NearestTiles[0], 
        *NearestTiles[1],
        &Players[which]->mCc,
        &Players[which]->mCc1,
        &Players[which]->mAttCc1,
        &Players[which]->mAttCc2,
        &Players[which]->mAttCc3,
        &Players[which]->mBc,
        &Players[which]->mpDokanBgCtr
    );

    return;
}
#endif

ext void HandleHotkeys()
{
    if (!Players[0])
        return;
#ifdef DEBUG_PADV
    for(int i = 0; i < 4; i++) {
        const int dumpPlayer = WPAD_BUTTON_B | WPAD_BUTTON_1;
        bool active = CompareAgainstInput(dumpPlayer, i);
        if(active)
        {
            DumpPlayer(i);
        }
    }

#ifdef DEBUG_BALLS
    if (CallSpacer(15))
        FondleBalls();
#endif

#ifdef DEBUG_EXPERIMENTS_
    if (!CallSpacer(6))
        return;
    static const mVec3_c pos = MakeVec(1486, -475, 3000);
    static int selected = 0;
    const int spawnActor = WPAD_A | WPAD_ONE;
    if ((btns & spawnActor) == spawnActor)
    {
        OSReport("Spawning: %i\n", selected);
        dStageActor_c *spawned = CreateActor(selected, 0, pos, 0, 0);
        if (spawned)
            OSReport("Spawned %i at %p", selected, spawned);
    }

    const int changeActorUP = WPAD_A | WPAD_UP;
    const int changeActorDOWN = WPAD_A | WPAD_DOWN;
    if ((btns & changeActorUP) == changeActorUP)
    {
        selected++;
        OSReport("Selected is now: %i\n", selected);
    }
    if ((btns & changeActorDOWN) == changeActorDOWN)
    {
        selected--;
        OSReport("Selected is now: %i\n", selected);
    }

#endif
#endif
    return;
}

ext bool SetActorCollisionLayer(register dActor_c* actor, register char layer) {
    if(!actor) return;
    if(dBg_c::m_bg_p->CheckExistLayer(layer)) {
        SetActorCollisionLayer_Internal(actor, layer);
    }

    return false;
}

ext void SetActorCollisionLayer_Internal(register dActor_c* actor, register char layer) {asm("stb layer, 0x38F(actor)\n li r3, 1\n blr");}

ext void SetPlayerBecomeJesus(register dAcPy_c* actor, register bool state) {
    asm("cmpwi r4, 1\n beq enable");
    asm("li r4, 0\nb commit");
    asm("enable:\n li r4, 2");
    asm("commit:\n stw r4, 0x102C(r3)\nblr");
}

ext bool IsPlayerStateEqual(dAcPy_c* player, sFStateID_c<dAcPy_c> Comparitor) {
    //return *GetPlayerState(player) == Comparitor.number(); //Appearently, this is the StateOld. Meaning this is actually onPostState... atleast somewhat
    return player->mStateMgr.getStateID()->isEqual(Comparitor);
}

/*ext dEn_c *GetNearestPlayer(mVec3_c relativeTo)
{
    dEn_c *Winner = NULL;
    float bestDist = 1000.f;

    for (int i = 0; i < 4; i++)
    {
        if (!Players[i])
            continue;
        Vec2 res = DistSq(relativeTo, Players[i]->pos);
        float current = res.x + res.y;
        if (current < bestDist && current > 0.0125f)
        {
            bestDist = current;
            Winner = (dEn_c *)Players[i];
        }
    }

    return Winner;
}*/

ext u32 WrapNumber(u32 value, u32 min, u32 max)
{
    if (value >= max)
        value = min;
    else if (value <= min)
        value = max;
    return value;
}

//This was made, so that opting out is not an option.
//When i grew up on this game, my sister would often Nope Out of playing some specific levels
//So in return, i made this. Bubbling is now basically a teleport, not an exit.
ext void AntiBubble()
{
    for (int i = 0; i < 4; i++)
    {
        if (!Players[i])
            continue;
        if (!IsPlayerStateEqual(Players[i], dAcPy_c::StateID_Balloon))
            continue;
        #ifdef PADV_ANTIBUBBLE_LEGACY
        dAcPy_c *p = Players[clamp<int>(i - 1, 0, 3)];
        dAcPy_c *p2 = Players[clamp<int>(i + 1, 0, 3)];

        if (i > 0 && p && !p->mStateMgr.getStateID()->isEqual(dAcPy_c::StateID_Balloon))
        {
            Players[i]->mPos = VecAdd(p->mPos, MakeVec(0, 8.f, 0));
        }
        else if (p2 && !p2->mStateMgr.getStateID()->isEqual(dAcPy_c::StateID_Balloon))
        {
            Players[i]->mPos = VecAdd(p2->mPos, MakeVec(0, 8.f, 0));
        }
        #else
        mVec2_c discard;
        dAcPy_c* target = Players[i]->searchNearPlayer(discard);
        if(target && !IsPlayerStateEqual(target, dAcPy_c::StateID_Balloon) && !IsPlayerStateEqual(target, dAcPy_c::StateID_DemoFallDown))
            Players[i]->mPos = VecAdd(target->mPos, mVec3_c(0, 8, 0));
        #endif

        //Common
        dEn_c *bubble = GetNextOfType(EN_HATENA_BALLOON, NULL);
        if (!bubble)
            continue;
        bubble->mVisible = false;
        bubble->mPos = Players[i]->mPos;
    }
    return;
}

//Intended usage: To be paired with CallSpacer(), the higher the better, since we have at most 4 lookups.
//Unless a visual element is spawned along side the item, use of CallSpacer(60) should be standard.
ext bool TryCreateOverlay(int OverlayObjectType, Actors OverlayedActorID) {
    if(!Context.mIsLastResetOver) return;
    dActor_c *obj = GetNextOfType(OverlayedActorID, NULL);
    int config = 0;
    if(!obj) return false; //Early exit YAYY, point is basically just "if no single instance, we no do work now."
    for(int i = 0; i < 4; i++) {
        config = obj->mParam;
        if(config != 0) break;
        obj = GetNextOfType(OverlayedActorID, obj);
        if(!obj) return false;
    }
    
    mVec3_c newPos = obj->mPos;
    OSReport("Position=%f,%f\n", newPos.x, newPos.y);

    switch(OverlayObjectType) {
        case 1: dBlower_c::createFromParam(newPos.x, newPos.y, config, OverlayedActorID); break;
        case 2: dPlayerModifier_c::createFromParam(newPos.x, newPos.y, config, OverlayedActorID); break;
        case 3: dItemPlacer_c::createFromParam(newPos.x, newPos.y, config, OverlayedActorID); break;
        case 4: dTrigger_c::createFromParam(newPos.x, newPos.y, config, OverlayedActorID); break;
        default: return false;
    }

    obj->deleteRequest();
    return true;
}

//Vanilla Conveyer Speeds: 0,5 for Slow, 1 for fast, Negate for leftwards
ext void SetConveyerSpeed(dAcPy_c* player, float newSpeed) {
    *(float*)GetMemberFromOffset(player, 0x10C4) = newSpeed;
    return;
}

//This really is not used, but its a peice of PADV history and it needs to remain.
//Also i know this is a VERY WILDLY incorrect way to ask wether a flagpole can be placed, but again, this is purely for Legacy Honoring
//The Appropriate way would be asking the engine wether the flagpole res files are loaded
ext bool DoesThisLevelAllowFlagPolesToBePlacedPleaseStopCrashingISwearToChrist() {
    if(!dScStage_c::m_instance) return false;
    int lvlID = dScStage_c::m_instance->mCurrCourse;
    switch(lvlID) {
        case STAGE_CANNON: goto nuh;
        case STAGE_CASTLE: goto nuh;
        case STAGE_CASTLE_2: goto nuh;
        case STAGE_DOOMSHIP: goto nuh;
        case STAGE_TOWER: goto nuh;
        case STAGE_TOWER_2: goto nuh;
        case STAGE_ENEMY: goto nuh;
        case STAGE_ENEMY_2: goto nuh;
        case STAGE_ENEMY_3: goto nuh;
        case STAGE_KINOKO_HOUSE: goto nuh;
        case STAGE_KINOKO_HOUSE_2: goto nuh;
        case STAGE_KINOKO_HOUSE_3: goto nuh;
        case STAGE_KINOKO_HOUSE_4: goto nuh;
        case STAGE_KINOKO_HOUSE_5: goto nuh;
        case STAGE_KINOKO_HOUSE_6: goto nuh;
        case STAGE_KINOKO_HOUSE_7: goto nuh;
        default: goto yuh;
    }
    
    yuh: return true;
    nuh: return false;
}

#ifdef DEBUG_BALLS
#include "daEnemies_c.h"

ext void FondleBalls()
{
    static u32 inputCounter = 0;
    static bool staticness = false;
    const int maskUp = WPAD_UP | WPAD_A;
    const int maskDown = WPAD_DOWN | WPAD_A;
    u32 btn = GetActiveRemocon()->heldButtons;
    daLemmyBall_c *ball = (daLemmyBall_c *)GetNextOfType(EN_BOUNCE_BALL, false);
    if (!ball)
        daLemmyBall_c *ball = (daLemmyBall_c *)GetNextOfType(EN_BOUNCE_BALL, true);
    if (!btn || !ball)
    {
        return;
    }

    if ((btn & maskUp) == maskUp)
        inputCounter++;
    else if ((btn & maskDown) == maskDown)
        inputCounter--;
    else if (btn & WPAD_B)
    {
        ball->setStatic(!staticness);
        staticness = !staticness;
    }
    else
        return;

    inputCounter = clamp((int)inputCounter, 0, 7);
    ball->setHitbox(inputCounter);
    OSReport("BallSizer() State: %i\n", inputCounter);
    return;
}
#endif