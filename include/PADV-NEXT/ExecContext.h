#ifndef PADV_EXEC_CTX
#define PADV_EXEC_CTX
#include "PADV-NEXT/defines.h"
#include "PADV-NEXT/OverlayObjects.h"

extern class OverlayObjectBase;

struct ExecutionContext {
    ExecPhase mCurrentPhase;
    ResetPhase mLastResetPhase;
    MovementModifier mCurrentMoveMod;

    bool mIsInitialized;
    bool mIsStageLoaded;
    bool mHasEnteredStageManual;
    bool mIsLastResetOver;
    bool mActorHookState[HOOKS_SIZE];

    u8 mFrameTimer; //Can be 60 at most, technically should cap at 59.94 but fuck allat

    dActor_c* mDeathMushroomVictim;
    OverlayObjectBase* mOverlayObjects[MAX_OVERLAYOBJECTS];
    PhysicsOverride* mPhysicsOverrides[PLAYER_COUNT];
};

extern ExecutionContext Context;

#endif 