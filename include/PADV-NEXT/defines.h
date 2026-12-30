#ifndef PADV
#define PADV
#ifndef REVOLUTION
#define REVOLUTION
#endif

#define ext extern "C"
#define MODS_SIZE 32 //Mods Array Size
#define HOOKS_SIZE 1

#define INSTR_BLR 0x4e800020
#define INSTR_NOP 0x60000000

#define DEBUG_PADV
#define PADV_EASYMODE //Gives you infinite lives and items in WM, this was intended for Debug but honestly allows me to do a lot of things differently.
#define DEBUG_PADV_ALL
#define PADV_USE_MKWCAT_PATCHES

#ifdef DEBUG_PADV_ALL
#define DEBUG_EXEC
#endif
#define DEBUG_BROKENSWITCH
#define PADV_KM2

#define LIVES_AMOUNT 0x64
#define MAX_OVERLAYOBJECTS 16
#define SPEEDCAP_TOWER 3.025f
#define SPEEDCAP_TOWER_MINI 2.25f
#define SPEED_WATER_MOD 128.f
#define WATER_DRAIN 4.f
#define SWIM_MOD 128.f
#define SCALE_MOD 0.00125f
#define SCALE_MOD_OTHER 143.36
#define MAP_SPEED 12
#define TIMER_SPIN 15
#define TIMER_CLEAR 6
#define FIND_ENTS 7
#define MOVE_MOD 1.05f
#define TYS_TURNSPEED (s16)8
#define MARIOSLIDE_SPEED 1.5f
#define MARIOSLIDE_LIMIT 100
#define FLOAT_MAX 65504.f
#define FLOAT_MIN -65504.f
#define FLOAT_MAX_ENCODED 0x47FF0000

// Live Patch Helper Stuff

#define INSTR_BLR           0x4e800020
#define INSTR_NOP           0x60000000
#define INSTR_BRICKTIMER    0x3C0001F4
#define INSTR_EXITUNLCEARED 0x48000018

// Player related Stuff
#define DEFAULT_SPEED_RIGHT 0x3f800000
#define DEFAULT_SPEED_LEFT  0xbf800000
#define DEFAULT_SPEED_JUMP  0x40683127
#define STATEID_BALLOON     0x80376870

#include "kamek.h"
#include "types_nw4r.h"
#include <game\bases\d_system.hpp>
#include <game/bases/d_next.hpp>

#include <game/mLib/m_mtx.hpp>
#include <game/mLib/m_vec.hpp>
#include <game/clib/c_math.hpp>
#include <game/bases/d_game_key.hpp>
#include <game/framework/f_manager.hpp>
#include <game/framework/f_profile_name.hpp>
#include <game/bases/d_bg.hpp>
#include <game/bases/d_bg_ctr.hpp>
#include <game/bases/d_enemy.hpp>
#include <game/bases/d_actor.hpp>
#include <game/bases/d_a_player.hpp>
#include <game/bases/d_a_yoshi.hpp>
#include <game/bases/d_s_stage.hpp>
#include <game/bases/d_pause_manager.hpp>
#include <game/bases/d_base_actor.hpp>
#include <game/bases/d_a_player_manager.hpp>
#include <game/bases/d_enemy_manager.hpp>
#include <game/bases/d_game_com.hpp>
#include <game/bases/d_save_mng.hpp>
#include <game/bases/d_mj2d_data.hpp>
#include "game/bases/d_res_mng.hpp"
#include <game/bases/d_cyuukan.hpp>

#include "PADV-NEXT/predefines.hpp"
#include "PADV-NEXT/math.hpp"
#include "PADV-NEXT/structs.hpp"
#include "PADV-NEXT/Utils.h"
#include "PADV-NEXT/ActorHooks.hpp"
#include "PADV-NEXT/PoisonMap/PoisonMap.h" 
#include "PADV-NEXT/OverlayObjects.h"
#include "PADV-NEXT/ExecContext.h"
#include "PADV-NEXT/ExecMng.h"
#include "PADV-NEXT/Modifiers.h"
#include "PADV-NEXT/daEnemies_c.h"

extern "C" dAcPy_c *GetSpecificPlayerActor(int number);
extern "C" int atoi(const char* str);

extern const char* Signature;

extern dAcPy_c* Players[4];
extern dGameKeyCore_c* Inputs[4];
extern const Modifier Mods[MODS_SIZE];

#endif