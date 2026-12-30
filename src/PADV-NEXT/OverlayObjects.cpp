#include "PADV-NEXT/OverlayObjects.h"
#include "PADV-NEXT/math.hpp"

//Friendly reminder that Verify() is called once before execution, by ExecMng,
//and once after the Core Execute function has been executed. This is done so that invalidation has immediate effect and may change in the future.

OverlayObjectBase::OverlayObjectBase(mVec2_c pos, mVec2_c scale, u16 OverlayedActorID) : OVERLAYED_ACTOR(OverlayedActorID)
{
    mPos = pos;
    mScale = scale;
    mDelayedDelete = false;
    int freeSlot = FindNextFreeArrayEntry((void **)Context.mOverlayObjects, MAX_OVERLAYOBJECTS);
    if (freeSlot != 0xFFFF)
    {
        mAssignedSlot = freeSlot;
        Context.mOverlayObjects[freeSlot] = this;
    }
    else
        mAssignedSlot = -1;
}

OverlayObjectBase::~OverlayObjectBase()
{
    if (mAssignedSlot != -1)
        Context.mOverlayObjects[mAssignedSlot] = NULL;
}

bool OverlayObjectBase::Verify()
{
    if (mAssignedSlot == -1 || mDelayedDelete || !Context.mIsStageLoaded)
    {
        delete this;
        return false;
    }
    return true;
}

//OverlayObjectBase Inheritors Section
//Class list: dItemPlacer_c, dDetectionField
dItemPlacer_c::dItemPlacer_c(mVec2_c pos, mVec2_c scale, bool shouldDelete, u32 settings, u8 quantity, u16 OverlayedActorID) : OverlayObjectBase(pos, scale, OverlayedActorID), scrollOutRect(8,8,8,8) {
    mShouldDeletePostSpawn = shouldDelete;
    mShouldSpawn = false;
    mSettings = settings;
    mQuantity = quantity;

    float yst = (scale.y * 16);
    if(this->OVERLAYED_ACTOR == (u16)DUMMY_DOOR_CHILD)
        yst += 24;
    mPos.y += yst;
}

void dItemPlacer_c::Execute() {
    if(!mShouldSpawn) goto end;
    //OSReport("ItemPlacer running\n");
    if(CheckCanSpawn()) {
        Spawned = dActor_c::construct(EN_ITEM, mSettings, &PromoteVec(mPos), &mAng3_c::Zero, 0); 
        mQuantity--;
        if(mShouldDeletePostSpawn) mDelayedDelete = true;
    }
    end: Verify();
    return;
}

void* dItemPlacer_c::OnTriggerEvent() {
    mShouldSpawn = true;
    //OSReport("dItemPlacer_c: Trigger Event Recieved\n");
}

bool dItemPlacer_c::CheckCanSpawn() {
    bool previousIsGone = (Spawned == NULL); 
    bool vanillaCheckSuccess = true;
    //Gonna disect the ops cuz my brain is shitting itself :sob:
    if(!previousIsGone) {
        u16 objIdent = *(u16*)GetMemberFromOffset(Spawned, 0xC);
        //OSReport("Identifier is %p\n", objIdent);
        if(objIdent == EN_ITEM) return false; // Object still exists | Dont Clear
        previousIsGone = true;
        Spawned = NULL;
    }
    bool result = (mQuantity > 0 && mShouldSpawn && previousIsGone && vanillaCheckSuccess);
    //if(!result) OSReport("Conds: %i, %i, %i, %i\n", mQuantity, mShouldSpawn, previousIsGone, vanillaCheckSuccess);
    return result;
}

void dItemPlacer_c::createFromParam(float x, float y, u32 param, u16 OverlayedActorID) {
    u8 Quantity = ((param & 0xF0000000) >> 28);
    bool shouldDelete = ((param & 0x0F000000) >> 24);
    u32 Settings = (param & 0x00FFFFFF);

    //OSReport("ItemPlacer has been placeth\n");
    new dItemPlacer_c(MakeVec2(x,y), MakeVec2(1,1), shouldDelete, Settings, Quantity, OverlayedActorID);
}

dDetectionField_c::dDetectionField_c(mVec2_c pos, mVec2_c scale, u16 OverlayedActorID) : OverlayObjectBase(pos, scale, OverlayedActorID)
{
    mIsDirty = true;
}

Rect2D dDetectionField_c::genAndStoreRect()
{
    Rect2D out = Rect2D(
        mPos.x - (mScale.x / 2),
        mPos.y - (mScale.y / 2),
        mPos.x + (mScale.x / 2),
        mPos.y + (mScale.y / 2));
    mRect = out;

    mIsDirty = false;

    return out;
}

bool dDetectionField_c::CheckOverlap(mVec2_c pos)
{
    static const Rect2D Zero = Rect2D(0, 0, 0, 0);
    if (mRect == Zero || mIsDirty)
        genAndStoreRect();
    return pos.x >= mRect.x &&
           pos.x <= mRect.z &&
           pos.y >= mRect.y &&
           pos.y <= mRect.w;
}

//OverlayObjectBase End; dDetectionField_c Inheritors Section

// mVec2_c Rect is now *32 scaled, to avoid manual math lol (32 cuz both sides)
dBlower_c::dBlower_c(mVec3_c pos, mVec2_c rect, mVec2_c intensity, u16 OverlayedActorID) : dDetectionField_c(mVec2_c(pos.x, pos.y), mVec2_c(rect.x * 32, rect.y * 32), OverlayedActorID), mEff(mEf::effect_c())
{
    mIntensity = intensity;
    static const float effectScaleFix = 0.15625f;
    mVec3_c effectScale = mVec3_c(rect.x + (effectScaleFix * rect.x), rect.y, 1);
    mVec3_c effectPos = mVec3_c(mPos.x, mPos.y - (mScale.y / 2), -6500.f);
    mEff.createEffect(getEffectName(), 0, &effectPos, &mAng3_c::Zero, &effectScale);
    Verify();
}

void dBlower_c::Execute()
{
    dActor_c *forceBuff[Capacity] = {NULL};
    for (int i = 0; i < 4; i++)
    {
        if (!Players[i])
            continue;
        if (CheckOverlap(MakeVec2(Players[i]->mPos.x, Players[i]->mPos.y)))
        {
            int freeSlot = FindNextFreeArrayEntry((void **)forceBuff, Capacity);
            if (freeSlot != 0xFFFF)
                forceBuff[freeSlot] = (dActor_c *)Players[i];
        }
    }
    Apply(forceBuff);
}

// Generates mVec2_c BL, mVec2_c TR and smashes them together into one struct
Rect2D dBlower_c::genAndStoreRect()
{
    mFrameIntensity = mIntensity / 60;
    Rect2D out = Rect2D(
        mPos.x - (mScale.x / 2),
        mPos.y - ((mScale.y / 2) * 1.5f),
        mPos.x + (mScale.x / 2),
        mPos.y + ((mScale.y / 2) * 1.95f));
    mRect = out;

    mIsDirty = false;

    return out;
}

void dBlower_c::Apply(dActor_c *obj[])
{
    if (!obj[0] || !Context.mIsStageLoaded)
        return;
    for (int i = 0; i < Capacity; i++)
    {
        bool isPlayer = false;
        if (!obj[i])
            return; // Since the Array fills from 0 onward without any spaces inbetween, just fuckin cancel shit if there is no more in the next slot
        if (i < 4 && obj[i] == Players[i])
        {
            isPlayer = true;
            if (Players[i]->mStateMgr.getStateID()->isEqual(dAcPy_c::StateID_SpinJump) || Players[i]->mStateMgr.getStateID()->isEqual(dAcPy_c::StateID_DemoFallDown))
                continue;
        }

        mVec2_c calc = mVec2_c(
            clampSymmetric(obj[i]->mSpeedF + mFrameIntensity.x, mIntensity.x),
            clampSymmetric(obj[i]->mSpeed.y + mFrameIntensity.y, mIntensity.y));
        if (isPlayer && CompareAgainstInput(WPAD_BUTTON_2, i))
        {
            calc.x = clampSymmetric(obj[i]->mSpeedF + (mFrameIntensity.x / 8), mIntensity.x);
            calc.y = clampSymmetric(obj[i]->mSpeed.y + mFrameIntensity.y, mIntensity.y / 3);
        }
        //OSReport("ID=%i,FX=%f,FY=%f\n", mAssignedSlot, calc.x, calc.y);
        if (mIntensity.x != 0)
            obj[i]->mSpeedF = calc.x;
        if (mIntensity.y != 0)
            obj[i]->mSpeed.y = calc.y;
        if (isPlayer && Players[i]->mStateMgr.getStateID()->isEqual(dAcPy_c::StateID_HipAttack))
            obj[i]->mSpeedF = 0;
    }
    return;
}

void dBlower_c::createFromParam(float x, float y, u32 mParam, u16 OverlayedActorID)
{
    if (x == 0 || y == 0)
        return;
    char xs = (mParam & 0xFF000000) >> 24, ys = (mParam & 0x00FF0000) >> 16;
    char signX = ((mParam & 0x0000F000) >> 12), signY = ((mParam & 0x000000F0) >> 4);
    float intenX = (float)((mParam & 0x00000F00) >> 8), intenY = (float)(mParam & 0x0000000F);
    if (signX > 0)
        intenX = -intenX;
    if (signY > 0)
        intenY = -intenY;

    new dBlower_c(mVec3_c(x, y, 0), mVec2_c(abs(xs), abs(ys)), mVec2_c(intenX, intenY), OverlayedActorID);
}

void dPlayerModifier_c::Execute()
{
    mNewActorsBuffer[0] = NULL;
    mNewActorsBuffer[1] = NULL;
    mNewActorsBuffer[2] = NULL;
    mNewActorsBuffer[3] = NULL;

    for (int i = 0; i < 4; i++)
    {
        if (!Players[i])
            continue;
        
        int position = FindPointerInArray((void **)mActorBuffer, 4, Players[i]);

        int nextFreeSlotNew = FindNextFreeArrayEntry((void **)mNewActorsBuffer, 4);
        int nextFreeSlotMain = FindNextFreeArrayEntry((void **)mActorBuffer, 4);

        bool isInTheRange = CheckOverlap(mVec2_c(Players[i]->mPos.x, Players[i]->mPos.y));

        if (isInTheRange)
        {
            if (position == 0xFFFF)
            {
                if (nextFreeSlotNew != 0xFFFF)
                    mNewActorsBuffer[nextFreeSlotNew] = Players[i];
            }
            if (nextFreeSlotMain != 0xFFFF)
                mActorBuffer[nextFreeSlotMain] = Players[i];
        }
        else if(position != 0xFFFF)
        {
            mActorBuffer[position] = NULL;
        }
    }
    Apply(mNewActorsBuffer);
}

void dPlayerModifier_c::Apply(dActor_c *obj[])
{
    for (int i = 0; i < 4; i++)
    {
        if (mActorBuffer[i] && mForce)
        {
            *GetPlayerPowerState((dAcPy_c *)mActorBuffer[i]) = mPowerup;
            SetActorCollisionLayer(mActorBuffer[i], mLayer);
        }
        if (obj[i])
        {
            *GetPlayerPowerState((dAcPy_c *)obj[i]) = mPowerup;
            SetActorCollisionLayer(obj[i], mLayer);
        }
    }
}

void dPlayerModifier_c::createFromParam(float x, float y, u32 param, u16 OverlayedActorID)
{
    char xs = ((param & 0xF0000000) >> 28), ys = ((param & 0x0F000000) >> 24);
    x -= 8;
    
    dPlayerModifier_c *pMod = new dPlayerModifier_c(x, y, xs, ys, OverlayedActorID);

    char actorSelect = ((param & 0x00F00000) >> 20), powerSelect = ((param & 0x000F0000) >> 16), layerSelect = ((param & 0x0000F000) >> 12);
    bool force = (param & 0x0000000F);
    pMod->mForce = force;
    pMod->mLayer = (LAYER_e)layerSelect;
    pMod->mPowerup = (Powers)powerSelect;

    //Non-Implemented
    switch (actorSelect)
    {
    case 1:
        pMod->mSpawn = EN_ITEM;
        pMod->mSpawnSettings = 0x000000F9;
        break;
    case 2:
        pMod->mSpawn = YOSHI;
        pMod->mSpawnSettings = 0x0;
        break;
    case 3:
        pMod->mSpawn = BROS_FIREBALL;
        pMod->mSpawnSettings = 0x0;
        break;

    default:
        pMod->mSpawn = (Actors)-1;
    }
}

dPlayerModifier_c::dPlayerModifier_c(float x, float y, u8 xs, u8 ys, u16 OverlayedActorID) : dDetectionField_c(mVec2_c(x, y), mVec2_c(xs * 32, ys * 32), OverlayedActorID), LUC(), RUC(), LDC(), RDC()
{
    mIsDirty = true;
    mActorBuffer[0] = NULL;
    mActorBuffer[1] = NULL;
    mActorBuffer[2] = NULL;
    mActorBuffer[3] = NULL;
    Verify();
}

//This line of code, makes a beautifiul effect appear, use with CallSpacer(30)
//SpawnEffect("Wm_bs_kameckmagic", 0, &this->pos, &r, &MakeVec(this->aoeX / 32, this->aoeY / 64, 1));
Rect2D dPlayerModifier_c::genAndStoreRect()
{
    Rect2D out = dDetectionField_c::genAndStoreRect();
    static const mVec3_c one = mVec3_c(1,1,1);

    LUC.createEffect(getEffectName(), 0, &mVec3_c(out.x, out.y, 9000), &mAng3_c::Zero, &one);
    LDC.createEffect(getEffectName(), 0, &mVec3_c(out.x, out.w, 9000), &mAng3_c::Zero, &one);
    RUC.createEffect(getEffectName(), 0, &mVec3_c(out.z, out.y, 9000), &mAng3_c::Zero, &one);
    RDC.createEffect(getEffectName(), 0, &mVec3_c(out.z, out.w, 9000), &mAng3_c::Zero, &one);
    mIsDirty = false;
    return out;
}

dTrigger_c::dTrigger_c(mVec2_c pos, mVec2_c scale, OverlayObjectBase** target, u16 OverlayedActorID) : dDetectionField_c(pos, scale, OverlayedActorID) {
    mPos = pos;
    mScale = scale;
    mTarget = target;
}

void dTrigger_c::Execute() {
    if(!mIsActive) return;
    if(!mTarget) { mDelayedDelete = true; goto end; }
    if(!*mTarget) goto end;
    OverlayObjectBase* triggerOut = *mTarget;
    for(int i = 0; i < 4; i++) {
        if(!Players[i]) continue;
        if(CheckOverlap(DemoteVec(Players[i]->mPos))) {
            triggerOut->OnTriggerEvent();
            if(!mDontDelete) mDelayedDelete = true;
        }
    }
    end:
    Verify();
}

void dTrigger_c::createFromParam(float x, float y, u32 param, u16 OverlayedActorID) {
    float xs = (((param & 0xF0000000) >> 28) + (((param & 0x0F000000) >> 24) / 10)) * 32;
    float ys = (((param & 0x00F00000) >> 20) + (((param & 0x000F0000) >> 16) / 10)) * 32;
    bool dontDestroy = ((param & 0x0000F000) >> 12) > 0;
    bool isActiveOnStart = ((param & 0x00000F00) >> 8) > 0;
    u32 tRaw = (param & 0x000000FF);
    OverlayObjectBase** target = &Context.mOverlayObjects[tRaw];
    dTrigger_c* out = new dTrigger_c(MakeVec2(x,y), MakeVec2(xs,ys), target, OverlayedActorID);
    out->mIsActive = isActiveOnStart;
    out->mDontDelete = dontDestroy;
    OSReport("Trigger has been spawned, targetSlot: %i, %p\n", tRaw, target);
}
//dDetectionField_c End

// Literal Inlines | These are all the lines i could just make a single line, They will likely not be orderer after a while :sob:
void OverlayObjectBase::Execute() { this->Verify(); }
void* OverlayObjectBase::OnTriggerEvent() { OSReport("Generic Trigger Event\n"); }

bool dItemPlacer_c::Verify() { return OverlayObjectBase::Verify(); }
dItemPlacer_c::~dItemPlacer_c() {}

bool dTrigger_c::CheckOverlap(mVec2_c pos) { return dDetectionField_c::CheckOverlap(pos); }
Rect2D dTrigger_c::genAndStoreRect() { return dDetectionField_c::genAndStoreRect(); }
bool dTrigger_c::Verify() { return dDetectionField_c::Verify(); }
void* dTrigger_c::OnTriggerEvent() { mIsActive = !mIsActive; OSReport("Trigger->Trigger Event\n"); return (void*)mIsActive; };
dTrigger_c::~dTrigger_c() {}

void dDetectionField_c::Execute() { this->Verify(); }
void dDetectionField_c::Apply(dActor_c *obj[]) {}
bool dDetectionField_c::Verify() { return OverlayObjectBase::Verify(); }
void* dDetectionField_c::OnTriggerEvent() { return NULL; }
dDetectionField_c::~dDetectionField_c() {}

bool dBlower_c::Verify() { return dDetectionField_c::Verify(); }
bool dBlower_c::CheckOverlap(mVec2_c pos) { return dDetectionField_c::CheckOverlap(pos); }
const char *dBlower_c::getEffectName() { return "Wm_ob_stream"; }
void* dBlower_c::OnTriggerEvent() { return NULL; }
dBlower_c::~dBlower_c() {}

bool dPlayerModifier_c::Verify() { return dDetectionField_c::Verify(); }
bool dPlayerModifier_c::CheckOverlap(mVec2_c pos) { return dDetectionField_c::CheckOverlap(pos); }
const char *dPlayerModifier_c::getEffectName() { return "Wm_en_bubble"; }
void* dPlayerModifier_c::OnTriggerEvent() { return NULL; }
dPlayerModifier_c::~dPlayerModifier_c() {}