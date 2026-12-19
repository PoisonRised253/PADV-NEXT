#ifndef PADV_MATH
#define PADV_MATH
#include "PADV-NEXT/defines.h"

template <typename T>
T clamp(T value, T min, T max)
{
    if (value <= min)
        return min;
    if (value >= max)
        return max;
    return value;
}

template <typename T>
T clampSymmetric(T value, T limit)
{
    if (value <= -Abs(limit))
        return -Abs(limit);
    if (value >= Abs(limit))
        return Abs(limit);
    return value;
}

template <typename T>
T Abs(register T value) {
    if(value < 0) return -value;
    return value;
}

template <typename T>
T Absnt(T value)
{
    if (value > 0) return -value;
    return value;
}

inline mVec2_c MakeUniformVec2(float value) { return mVec2_c(value, value); }
inline mVec3_c MakeUniformVec(float value) { return mVec3_c(value, value, value); }

inline mVec2_c MakeVec2(float x, float y) { return mVec2_c(x, y); }
inline mVec3_c MakeVec(float x, float y, float z) { return mVec3_c(x, y, z); }

inline mVec2_c VecAdd2(mVec2_c a, mVec2_c b) { return mVec2_c(a.x + b.x, a.y + b.y); }
inline mVec3_c VecAdd(mVec3_c a, mVec3_c b) { return mVec3_c(a.x + b.x, a.y + b.y, a.z + b.z); }

inline mVec2_c VecSub2(mVec2_c a, mVec2_c b) { return mVec2_c(a.x - b.x, a.y - b.y); }
inline mVec3_c VecSub(mVec3_c a, mVec3_c b) { return mVec3_c(a.x - b.x, a.y - b.y, a.z - b.z); }

inline mVec2_c VecMul2(mVec2_c a, mVec2_c b) { return mVec2_c(a.x * b.x, a.y * b.y); }
inline mVec3_c VecMul(mVec3_c a, mVec3_c b) { return mVec3_c(a.x * b.x, a.y * b.y, a.z * b.z); }

inline mVec2_c VecDiv2(mVec2_c a, mVec2_c b) { return mVec2_c(a.x / b.x, a.y / b.y); }
inline mVec3_c VecDiv(mVec3_c a, mVec3_c b) { return mVec3_c(a.x / b.x, a.y / b.y, a.z / b.z); }

inline mVec2_c VecDist2(mVec2_c a, mVec2_c b) { return VecSub2(b,a); }
inline mVec3_c VecDist(mVec3_c a, mVec3_c b) { return VecSub(b,a); }

inline mVec2_c DemoteVec(const mVec3_c& other) {return mVec2_c(other.x, other.y); }
inline mVec3_c PromoteVec(const mVec2_c& other)  {return mVec3_c(other.x, other.y, 0); }

inline int Round(float x) { return (int)(x >= 0.0f ? x + 0.5f : x - 0.5f); }

inline mVec2_c RoundToNearestTile(mVec3_c pos) {
    return MakeVec2((pos.x / 16.f + 0.5f) * 16.f, (pos.y / 16.f + 0.5f) * 16.f );
}

inline bool IsNaN(float value) { return value != value; }
inline bool IsVec2ContainNaN(mVec2_c vec) { return (vec.x != vec.x || vec.y != vec.y); }
inline bool IsVecContainNaN(mVec3_c vec) { return (vec.x != vec.x || vec.y != vec.y || vec.z != vec.z); }

//PPCUtils.s Imports | Marked 'inline' to keep mangled naming scheme
inline float fres(float value);
inline float fabs(float value);
inline float fnabs(float value);
inline void* FindMe();
inline u64 getTB();
inline void saveAllGPRs();
inline void restAllGPRs();
inline void* getGPRBackup();
inline void* getGPRFromBackup(int idx);
inline void blAbsolute(void* r3, u32 addr);
inline void restSP();
inline void restRTOC();
inline void restGPR3();
inline void restGPR4();
inline void restGPR5();
inline void restGPR6();
inline void restGPR7();
inline void restGPR8();
inline void restGPR9();
inline void restGPR10();
inline void restGPR11();
inline void restGPR12();
inline void restGPR13();
inline void restGPR14();
inline void restGPR15();
inline void restGPR16();
inline void restGPR17();
inline void restGPR18();
inline void restGPR19();
inline void restGPR20();
inline void restGPR21();
inline void restGPR22();
inline void restGPR23();
inline void restGPR24();
inline void restGPR25();
inline void restGPR26();
inline void restGPR27();
inline void restGPR28();
inline void restGPR29();
inline void restGPR30();
inline void restGPR31();

#endif
