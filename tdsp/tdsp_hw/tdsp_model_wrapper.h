/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: tdsp_model_wrapper.h
 *
 * Code generated for Simulink model 'tdsp_model_wrapper'.
 *
 * Model version                  : 1.165
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Tue Dec  1 12:34:39 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Custom Processor->Custom Processor
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef tdsp_model_wrapper_h_
#define tdsp_model_wrapper_h_
#ifndef tdsp_model_wrapper_COMMON_INCLUDES_
#define tdsp_model_wrapper_COMMON_INCLUDES_
#include "rtwtypes.h"
#endif                                 /* tdsp_model_wrapper_COMMON_INCLUDES_ */

#include "tdsp_model_wrapper_types.h"
#include "tdsp_data_container.h"
#include "multiword_types.h"
#include <string.h>
#include "zero_crossing_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block signals (default storage) */
typedef struct {
  int192m_T r;
  int192m_T r1;
  int192m_T r2;
  int192m_T r3;
  int192m_T r4;
  int192m_T r5;
  int128m_T u;
  int128m_T r6;
  int128m_T r7;
  int128m_T r8;
  int128m_T r9;
  int128m_T r10;
  int128m_T r11;
  int128m_T r12;
  int128m_T r13;
  int128m_T r14;
  int128m_T r15;
  int128m_T r16;
  uint128m_T r17;
  uint128m_T r18;
  uint128m_T r19;
  uint128m_T r20;
  int128m_T r21;
  int128m_T r22;
  int128m_T r23;
  int128m_T r24;
  int128m_T r25;
  int128m_T r26;
  int128m_T r27;
  int128m_T r28;
  int128m_T r29;
  int128m_T r30;
  int128m_T r31;
  int128m_T r32;
  int128m_T r33;
  int128m_T r34;
  int128m_T r35;
  int128m_T r36;
  int128m_T r37;
  int128m_T r38;
  int128m_T r39;
  int128m_T r40;
  int128m_T r41;
  int128m_T r42;
  int128m_T r43;
  int128m_T r44;
  int128m_T r45;
  int128m_T r46;
  int128m_T r47;
  int128m_T r48;
  int128m_T r49;
  int128m_T r50;
  int128m_T r51;
  int128m_T r52;
  int128m_T r53;
  int128m_T r54;
  int128m_T r55;
  int128m_T r56;
  int128m_T r57;
  int128m_T r58;
  int128m_T r59;
  int128m_T r60;
  int32_T RateTransition[3];           /* '<Root>/Rate Transition' */
  int32_T RateTransition1[3];          /* '<Root>/Rate Transition1' */
  int64_T xNrm;
  int64_T c_varargin_1;
  int64_T z0;
  int64_T x;
  int64_T y;
  int64_T xtmp;
  int64_T c_c;
  int64_T ytmp;
  int64_T b_c1;
  int64_T i;
  int64_T i1;
  int64_T i2;
  int64_T i3;
  int64_T c1;
  int64_T a__1;
  int64_T xN;
  int64_T xtmp_m;
  uint64_T u_c;
  uint64_T u1;
  int32_T k;
  int32_T idx_k;
  uint32_T RateTransition4;            /* '<Root>/Rate Transition4' */
  uint32_T idx;                        /* '<S7>/MATLAB Function_FixPt' */
  uint32_T n_norm;
  uint32_T s;
  uint32_T RateTransition2;            /* '<Root>/Rate Transition2' */
  boolean_T reset;                     /* '<S4>/INIT-RUN-CHART' */
  boolean_T collect;                   /* '<S4>/INIT-RUN-CHART' */
  boolean_T finalize;                  /* '<S4>/INIT-RUN-CHART' */
} B_tdsp_model_wrapper_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  int32_T DiscreteFIRFilter_circBuf;   /* '<S5>/Discrete FIR Filter' */
  uint32_T DelayInput1_DSTATE;         /* '<S2>/Delay Input1' */
  uint32_T UD_DSTATE;                  /* '<S3>/UD' */
  int32_T Delay_DSTATE[4];             /* '<S8>/Delay' */
  int32_T RateTransition_Buffer[3];    /* '<Root>/Rate Transition' */
  int32_T RateTransition1_Buffer[3];   /* '<Root>/Rate Transition1' */
  uint32_T RateTransition4_Buffer0;    /* '<Root>/Rate Transition4' */
  uint32_T RateTransition2_Buffer;     /* '<Root>/Rate Transition2' */
  int32_T g_sum[3];                    /* '<S9>/calc_init_FixPt' */
  uint32_T counter;                    /* '<S9>/calc_init_FixPt' */
  int32_T gb[3];                       /* '<S9>/calc_init_FixPt' */
  int32_T q[4];                        /* '<S9>/calc_init_FixPt' */
  int32_T psi;                         /* '<S9>/calc_init_FixPt' */
  int32_T a_sum[3];                    /* '<S9>/calc_init_FixPt' */
  int16_T DiscreteFIRFilter_states[217];/* '<S5>/Discrete FIR Filter' */
  uint8_T counter_i;                   /* '<S4>/INIT-RUN-CHART' */
  uint8_T is_active_c1_tdsp_model_wrapper;/* '<S4>/INIT-RUN-CHART' */
  uint8_T is_c1_tdsp_model_wrapper;    /* '<S4>/INIT-RUN-CHART' */
  boolean_T icLoad;                    /* '<S8>/Delay' */
} DW_tdsp_model_wrapper_T;

/* Zero-crossing (trigger) state */
typedef struct {
  ZCSigState Delay_Reset_ZCE;          /* '<S8>/Delay' */
} PrevZCX_tdsp_model_wrapper_T;

/* Constant parameters (default storage) */
typedef struct {
  /* Computed Parameter: DirectLookupTablenD_table
   * Referenced by: '<S5>/Direct Lookup Table (n-D)'
   */
  int16_T DirectLookupTablenD_table[21800];
} ConstP_tdsp_model_wrapper_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  int16_T audio_in;                    /* '<Root>/audio_in' */
  tdsp_data_container data_container;  /* '<Root>/data_container' */
} ExtU_tdsp_model_wrapper_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  int16_T audio_out;                   /* '<Root>/audio_out' */
} ExtY_tdsp_model_wrapper_T;

/* Real-time Model Data Structure */
struct tag_RTM_tdsp_model_wrapper_T {
  const char_T * volatile errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint16_T TID0_1;
    } RateInteraction;
  } Timing;
};

/* Block signals (default storage) */
extern B_tdsp_model_wrapper_T tdsp_model_wrapper_B;

/* Block states (default storage) */
extern DW_tdsp_model_wrapper_T tdsp_model_wrapper_DW;

/* Zero-crossing (trigger) state */
extern PrevZCX_tdsp_model_wrapper_T tdsp_model_wrapper_PrevZCX;

/* External inputs (root inport signals with default storage) */
extern ExtU_tdsp_model_wrapper_T tdsp_model_wrapper_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_tdsp_model_wrapper_T tdsp_model_wrapper_Y;

/* Constant parameters (default storage) */
extern const ConstP_tdsp_model_wrapper_T tdsp_model_wrapper_ConstP;

/* Model entry point functions */
extern void tdsp_model_wrapper_initialize(void);
extern void tdsp_model_wrapper_step0(void);/* Sample time: [2.08333e-05s, 0.0s] */
extern void tdsp_model_wrapper_step1(void);/* Sample time: [0.01s, 0.0s] */
extern void tdsp_model_wrapper_terminate(void);

/* Real-time Model object */
extern RT_MODEL_tdsp_model_wrapper_T *const tdsp_model_wrapper_M;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'tdsp_model_wrapper'
 * '<S1>'   : 'tdsp_model_wrapper/Degrees to Radians'
 * '<S2>'   : 'tdsp_model_wrapper/Detect Change'
 * '<S3>'   : 'tdsp_model_wrapper/Difference'
 * '<S4>'   : 'tdsp_model_wrapper/HEADTRACKING'
 * '<S5>'   : 'tdsp_model_wrapper/HRIR_SELECTION_AND_FILTERING'
 * '<S6>'   : 'tdsp_model_wrapper/HEADTRACKING/INIT-RUN-CHART'
 * '<S7>'   : 'tdsp_model_wrapper/HEADTRACKING/MATLAB Function'
 * '<S8>'   : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING'
 * '<S9>'   : 'tdsp_model_wrapper/HEADTRACKING/calc_init'
 * '<S10>'  : 'tdsp_model_wrapper/HEADTRACKING/MATLAB Function/MATLAB Function_FixPt'
 * '<S11>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_delta_q_gyro'
 * '<S12>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_q_accel_body'
 * '<S13>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_q_accel_world'
 * '<S14>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_q_cf'
 * '<S15>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_q_gyro_orientaion'
 * '<S16>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_q_orientation'
 * '<S17>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/normalization'
 * '<S18>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/qn_to_theta_z'
 * '<S19>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_delta_q_gyro/calc_delta_q_gyro_FixPt'
 * '<S20>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_q_accel_body/calc_q_accel_body_FixPt'
 * '<S21>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_q_accel_world/calc_q_accel_world_FixPt'
 * '<S22>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_q_cf/calc_q_cf_FixPt'
 * '<S23>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_q_gyro_orientaion/calc_q_gyro_orientaion_FixPt'
 * '<S24>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/calc_q_orientation/calc_q_orientation_FixPt'
 * '<S25>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/normalization/normalization_FixPt'
 * '<S26>'  : 'tdsp_model_wrapper/HEADTRACKING/RUN_CF_HEADTRACKING/qn_to_theta_z/qn_to_theta_z_FixPt'
 * '<S27>'  : 'tdsp_model_wrapper/HEADTRACKING/calc_init/calc_init_FixPt'
 */
#endif                                 /* tdsp_model_wrapper_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
