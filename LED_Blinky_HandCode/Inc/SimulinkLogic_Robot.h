/*
 * File: SimulinkLogic_Robot.h
 *
 * Code generated for Simulink model 'SimulinkLogic_Robot'.
 *
 * Model version                  : 1.22
 * Simulink Coder version         : 24.2 (R2024b) 21-Jun-2024
 * C/C++ source code generated on : Mon Aug 17 19:14:35 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef SimulinkLogic_Robot_h_
#define SimulinkLogic_Robot_h_
#ifndef SimulinkLogic_Robot_COMMON_INCLUDES_
#define SimulinkLogic_Robot_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                             /* SimulinkLogic_Robot_COMMON_INCLUDES_ */

#include "SimulinkLogic_Robot_types.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)        ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)   ((rtm)->errorStatus = (val))
#endif

#define MODEL_TS_ms 100
#define MODEL_TS_F  ((float)MODEL_TS_ms / 1000.0f)
#define MODEL_TS_D  ((double)MODEL_TS_ms / 1000.0)

/* Block signals (default storage) */
typedef struct {
  real32_T Probe[2];                  /* '<S7>/Probe' */
} B_SimulinkLogic_Robot_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T UD_DSTATE;                   /* '<S5>/UD' */
  real_T DiscreteTimeIntegrator3_DSTATE;/* '<S1>/Discrete-Time Integrator3' */
  real_T UD_DSTATE_d;                 /* '<S4>/UD' */
  real_T DiscreteTimeIntegrator2_DSTATE;/* '<S1>/Discrete-Time Integrator2' */
  real32_T DiscreteTimeIntegrator1_DSTATE;/* '<S1>/Discrete-Time Integrator1' */
  real32_T Integrator_DSTATE;         /* '<S13>/Integrator' */
  int8_T Integrator_PrevResetState;   /* '<S13>/Integrator' */
  uint8_T Integrator_IC_LOADING;      /* '<S13>/Integrator' */
} DW_SimulinkLogic_Robot_T;

/* Invariant block signals (default storage) */
typedef struct {
  const boolean_T Compare;            /* '<S10>/Compare' */
} ConstB_SimulinkLogic_Robot_T;

/* External inputs (root inport signals with default storage) */
typedef struct {
  real_T In_Accel_X;                  /* '<Root>/In_Accel_X' */
  real32_T In_Accel_Y;                /* '<Root>/In_Accel_Y' */
  real32_T In_Accel_Z;                /* '<Root>/In_Accel_Z' */
  real_T Enc_M1;                      /* '<Root>/Enc_M1' */
  real_T Enc_M2;                      /* '<Root>/Enc_M2' */
} ExtU_SimulinkLogic_Robot_T;

/* External outputs (root outports fed by signals with default storage) */
typedef struct {
  real32_T Req_M1;                    /* '<Root>/Req_M1' */
  real32_T Req_M2;                    /* '<Root>/Req_M2' */
} ExtY_SimulinkLogic_Robot_T;

/* Real-time Model Data Structure */
struct tag_RTM_SimulinkLogic_Robot_T {
  const char_T * volatile errorStatus;
};

/* Block signals (default storage) */
extern B_SimulinkLogic_Robot_T SimulinkLogic_Robot_B;

/* Block states (default storage) */
extern DW_SimulinkLogic_Robot_T SimulinkLogic_Robot_DW;

/* External inputs (root inport signals with default storage) */
extern ExtU_SimulinkLogic_Robot_T SimulinkLogic_Robot_U;

/* External outputs (root outports fed by signals with default storage) */
extern ExtY_SimulinkLogic_Robot_T SimulinkLogic_Robot_Y;
extern const ConstB_SimulinkLogic_Robot_T SimulinkLogic_Robot_ConstB;/* constant block i/o */

/* Model entry point functions */
extern void SimulinkLogic_Robot_initialize(void);
extern void SimulinkLogic_Robot_terminate(void);

/* Exported entry point function */
extern void PeriodicCaller(void);       /* Explicit Task: PeriodicCaller */

/* Exported data declaration */

/* Const memory section */
/* Declaration for custom storage class: Const */
extern const real32_T Kd;             /* Referenced by:
                                       * '<S1>/Gain2'
                                       * '<S1>/Gain5'
                                       */
extern const real32_T Ki;             /* Referenced by:
                                       * '<S1>/Gain'
                                       * '<S1>/Gain3'
                                       */
extern const real32_T Kp;             /* Referenced by:
                                       * '<S1>/Gain1'
                                       * '<S1>/Gain4'
                                       */
extern const real32_T LowPass_Gain;   /* Referenced by: '<S6>/K' */
extern const real32_T LowPass_TimeConst;/* Referenced by: '<S7>/Time constant' */
extern const real32_T Theta;          /* Referenced by: '<S1>/Constant' */

/* Real-time Model object */
extern RT_MODEL_SimulinkLogic_Robot_T *const SimulinkLogic_Robot_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S1>/Add' : Unused code path elimination
 * Block '<S4>/Data Type Duplicate' : Unused code path elimination
 * Block '<S5>/Data Type Duplicate' : Unused code path elimination
 * Block '<S1>/Discrete-Time Integrator' : Unused code path elimination
 * Block '<S1>/Product' : Unused code path elimination
 * Block '<S1>/Product3' : Unused code path elimination
 * Block '<S13>/Saturation' : Eliminated Saturate block
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model. For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'SimulinkLogic_Robot'
 * '<S1>'   : 'SimulinkLogic_Robot/Function-Call Subsystem'
 * '<S2>'   : 'SimulinkLogic_Robot/Function-Call Subsystem/Compare To Constant'
 * '<S3>'   : 'SimulinkLogic_Robot/Function-Call Subsystem/Compare To Constant1'
 * '<S4>'   : 'SimulinkLogic_Robot/Function-Call Subsystem/Discrete Derivative1'
 * '<S5>'   : 'SimulinkLogic_Robot/Function-Call Subsystem/Discrete Derivative2'
 * '<S6>'   : 'SimulinkLogic_Robot/Function-Call Subsystem/Low-Pass Filter (Discrete or Continuous)'
 * '<S7>'   : 'SimulinkLogic_Robot/Function-Call Subsystem/Low-Pass Filter (Discrete or Continuous)/Enable//disable time constant'
 * '<S8>'   : 'SimulinkLogic_Robot/Function-Call Subsystem/Low-Pass Filter (Discrete or Continuous)/Initialization'
 * '<S9>'   : 'SimulinkLogic_Robot/Function-Call Subsystem/Low-Pass Filter (Discrete or Continuous)/Integrator (Discrete or Continuous)'
 * '<S10>'  : 'SimulinkLogic_Robot/Function-Call Subsystem/Low-Pass Filter (Discrete or Continuous)/Enable//disable time constant/Compare To Constant'
 * '<S11>'  : 'SimulinkLogic_Robot/Function-Call Subsystem/Low-Pass Filter (Discrete or Continuous)/Enable//disable time constant/Compare To Zero'
 * '<S12>'  : 'SimulinkLogic_Robot/Function-Call Subsystem/Low-Pass Filter (Discrete or Continuous)/Initialization/Init_u'
 * '<S13>'  : 'SimulinkLogic_Robot/Function-Call Subsystem/Low-Pass Filter (Discrete or Continuous)/Integrator (Discrete or Continuous)/Discrete'
 */
#endif                                 /* SimulinkLogic_Robot_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */