#ifndef PADV_UTILS
#define PADV_UTILS
#include "PADV-NEXT/defines.h"

ext bool GetAllInputs();
ext dGameKeyCore_c* CompareToInputs(int);
ext bool CompareAgainstInput(int mask, int controller);
ext bool GetPlayers();
ext dEn_c* GetNextOfType(Actors, void*);
ext int GetPowerupType(u32);
volatile void LivePatch(u32, void*);
ext void ModifyMovement(MovementModifier mode);
ext void NahFuckThat(bool);
//ext bool ObjectBoundCheck(mVec3_c, mVec3_c, mVec3_c);
//ext bool ObjectBoundCheck(mVec4_c boundsA, mVec4_c boundsB);
ext bool* isDemo(dAcPy_c*);
ext int *GetPlayerPowerState(dAcPy_c*);
ext int *checkGrounded(dAcPy_c*);
ext int *checkAllowedMoves(dAcPy_c*);
ext int *GetPlayerState(dAcPy_c*);
ext bool isPause();
ext void DisableItem(u32, u32);
ext u32 WrapNumber(u32 value, u32 min, u32 max);
ext void HandleHotkeys();
ext bool SetActorCollisionLayer(register dActor_c* actor, register char layer);
ext void SetActorCollisionLayer_Internal(register dActor_c* actor, register char layer);
ext void SetPlayerBecomeJesus(register dAcPy_c* actor, register bool state);
ext bool IsPlayerStateEqual(dAcPy_c* player, sFStateID_c<dAcPy_c> Comparitor);
ext void AntiBubble();
ext bool TryCreateOverlay(int OverlayObjectType, Actors OverlayedActorID);
ext void SetConveyerSpeed(dAcPy_c* player, float newSpeed);
ext bool DoesThisLevelAllowFlagPolesToBePlacedPleaseStopCrashingISwearToChrist();

int FindNextFreeArrayEntry(void* Arr[], int);
int FindPointerInArray(void* Arr[], int, void*);
#endif