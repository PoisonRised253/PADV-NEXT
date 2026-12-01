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

//floatUtils.s
inline float fres(float value);
inline float fabs(float value);
inline float fnabs(float value);
inline void* FindMe();
inline u64 getTB();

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

#endif
