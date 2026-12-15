
#include "redguard.h"
#include "obtask.h"
#include "main.h"
#include "log.h"
#include "object.h"
#include "system.h"

#include <ctype.h>
#include <string.h>

#if defined(PORTED)
#include <windows.h>
#endif

#include "mprintf.h"
#include "task.h"

#define OBJECT_VARIABLE_REPORT_SIZE 0x100

// Address: 0x001873FC
static char rgstrObjectVariableReport[OBJECT_VARIABLE_REPORT_SIZE];

// Address: 0x001A5011
char *pvObjectVariableReport = rgstrObjectVariableReport;

#if defined(_DEBUG)
const char *strDebugVariableWalkName = "none";
int iDebugVariableWalkType;
int iDebugVariableWalkAddress;
#endif

// Address: 0x001A5015
ObjectVariableRecord rgObjectVariableTable1A5015[OBJECT_VARIABLE_TABLE_RECORD_COUNT] = {
    { "address", (int16_t)offsetof(ObjectRecord, pNext), 'x', '\0', '\0', 4, '\0' },
    { "next", (int16_t)offsetof(ObjectRecord, pNext), 'O', '\0', '\0', 4, '\0' },
    { "list", (int16_t)offsetof(ObjectRecord, pLast), 'O', '\0', '\0', 4, '\0' },
    { "parent", (int16_t)offsetof(ObjectRecord, pvUnknown08), 'O', '\0', '\0', 4, '\0' },
    { "linked", (int16_t)offsetof(ObjectRecord, pvUnknown0C), 'O', '\0', '\0', 4, '\0' },
    { "grid", (int16_t)offsetof(ObjectRecord, iMapGridIndex), 'd', '\0', '\0', 4, '\0' },
    { "id", (int16_t)offsetof(ObjectRecord, iId), 'w', '\0', '\0', 2, '\0' },
    { "name", (int16_t)offsetof(ObjectRecord, pvNameBlock), 'A', '\0', '\0', 4, '\0' },
    { "ftype", (int16_t)offsetof(ObjectRecord, bSlaveId), 'b', '\0', '\0', 1, '\0' },
    { "sflags", (int16_t)offsetof(ObjectRecord, bFlag1B), 'b', '\0', '\0', 1, '\0' },
    { "runtime_local_list", (int16_t)offsetof(ObjectRecord, pvRuntimeLocalList), 'D', '\0', '\0', 4, '\0' },
    { "runtime_locals", (int16_t)offsetof(ObjectRecord, b3DArtObject), 'b', '\0', '\0', 1, '\0' },
    { "extra", (int16_t)offsetof(ObjectRecord, pvPositionBlock), 'D', '\0', '\0', 4, '\0' },
    { "object_data", (int16_t)offsetof(ObjectRecord, recAnimation), 'o', 'd', '\0', 156, '\0' },
    { "static_data", (int16_t)offsetof(ObjectRecord, b3DArtObject), 'b', '\0', '\0', 1, '\0' },
    { "loaded_matrix", (int16_t)offsetof(ObjectRecord, bUnknown0C2), 'b', '\0', '\0', 1, '\0' },
    { "data", (int16_t)offsetof(ObjectRecord, pvAnimationBlock), 'B', '\0', '\0', 4, '\0' },
    { "header", (int16_t)offsetof(ObjectRecord, pv3DArtFrame), 'B', '\0', '\0', 4, '\0' },
    { "pos.vx", (int16_t)offsetof(ObjectRecord, recPosition), 'd', '\0', '\0', 4, '\0' },
    { "pos.vy", (int16_t)offsetof(ObjectRecord, recPosition.iY), 'd', '\0', '\0', 4, '\0' },
    { "pos.vz", (int16_t)offsetof(ObjectRecord, recPosition.iZ), 'd', '\0', '\0', 4, '\0' },
    { "slave_pos.vx", (int16_t)offsetof(ObjectRecord, iPositionX2), 'd', '\0', '\0', 4, '\0' },
    { "slave_pos.vy", (int16_t)offsetof(ObjectRecord, iPositionY2), 'd', '\0', '\0', 4, '\0' },
    { "slave_pos.vz", (int16_t)offsetof(ObjectRecord, iPositionZ2), 'd', '\0', '\0', 4, '\0' },
    { "last_slave_pos.vx", (int16_t)offsetof(ObjectRecord, recTargetPosition), 'd', '\0', '\0', 4, '\0' },
    { "last_slave_pos.vy", (int16_t)offsetof(ObjectRecord, recTargetPosition.iY), 'd', '\0', '\0', 4, '\0' },
    { "last_slave_pos.vz", (int16_t)offsetof(ObjectRecord, recTargetPosition.iZ), 'd', '\0', '\0', 4, '\0' },
    { "start_pos.vx", (int16_t)offsetof(ObjectRecord, recLocation), 'd', '\0', '\0', 4, '\0' },
    { "start_pos.vy", (int16_t)offsetof(ObjectRecord, recLocation.iY), 'd', '\0', '\0', 4, '\0' },
    { "start_pos.vz", (int16_t)offsetof(ObjectRecord, recLocation.iZ), 'd', '\0', '\0', 4, '\0' },
    { "last_pos.vx", (int16_t)offsetof(ObjectRecord, iPositionX3), 'd', '\0', '\0', 4, '\0' },
    { "last_pos.vy", (int16_t)offsetof(ObjectRecord, iPositionY3), 'd', '\0', '\0', 4, '\0' },
    { "last_pos.vz", (int16_t)offsetof(ObjectRecord, iPositionZ3), 'd', '\0', '\0', 4, '\0' },
    { "last_valid_flag", (int16_t)offsetof(ObjectRecord, bUnknown107), 'b', '\0', '\0', 1, '\0' },
    { "last_valid_pos.vx", (int16_t)offsetof(ObjectRecord, recUnknown108), 'd', '\0', '\0', 4, '\0' },
    { "last_valid_pos.vy", (int16_t)offsetof(ObjectRecord, recUnknown108.iY), 'd', '\0', '\0', 4, '\0' },
    { "last_valid_pos.vz", (int16_t)offsetof(ObjectRecord, recUnknown108.iZ), 'd', '\0', '\0', 4, '\0' },
    { "angle.vx", (int16_t)offsetof(ObjectRecord, recAngle), 'd', '\0', '\0', 4, '\0' },
    { "angle.vy", (int16_t)offsetof(ObjectRecord, recAngle.iY), 'd', '\0', '\0', 4, '\0' },
    { "angle.vz", (int16_t)offsetof(ObjectRecord, recAngle.iZ), 'd', '\0', '\0', 4, '\0' },
    { "slave_angle.vx", (int16_t)offsetof(ObjectRecord, recAngle2), 'd', '\0', '\0', 4, '\0' },
    { "slave_angle.vy", (int16_t)offsetof(ObjectRecord, recAngle2.iY), 'd', '\0', '\0', 4, '\0' },
    { "slave_angle.vz", (int16_t)offsetof(ObjectRecord, recAngle2.iZ), 'd', '\0', '\0', 4, '\0' },
    { "last_slave_angle.vx", (int16_t)offsetof(ObjectRecord, recAngle3), 'd', '\0', '\0', 4, '\0' },
    { "last_slave_angle.vy", (int16_t)offsetof(ObjectRecord, recAngle3.iY), 'd', '\0', '\0', 4, '\0' },
    { "last_slave_angle.vz", (int16_t)offsetof(ObjectRecord, recAngle3.iZ), 'd', '\0', '\0', 4, '\0' },
    { "start_angle.vx", (int16_t)offsetof(ObjectRecord, recStartAngle), 'd', '\0', '\0', 4, '\0' },
    { "start_angle.vy", (int16_t)offsetof(ObjectRecord, recStartAngle.iY), 'd', '\0', '\0', 4, '\0' },
    { "start_angle.vz", (int16_t)offsetof(ObjectRecord, recStartAngle.iZ), 'd', '\0', '\0', 4, '\0' },
    { "last_angle.vx", (int16_t)offsetof(ObjectRecord, recAppliedAngle), 'd', '\0', '\0', 4, '\0' },
    { "last_angle.vy", (int16_t)offsetof(ObjectRecord, recAppliedAngle.iY), 'd', '\0', '\0', 4, '\0' },
    { "last_angle.vz", (int16_t)offsetof(ObjectRecord, recAppliedAngle.iZ), 'd', '\0', '\0', 4, '\0' },
    { "move.vx", (int16_t)offsetof(ObjectRecord, iUnknown15C), 'd', '\0', '\0', 4, '\0' },
    { "move.vy", (int16_t)offsetof(ObjectRecord, iAngle160), 'd', '\0', '\0', 4, '\0' },
    { "move.vz", (int16_t)offsetof(ObjectRecord, iVelocity), 'd', '\0', '\0', 4, '\0' },
    { "ov.vx", (int16_t)offsetof(ObjectRecord, recUnknown168), 'd', '\0', '\0', 4, '\0' },
    { "ov.vy", (int16_t)offsetof(ObjectRecord, recUnknown168.iY), 'd', '\0', '\0', 4, '\0' },
    { "ov.vz", (int16_t)offsetof(ObjectRecord, recUnknown168.iZ), 'd', '\0', '\0', 4, '\0' },
    { "size", (int16_t)offsetof(ObjectRecord, recSize), 'Z', '\0', '\0', 4, '\0' },
    { "location", (int16_t)offsetof(ObjectRecord, pvLocation), 'D', '\0', '\0', 4, '\0' },
    { "yangle_change", (int16_t)offsetof(ObjectRecord, wUnknown1A9), 'w', '\0', '\0', 2, '\0' },
    { "rope", (int16_t)offsetof(ObjectRecord, pvGateRecord), 'R', '\0', '\0', 4, '\0' },
    { "rope_id", (int16_t)offsetof(ObjectRecord, bRopeId), 'b', '\0', '\0', 1, '\0' },
    { "rope_wait", (int16_t)offsetof(ObjectRecord, bUnknown1B0), 'b', '\0', '\0', 1, '\0' },
    { "slide_flag", (int16_t)offsetof(ObjectRecord, bSlideFlag), 'b', '\0', '\0', 1, '\0' },
    { "fall_flag", (int16_t)offsetof(ObjectRecord, bFallFlag), 'b', '\0', '\0', 1, '\0' },
    { "jump_flag", (int16_t)offsetof(ObjectRecord, bJumpState), 'b', '\0', '\0', 1, '\0' },
    { "extra_flag", (int16_t)offsetof(ObjectRecord, bWeaponState), 'b', '\0', '\0', 1, '\0' },
    { "extra_time", (int16_t)offsetof(ObjectRecord, bWeaponStateNext), 'b', '\0', '\0', 1, '\0' },
    { "action_flag", (int16_t)offsetof(ObjectRecord, iActionFlag), 'd', '\0', '\0', 4, '\0' },
    { "action", (int16_t)offsetof(ObjectRecord, iAction), 'd', '\0', '\0', 4, '\0' },
    { "action_time", (int16_t)offsetof(ObjectRecord, bUnknown1BE), 'b', '\0', '\0', 1, '\0' },
    { "arms_time", (int16_t)offsetof(ObjectRecord, bUnknown1BF), 'b', '\0', '\0', 1, '\0' },
    { "jump_time", (int16_t)offsetof(ObjectRecord, bUnknown1C0), 'b', '\0', '\0', 1, '\0' },
    { "jump_height", (int16_t)offsetof(ObjectRecord, bUnknown1C1), 'b', '\0', '\0', 1, '\0' },
    { "origin", (int16_t)offsetof(ObjectRecord, iJumpTargetY1C2), 'd', '\0', '\0', 4, '\0' },
    { "origin_time", (int16_t)offsetof(ObjectRecord, bJumpTimer1C6), 'b', '\0', '\0', 1, '\0' },
    { "origin_accum", (int16_t)offsetof(ObjectRecord, iMoveDistance1C7), 'd', '\0', '\0', 4, '\0' },
    { "last_direction", (int16_t)offsetof(ObjectRecord, bTravelDirection), 'b', '\0', '\0', 1, '\0' },
    { "move_counter", (int16_t)offsetof(ObjectRecord, bMoveState), 'b', '\0', '\0', 1, '\0' },
    { "last_collide", (int16_t)offsetof(ObjectRecord, iMoveFlags1CD), 'b', '\0', '\0', 1, '\0' },
    { "last_collide_count", (int16_t)offsetof(ObjectRecord, bUnknown1D1), 'b', '\0', '\0', 1, '\0' },
    { "under_object", (int16_t)offsetof(ObjectRecord, pvCollideObject1D4), 'O', '\0', '\0', 4, '\0' },
    { "under_surface", (int16_t)offsetof(ObjectRecord, bDeepWaterState), 'b', '\0', '\0', 1, '\0' },
    { "surface_time", (int16_t)offsetof(ObjectRecord, bUnknown1DD), 'b', '\0', '\0', 1, '\0' },
    { "ai_type", (int16_t)offsetof(ObjectRecord, bAiType), 'b', '\0', '\0', 1, '\0' },
    { "ai_mode", (int16_t)offsetof(ObjectRecord, bAiMode), 'b', '\0', '\0', 1, '\0' },
    { "ai_delay", (int16_t)offsetof(ObjectRecord, bAiDelay), 'b', '\0', '\0', 1, '\0' },
    { "ai_var1", (int16_t)offsetof(ObjectRecord, iAiVariable1), 'w', '\0', '\0', 2, '\0' },
    { "ai_var2", (int16_t)offsetof(ObjectRecord, iAiVariable2), 'w', '\0', '\0', 2, '\0' },
    { "ai_length", (int16_t)offsetof(ObjectRecord, iAiLength), 'd', '\0', '\0', 4, '\0' },
    { "node_map", (int16_t)offsetof(ObjectRecord, pvNodeMap), 'N', '\0', '\0', 4, '\0' },
    { "node", (int16_t)offsetof(ObjectRecord, iNodeIndex), 'd', '\0', '\0', 4, '\0' },
    { "dnode", (int16_t)offsetof(ObjectRecord, iDestinationNodeIndex), 'd', '\0', '\0', 4, '\0' },
    { "fdnode", (int16_t)offsetof(ObjectRecord, iNodeIndex1F9), 'd', '\0', '\0', 4, '\0' },
    { "weapon_drawn", (int16_t)offsetof(ObjectRecord, bWeaponDrawn), 'b', '\0', '\0', 1, '\0' },
    { "torch_timer", (int16_t)offsetof(ObjectRecord, bTorchBurn), 'b', '\0', '\0', 1, '\0' },
    { "hand_item", (int16_t)offsetof(ObjectRecord, bTorchItemKey), 'b', '\0', '\0', 1, '\0' },
    { "hand_pos.vx", (int16_t)offsetof(ObjectRecord, recSpawnPosition201), 'd', '\0', '\0', 4, '\0' },
    { "hand_pos.vy", (int16_t)offsetof(ObjectRecord, recSpawnPosition201.iY), 'd', '\0', '\0', 4, '\0' },
    { "hand_pos.vz", (int16_t)offsetof(ObjectRecord, recSpawnPosition201.iZ), 'd', '\0', '\0', 4, '\0' },
    { "hand_angle.vx", (int16_t)offsetof(ObjectRecord, recSpawnAngles20D), 'd', '\0', '\0', 4, '\0' },
    { "hand_angle.vy", (int16_t)offsetof(ObjectRecord, recSpawnAngles20D.iY), 'd', '\0', '\0', 4, '\0' },
    { "hand_angle.vz", (int16_t)offsetof(ObjectRecord, recSpawnAngles20D.iZ), 'd', '\0', '\0', 4, '\0' },
    { "grip[0]", (int16_t)offsetof(ObjectRecord, wVertexIndex), 'w', '\0', '\0', 2, '\0' },
    { "grip[1]", (int16_t)offsetof(ObjectRecord, wVertexIndex2), 'w', '\0', '\0', 2, '\0' },
    { "scabbard[0]", (int16_t)offsetof(ObjectRecord, wVertexIndex3), 'w', '\0', '\0', 2, '\0' },
    { "scabbard[1]", (int16_t)offsetof(ObjectRecord, wVertexIndex4), 'w', '\0', '\0', 2, '\0' },
    { "sphere_object", (int16_t)offsetof(ObjectRecord, pvSphere), 'S', '\0', '\0', 4, '\0' },
    { "fsphere_heap", (int16_t)offsetof(ObjectRecord, pvSphereScaleBlock), 'D', '\0', '\0', 4, '\0' },
    { "fspheres", (int16_t)offsetof(ObjectRecord, iSphereScaleHeader), 'w', '\0', '\0', 2, '\0' },
    { "active", (int16_t)offsetof(ObjectRecord, bActive), 'b', '\0', '\0', 1, '\0' },
    { "hide", (int16_t)offsetof(ObjectRecord, bHidden), 'b', '\0', '\0', 1, '\0' },
    { "dead", (int16_t)offsetof(ObjectRecord, bDead), 'b', '\0', '\0', 1, '\0' },
    { "invisible", (int16_t)offsetof(ObjectRecord, bUnknown23A), 'b', '\0', '\0', 1, '\0' },
    { "combat", (int16_t)offsetof(ObjectRecord, pvCombat), 'C', '\0', '\0', 4, '\0' },
    { "light", (int16_t)offsetof(ObjectRecord, pvLight), 'L', '\0', '\0', 4, '\0' },
    { "flat", (int16_t)offsetof(ObjectRecord, pvFlat), 'F', '\0', '\0', 4, '\0' },
    { "anim", (int16_t)offsetof(ObjectRecord, pvAiAnimation), 'M', '\0', '\0', 4, '\0' },
    { "anim_list", (int16_t)offsetof(ObjectRecord, pvAnimation), 'W', '\0', '\0', 4, '\0' },
    { "frame", (int16_t)offsetof(ObjectRecord, wCharacterAnimationFrame), 'w', '\0', '\0', 2, '\0' },
    { "handle", (int16_t)offsetof(ObjectRecord, wCharacterAnimationHandle), 'w', '\0', '\0', 2, '\0' },
    { "last_frame", (int16_t)offsetof(ObjectRecord, wUnknown253), 'w', '\0', '\0', 2, '\0' },
    { "last_handle", (int16_t)offsetof(ObjectRecord, wUnknown255), 'w', '\0', '\0', 2, '\0' },
    { "panic_group", (int16_t)offsetof(ObjectRecord, iAnimationGroup), 'w', '\0', '\0', 2, '\0' },
    { "message_index", (int16_t)offsetof(ObjectRecord, bMessageReadIndex), 'b', '\0', '\0', 1, '\0' },
    { "broadcast_index", (int16_t)offsetof(ObjectRecord, bBroadcastReadIndex), 'b', '\0', '\0', 1, '\0' },
    { "anchor", (int16_t)offsetof(ObjectRecord, bUnknown25B), 'b', '\0', '\0', 1, '\0' },
    { "hook_data", (int16_t)offsetof(ObjectRecord, pvAiHookBlock), 'B', '\0', '\0', 4, '\0' },
    { "script_data", (int16_t)offsetof(ObjectRecord, pvScript), 'B', '\0', '\0', 4, '\0' },
    { "script_int", (int16_t)offsetof(ObjectRecord, pbScriptDataStart), 'B', '\0', '\0', 4, '\0' },
    { "script_pc", (int16_t)offsetof(ObjectRecord, pbScriptDataEnd), 'B', '\0', '\0', 4, '\0' },
    { "script_return", (int16_t)offsetof(ObjectRecord, pvScriptReturnPosition), 'B', '\0', '\0', 4, '\0' },
    { "script_rv", (int16_t)offsetof(ObjectRecord, bUnknown270), 'b', '\0', '\0', 1, '\0' },
    { "script_ret_rv", (int16_t)offsetof(ObjectRecord, bUnknown271), 'b', '\0', '\0', 1, '\0' },
    { "attribute", (int16_t)offsetof(ObjectRecord, pvFamily), 'B', '\0', '\0', 4, '\0' },
    { "local_index", (int16_t)offsetof(ObjectRecord, iScriptStackOffset), 'd', '\0', '\0', 4, '\0' },
    { "string_index", (int16_t)offsetof(ObjectRecord, iRecordStackOffset), 'd', '\0', '\0', 4, '\0' },
    { "disable_script", (int16_t)offsetof(ObjectRecord, bObjectFlags), 'b', '\0', '\0', 1, '\0' },
    { "task[0]", (int16_t)offsetof(ObjectRecord, pbStringBlock[0]), 'B', '\0', '\0', 4, '\0' },
    { "task[1]", (int16_t)offsetof(ObjectRecord, pbStringBlock[1]), 'B', '\0', '\0', 4, '\0' },
    { "task[2]", (int16_t)offsetof(ObjectRecord, pbStringBlock[2]), 'B', '\0', '\0', 4, '\0' },
    { "task[3]", (int16_t)offsetof(ObjectRecord, pbStringBlock[3]), 'B', '\0', '\0', 4, '\0' },
    { "task[4]", (int16_t)offsetof(ObjectRecord, pbStringBlock[4]), 'B', '\0', '\0', 4, '\0' },
    { "task[5]", (int16_t)offsetof(ObjectRecord, pbStringBlock[5]), 'B', '\0', '\0', 4, '\0' },
    { "task_variable[0]", (int16_t)offsetof(ObjectRecord, rgiScriptRunHandle297[0]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable[1]", (int16_t)offsetof(ObjectRecord, rgiScriptRunHandle297[1]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable[2]", (int16_t)offsetof(ObjectRecord, rgiScriptRunHandle297[2]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable[3]", (int16_t)offsetof(ObjectRecord, rgiScriptRunHandle297[3]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable[4]", (int16_t)offsetof(ObjectRecord, rgiScriptRunHandle297[4]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable[5]", (int16_t)offsetof(ObjectRecord, rgiScriptRunHandle297[5]), 'd', '\0', '\0', 4, '\0' },
    { "task_status[0]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFrames2AF[0]), 'b', '\0', '\0', 1, '\0' },
    { "task_status[1]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFrames2AF[1]), 'b', '\0', '\0', 1, '\0' },
    { "task_status[2]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFrames2AF[2]), 'b', '\0', '\0', 1, '\0' },
    { "task_status[3]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFrames2AF[3]), 'b', '\0', '\0', 1, '\0' },
    { "task_status[4]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFrames2AF[4]), 'b', '\0', '\0', 1, '\0' },
    { "task_status[5]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFrames2AF[5]), 'b', '\0', '\0', 1, '\0' },
    { "task_pause[0]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFlags2B5[0]), 'b', '\0', '\0', 1, '\0' },
    { "task_pause[1]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFlags2B5[1]), 'b', '\0', '\0', 1, '\0' },
    { "task_pause[2]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFlags2B5[2]), 'b', '\0', '\0', 1, '\0' },
    { "task_pause[3]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFlags2B5[3]), 'b', '\0', '\0', 1, '\0' },
    { "task_pause[4]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFlags2B5[4]), 'b', '\0', '\0', 1, '\0' },
    { "task_pause[5]", (int16_t)offsetof(ObjectRecord, rgbScriptRunFlags2B5[5]), 'b', '\0', '\0', 1, '\0' },
    { "task_timer[0]", (int16_t)offsetof(ObjectRecord, rgwScriptRunCounter2BB[0]), 'w', '\0', '\0', 2, '\0' },
    { "task_timer[1]", (int16_t)offsetof(ObjectRecord, rgwScriptRunCounter2BB[1]), 'w', '\0', '\0', 2, '\0' },
    { "task_timer[2]", (int16_t)offsetof(ObjectRecord, rgwScriptRunCounter2BB[2]), 'w', '\0', '\0', 2, '\0' },
    { "task_timer[3]", (int16_t)offsetof(ObjectRecord, rgwScriptRunCounter2BB[3]), 'w', '\0', '\0', 2, '\0' },
    { "task_timer[4]", (int16_t)offsetof(ObjectRecord, rgwScriptRunCounter2BB[4]), 'w', '\0', '\0', 2, '\0' },
    { "task_timer[5]", (int16_t)offsetof(ObjectRecord, rgwScriptRunCounter2BB[5]), 'w', '\0', '\0', 2, '\0' },
    { "task_variable2[0]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2C7[0]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable2[1]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2C7[1]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable2[2]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2C7[2]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable2[3]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2C7[3]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable2[4]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2C7[4]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable2[5]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2C7[5]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable3[0]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2DF[0]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable3[1]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2DF[1]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable3[2]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2DF[2]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable3[3]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2DF[3]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable3[4]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2DF[4]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable3[5]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2DF[5]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable4[0]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2F7[0]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable4[1]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2F7[1]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable4[2]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2F7[2]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable4[3]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2F7[3]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable4[4]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2F7[4]), 'd', '\0', '\0', 4, '\0' },
    { "task_variable4[5]", (int16_t)offsetof(ObjectRecord, rgiScriptRunState2F7[5]), 'd', '\0', '\0', 4, '\0' },
    { "anim.address", 0, 'M', 'x', '\0', 4, '\0' },
    { "anim.current", 0, 'M', 'w', '\0', 2, '\0' },
    { "anim.next", 2, 'M', 'w', '\0', 2, '\0' },
    { "anim.next_speed", 4, 'M', 'b', '\0', 1, '\0' },
    { "anim.frame", 5, 'M', 'w', '\0', 2, '\0' },
    { "anim.speed", 7, 'M', 'b', '\0', 1, '\0' },
    { "anim.speed_count", 8, 'M', 'b', '\0', 1, '\0' },
    { "anim.stop_flag", 10, 'M', 'b', '\0', 1, '\0' },
    { "anim.halt_flag", 11, 'M', 'b', '\0', 1, '\0' },
    { "anim.hold_flag", 12, 'M', 'b', '\0', 1, '\0' },
    { "anim.rep_count", 13, 'M', 'b', '\0', 1, '\0' },
    { "anim.rewind_flag", 14, 'M', 'b', '\0', 1, '\0' },
    { "anim.loop_count", 15, 'M', 'b', '\0', 1, '\0' },
    { "anim.sound_handle", 16, 'M', 'b', '\0', 1, '\0' },
    { "anim.real_frame", 17, 'M', 'b', '\0', 1, '\0' },
    { "anim.max_group", 18, 'M', 'b', '\0', 1, '\0' },
    { "anim.pos.vx", 19, 'M', 'w', '\0', 2, '\0' },
    { "anim.pos.vy", 21, 'M', 'w', '\0', 2, '\0' },
    { "anim.pos.vz", 23, 'M', 'w', '\0', 2, '\0' },
    { "anim.angle.vx", 25, 'M', 'w', '\0', 2, '\0' },
    { "anim.angle.vy", 27, 'M', 'w', '\0', 2, '\0' },
    { "anim.angle.vz", 29, 'M', 'w', '\0', 2, '\0' },
    { "anim.last_angle.vx", 31, 'M', 'w', '\0', 2, '\0' },
    { "anim.last_angle.vy", 33, 'M', 'w', '\0', 2, '\0' },
    { "anim.last_angle.vz", 35, 'M', 'w', '\0', 2, '\0' },
    { "size.address", 0, 'Z', 'x', '\0', 4, '\0' },
    { "size.orientation", 0, 'Z', 'b', '\0', 1, '\0' },
    { "size.size.vx", 1, 'Z', 'd', '\0', 4, '\0' },
    { "size.size.vy", 5, 'Z', 'd', '\0', 4, '\0' },
    { "size.size.vz", 9, 'Z', 'd', '\0', 4, '\0' },
    { "size.pos.vx", 13, 'Z', 'd', '\0', 4, '\0' },
    { "size.pos.vy", 17, 'Z', 'd', '\0', 4, '\0' },
    { "size.pos.vz", 21, 'Z', 'd', '\0', 4, '\0' },
    { "size.psize.vx", 25, 'Z', 'd', '\0', 4, '\0' },
    { "size.psize.vy", 29, 'Z', 'd', '\0', 4, '\0' },
    { "size.psize.vz", 33, 'Z', 'd', '\0', 4, '\0' },
    { "size.msize.vx", 37, 'Z', 'd', '\0', 4, '\0' },
    { "size.msize.vy", 41, 'Z', 'd', '\0', 4, '\0' },
    { "size.msize.vz", 45, 'Z', 'd', '\0', 4, '\0' },
    { NULL, -1, 255, 255, '\0', '\0', '\0' },
};

#if defined(PORTED)
static int IsScriptWalkSpanCommitted(const char *pvAddress, size_t iSize)
{
    MEMORY_BASIC_INFORMATION recRegion;
    static uintptr_t ptrCachedRegionStart;
    static uintptr_t ptrCachedRegionEnd;
    uintptr_t ptrAddress = (uintptr_t)pvAddress;

    if (ptrAddress >= ptrCachedRegionStart && ptrAddress + iSize <= ptrCachedRegionEnd)
    {
        return TRUE;
    }

    ptrCachedRegionStart = 0;
    ptrCachedRegionEnd = 0;

    if (VirtualQuery(pvAddress, &recRegion, sizeof(recRegion)) == 0)
    {
        return FALSE;
    }

    ptrCachedRegionStart = (uintptr_t)recRegion.BaseAddress;
    ptrCachedRegionEnd = ptrCachedRegionStart + recRegion.RegionSize;

    if (recRegion.State != MEM_COMMIT)
    {
        return FALSE;
    }

    return ptrAddress >= ptrCachedRegionStart && ptrAddress + iSize <= ptrCachedRegionEnd;
}
#endif

// Address: 0x0008206E
intptr_t ReadObjectVariableValue(ObjectRecord *pvObject, int iVariableIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectVariableRecord *pVariable;
    char *pvWalk;
    unsigned char bType;
    int iTypeIndex;
    int iTableCount;
#if defined(PORTED)
    intptr_t ptrResult = 0;
#else
    intptr_t ptrResult;
#endif
#if defined(_DEBUG)
    int bWalkReadValue;
#endif

    iTableCount = 0;
    pvWalk = (char *)pvObject;
#if defined(_DEBUG)
    bWalkReadValue = FALSE;
#endif
    if (iDebugTaskDebug == 1)
    {
        while (rgObjectVariableTable1A5015[iTableCount].strName != NULL)
        {
            ++iTableCount;
        }
        if (iVariableIndex >= iTableCount)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "obtask.c");
            SysExit(154);
            return 0;
        }
    }

    pVariable = &rgObjectVariableTable1A5015[iVariableIndex];
#if defined(PORTED)
    if (iVariableIndex >= OBJECT_VARIABLE_TABLE_RECORD_COUNT || rgObjectVariableTable1A5015[iVariableIndex].strName == NULL)
    {
#if defined(_DEBUG)
        Log("STARTUP.LOG", "DIAG read variable %d of %d, object %p name %s",
            iVariableIndex, OBJECT_VARIABLE_TABLE_RECORD_COUNT, pvObject,
            pvObject != NULL && pvObject->pvNameBlock != NULL ? pvObject->pvNameBlock : "(none)");
#endif
        return 0;
    }
#endif
    for (iTypeIndex = 0; iTypeIndex < OBJECT_VARIABLE_TYPE_COUNT && pVariable->rgbType[iTypeIndex] != 0; ++iTypeIndex)
    {
        bType = pVariable->rgbType[iTypeIndex];
#if defined(_DEBUG)
        if ((uintptr_t)pvWalk < 0x1000)
        {
            strDebugVariableWalkName = rgObjectVariableTable1A5015[iVariableIndex].strName != NULL
                                           ? rgObjectVariableTable1A5015[iVariableIndex].strName
                                           : "unnamed";
            iDebugVariableWalkType = bType;
            iDebugVariableWalkAddress = (int)(uintptr_t)pvWalk;
        }
#endif
#if defined(PORTED)
        size_t iWalkReadSize = 0;

        if (isupper(bType) != 0)
        {
            iWalkReadSize = sizeof(intptr_t);
        }
        else if (bType == 'b')
        {
            iWalkReadSize = sizeof(unsigned char);
        }
        else if (bType == 'w')
        {
            iWalkReadSize = sizeof(int16_t);
        }
        else if (bType == 'd')
        {
            iWalkReadSize = sizeof(int);
        }

        if (iWalkReadSize != 0
            && IsScriptWalkSpanCommitted(pvWalk + pVariable->wOffset, iWalkReadSize) == FALSE)
        {
            return 0;
        }
#endif
        if (isupper(bType) != 0)
        {
            ptrResult = *(intptr_t *)(pvWalk + pVariable->wOffset);
            if (bType == OBJECT_VARIABLE_WALK_STEP)
            {
                pvWalk = (char *)pvObject->pvAiAnimation;
                if (pvWalk == NULL)
                {
                    return 0;
                }
            }
            else if (bType == OBJECT_VARIABLE_WALK_SIZE_RECORD)
            {
                pvWalk = (char *)&pvObject->recSize;
            }
            else
            {
                pvWalk = (char *)ptrResult;
            }
        }
        else
        {
            switch (bType)
            {
                case 'b':
                    ptrResult = *(unsigned char *)(pvWalk + pVariable->wOffset);
                    break;

                case 'w':
                    ptrResult = *(int16_t *)(pvWalk + pVariable->wOffset);
                    break;

                case 'd':
                    ptrResult = *(int *)(pvWalk + pVariable->wOffset);
                    break;

                case 'o':
                    ptrResult = (intptr_t)(pvWalk + pVariable->wOffset);
                    break;

                case 'x':
                    return (intptr_t)pvWalk;
            }
        }

#if defined(_DEBUG)
        bWalkReadValue = TRUE;
#endif
    }

#if defined(_DEBUG)
    if (bWalkReadValue == FALSE)
    {
        Log("STARTUP.LOG", "DIAG variable %d of %d read no value, walk %p, object %p",
            iVariableIndex, iTableCount, pvWalk, pvObject);
    }
#endif

    return ptrResult;
}

// Address: 0x0008227E
void WriteObjectVariableValue(ObjectRecord *pvObject, int iVariableIndex, intptr_t ptrValue)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectVariableRecord *pVariable;
    char *pvWalk;
    unsigned char bType;
    int iTypeIndex;
    int iTableCount;

    iTableCount = 0;
    pvWalk = (char *)pvObject;
    if (iDebugTaskDebug == 1)
    {
        while (rgObjectVariableTable1A5015[iTableCount].strName != NULL)
        {
            ++iTableCount;
        }
        if (iVariableIndex >= iTableCount)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "obtask.c");
            SysExit(154);
            return;
        }
    }

    pVariable = &rgObjectVariableTable1A5015[iVariableIndex];
#if defined(PORTED)
    if (iVariableIndex >= OBJECT_VARIABLE_TABLE_RECORD_COUNT || rgObjectVariableTable1A5015[iVariableIndex].strName == NULL)
    {
#if defined(_DEBUG)
        Log("STARTUP.LOG", "DIAG write variable %d value %lld of %d, object %p name %s",
            iVariableIndex, (long long)ptrValue, OBJECT_VARIABLE_TABLE_RECORD_COUNT, pvObject,
            pvObject != NULL && pvObject->pvNameBlock != NULL ? pvObject->pvNameBlock : "(none)");
#endif
        return;
    }
#endif
    for (iTypeIndex = 0; iTypeIndex < OBJECT_VARIABLE_TYPE_COUNT && pVariable->rgbType[iTypeIndex] != 0; ++iTypeIndex)
    {
        bType = pVariable->rgbType[iTypeIndex];
        if (isupper(bType) != 0)
        {
            if (pVariable->rgbType[iTypeIndex + 1] == 0)
            {
                *(intptr_t *)(pvWalk + pVariable->wOffset) = ptrValue;
                return;
            }

            if (bType == OBJECT_VARIABLE_WALK_STEP)
            {
                pvWalk = (char *)pvObject->pvAiAnimation;
            }
            else if (bType == OBJECT_VARIABLE_WALK_SIZE_RECORD)
            {
                pvWalk = (char *)&pvObject->recSize;
            }
            else
            {
                pvWalk = (char *)*(intptr_t *)(pvWalk + pVariable->wOffset);
            }
        }
        else
        {
            switch (bType)
            {
                case 'b':
                    *(unsigned char *)(pvWalk + pVariable->wOffset) = (unsigned char)ptrValue;
                    break;

                case 'w':
                    *(int16_t *)(pvWalk + pVariable->wOffset) = (int16_t)ptrValue;
                    break;

                case 'd':
                    *(int *)(pvWalk + pVariable->wOffset) = (int)ptrValue;
                    break;

                case 'x':
                    return;

                case 'o':
                    memcpy(pvWalk + pVariable->wOffset, (void *)ptrValue, sizeof(AnimationRecord));
                    break;
            }
        }
    }
}

// Address: 0x00082523
static char *FormatObjectVariableValue(ObjectRecord *pvObject, int iVariableIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectVariableRecord *pVariable;
    int iTableCount;
    int iTypeIndex;
    intptr_t ptrValue;

    iTableCount = 0;
    if (iDebugTaskDebug == 1)
    {
        while (rgObjectVariableTable1A5015[iTableCount].strName != NULL)
        {
            ++iTableCount;
        }
        if (iVariableIndex >= iTableCount)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "obtask.c");
            SysExit(154);
        }
    }

    pVariable = &rgObjectVariableTable1A5015[iVariableIndex];
    memset(pvObjectVariableReport, 0, OBJECT_VARIABLE_REPORT_SIZE);
    strcpy(pvObjectVariableReport, FormattedString("  %s|3 = ", pVariable->strName));

    for (iTypeIndex = 0; iTypeIndex < 2 && pVariable->rgbType[iTypeIndex + 1] != 0; ++iTypeIndex)
    {
    }

    ptrValue = ReadObjectVariableValue(pvObject, iVariableIndex);

    if (isupper(pVariable->rgbType[iTypeIndex]) != 0)
    {
        if (ptrValue == 0)
        {
            strcat(pvObjectVariableReport, "NULL");
        }
        else if (pVariable->rgbType[iTypeIndex] == 'A')
        {
            strcat(pvObjectVariableReport, FormattedString("\"%s\"", (char *)ptrValue));
        }
        else
        {
            strcat(pvObjectVariableReport, FormattedString("0x%p", (void *)ptrValue));
        }
    }
    else if (pVariable->rgbType[iTypeIndex] == 'b')
    {
        strcat(pvObjectVariableReport, FormattedString("%d", (int)ptrValue & 0xFF));
    }
    else if (pVariable->rgbType[iTypeIndex] == 'w')
    {
        strcat(pvObjectVariableReport, FormattedString("%d", (int)ptrValue & 0xFFFF));
    }
    else if (pVariable->rgbType[iTypeIndex] == 'd')
    {
        strcat(pvObjectVariableReport, FormattedString("%d", (int)ptrValue));
    }
    else if (pVariable->rgbType[iTypeIndex] == 'o' || pVariable->rgbType[iTypeIndex] == 'x')
    {
        strcat(pvObjectVariableReport, FormattedString("0x%p", (void *)ptrValue));
    }

    return pvObjectVariableReport;
}

// Address: 0x00082479
char *FormatObjectVariableReport(ObjectRecord *pvObject, int iVariableIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strReport;
    int iTaskIndex;
    char *strFunctionName;

    strReport = FormatObjectVariableValue(pvObject, iVariableIndex);
    if (strReport == NULL || strnicmp(strReport + 2, "task[", 5) != 0)
    {
        return strReport;
    }

    iTaskIndex = atoi(strReport + 7);
    strFunctionName = GetTaskFunctionName(pvObject->pbStringBlock[iTaskIndex]);
    if (strFunctionName != NULL)
    {
        strcat(strReport, FormattedString(" \"%s\"", strFunctionName));
    }

    return strReport;
}
