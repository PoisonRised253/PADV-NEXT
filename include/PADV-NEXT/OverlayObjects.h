#ifndef PADV_OBJECTS
#define PADV_OBJECTS
#include "PADV-NEXT/defines.h"
#include <game/mLib/m_effect.hpp>
extern int FrameTimer;

class OverlayObjectBase {
    protected:
    const u16 OVERLAYED_ACTOR;
    mVec2_c mPos;
    mVec2_c mScale;
    int mAssignedSlot;

    public:
    bool mDelayedDelete;
    virtual void Execute();
    virtual bool Verify();
    virtual void* OnTriggerEvent();

    OverlayObjectBase(mVec2_c pos, mVec2_c scale, u16 OverlayedActorID);
    virtual ~OverlayObjectBase();
};

class dItemPlacer_c : public OverlayObjectBase {
    private:
    const sRangeDataF scrollOutRect;

    public:
    u32 mSettings;
    u8 mQuantity;
    bool mShouldSpawn;
    bool mShouldDeletePostSpawn;
    dActor_c* Spawned;

    void Execute();
    bool Verify();
    void* OnTriggerEvent();
    bool CheckCanSpawn();

    static void createFromParam(float x, float y, u32 param, u16 OverlayedActorID);
    dItemPlacer_c(mVec2_c pos, mVec2_c scale, bool shouldDelete, u32 settings, u8 quantity, u16 OverlayedActorID);
    ~dItemPlacer_c();
};

class dDetectionField_c : public OverlayObjectBase {
    protected:
    bool mIsDirty;
    Rect2D mRect;

    virtual bool CheckOverlap(mVec2_c pos);
    virtual Rect2D genAndStoreRect();

    public:
    virtual void Apply(dActor_c* obj[]);
    void Execute();
    bool Verify();
    void* OnTriggerEvent();

    dDetectionField_c(mVec2_c pos, mVec2_c scale, u16 OverlayedActorID);
    ~dDetectionField_c();
};

class dTrigger_c : public dDetectionField_c {
    protected:
    bool CheckOverlap(mVec2_c pos);
    Rect2D genAndStoreRect();

    public:
    bool mIsActive;
    bool mDontDelete;
    OverlayObjectBase** mTarget;

    void Execute();
    bool Verify();
    void* OnTriggerEvent();

    static void createFromParam(float x, float y, u32 param, u16 OverlayedActorID);
    dTrigger_c(mVec2_c pos, mVec2_c scale, OverlayObjectBase** target, u16 OverlayedActorID);
    ~dTrigger_c();
};

class dBlower_c : public dDetectionField_c {
    private:
    mVec2_c mIntensity;
    mVec2_c mFrameIntensity;
    mEf::effect_c mEff;
    
    static const char* getEffectName();
    void Apply(dActor_c* obj[]);
    bool CheckOverlap(mVec2_c pos);

    public:
    static void createFromParam(float x, float y, u32 mParam, u16 OverlayedActorID);
    bool Verify();
    void Execute();
    void* OnTriggerEvent();
    Rect2D genAndStoreRect();

    dBlower_c(mVec3_c pos, mVec2_c scale, mVec2_c intensity, u16 OverlayedActorID);
    ~dBlower_c();

    static const int Capacity = 8;
};

//finish tomorrow
class dPlayerModifier_c : public dDetectionField_c {
    private:
    mEf::effect_c LUC;
    mEf::effect_c LDC;
    mEf::effect_c RUC;
    mEf::effect_c RDC;
    dActor_c* mActorBuffer[4];
    dActor_c* mNewActorsBuffer[4];

    Actors mSpawn;
    Powers mPowerup;
    LAYER_e mLayer;
    bool mForce;
    u32 mSpawnSettings;
    
    bool CheckOverlap(mVec2_c pos);
    Rect2D genAndStoreRect();
    void Apply(dActor_c* obj[]); 

    static const char* getEffectName();

    public:
    bool Verify();
    void Execute();
    void* OnTriggerEvent();

    static void createFromParam(float x, float y, u32 param, u16 OverlayedActorID);
    dPlayerModifier_c(float x, float y, u8 xs, u8 ys, u16 OverlayedActorID);
    ~dPlayerModifier_c();
};
#endif