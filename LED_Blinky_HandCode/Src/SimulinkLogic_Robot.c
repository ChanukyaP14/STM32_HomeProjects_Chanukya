/*
 * File: SimulinkLogic_Robot.c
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

#include "SimulinkLogic_Robot.h"
#include <math.h>
#include "rtwtypes.h"
#include "SysTick_Config.h"

/* Exported data definition */

/* Const memory section */
/* Definition for custom storage class: Const */
const real32_T Kd = 0.0F;                /* Referenced by:
                                           * '<S1>/Gain2'
                                           * '<S1>/Gain5'
                                           */
const real32_T Ki = 1.0F;                /* Referenced by:
                                           * '<S1>/Gain'
                                           * '<S1>/Gain3'
                                           */
const real32_T Kp = 1.0F;                /* Referenced by:
                                           * '<S1>/Gain1'
                                           * '<S1>/Gain4'
                                           */
const real32_T LowPass_Gain = 1.0F;     /* Referenced by: '<S6>/K' */
const real32_T LowPass_TimeConst = 1.0F;/* Referenced by: '<S7>/Time constant' */
#define THETA_DEG  8.4F
#define PI_F       3.14159265F

const real32_T Theta = THETA_DEG * (PI_F / 180.0F);   /* = 0.5236 rad */           /* Referenced by: '<S1>/Constant' */
/* Block signals (default storage) */
B_SimulinkLogic_Robot_T SimulinkLogic_Robot_B;

/* Block states (default storage) */
DW_SimulinkLogic_Robot_T SimulinkLogic_Robot_DW;

/* External inputs (root inport signals with default storage) */
ExtU_SimulinkLogic_Robot_T SimulinkLogic_Robot_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_SimulinkLogic_Robot_T SimulinkLogic_Robot_Y;


/* Constant parameters (default storage) */
const ConstB_SimulinkLogic_Robot_T SimulinkLogic_Robot_ConstB = {
  /* Computed Parameter: Compare
   * Referenced by: '<S10>/Compare'
   */
  true
};
/* Real-time model */
static RT_MODEL_SimulinkLogic_Robot_T SimulinkLogic_Robot_M_;
RT_MODEL_SimulinkLogic_Robot_T *const SimulinkLogic_Robot_M =
  &SimulinkLogic_Robot_M_;

/* Model step function for TID1 */
void PeriodicCaller(void)               /* Explicit Task: PeriodicCaller */
{
  real_T rtb_Add2;
  real_T rtb_DiscreteTimeIntegrator2;
  real_T rtb_TSamp;
  real_T rtb_TSamp_d;
  real_T u0;
  real32_T rtb_K;
  real32_T rtb_Max;
  boolean_T rtb_LogicalOperator;

  /* RootInportFunctionCallGenerator generated from: '<Root>/PeriodicCaller' incorporates:
   *  SubSystem: '<Root>/Function-Call Subsystem'
   */

  /* Logic: '<S7>/Logical Operator' incorporates:
   *  Constant: '<S11>/Constant'
   *  Constant: '<S7>/Time constant'
   *  RelationalOperator: '<S11>/Compare'
   *  Sum: '<S7>/Sum1'
   */
  rtb_LogicalOperator = ((LowPass_TimeConst - SimulinkLogic_Robot_B.Probe[0] <=
    0.0F) && SimulinkLogic_Robot_ConstB.Compare);

  /* Gain: '<S6>/K' incorporates:
   *  DiscreteIntegrator: '<S1>/Discrete-Time Integrator1'
   */
  rtb_K = LowPass_Gain * SimulinkLogic_Robot_DW.DiscreteTimeIntegrator1_DSTATE;

  /* DiscreteIntegrator: '<S13>/Integrator' */
  if (SimulinkLogic_Robot_DW.Integrator_IC_LOADING != 0) {
    SimulinkLogic_Robot_DW.Integrator_DSTATE = rtb_K;
  }

  if (rtb_LogicalOperator || (SimulinkLogic_Robot_DW.Integrator_PrevResetState
       != 0)) {
    SimulinkLogic_Robot_DW.Integrator_DSTATE = rtb_K;
  }

  /* Sum: '<S1>/Add4' incorporates:
   *  DiscreteIntegrator: '<S13>/Integrator'
   *  Inport: '<Root>/Enc_M2'
   */
  rtb_DiscreteTimeIntegrator2 = SimulinkLogic_Robot_DW.Integrator_DSTATE -
    SimulinkLogic_Robot_U.Enc_M2;

  /* SampleTimeMath: '<S5>/TSamp'
   *
   * About '<S5>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  rtb_TSamp = rtb_DiscreteTimeIntegrator2 * (1.0 / MODEL_TS_D);

  /* Sum: '<S1>/Add5' incorporates:
   *  DiscreteIntegrator: '<S1>/Discrete-Time Integrator3'
   *  Gain: '<S1>/Gain3'
   *  Gain: '<S1>/Gain4'
   *  Gain: '<S1>/Gain5'
   *  Sum: '<S5>/Diff'
   *  UnitDelay: '<S5>/UD'
   *
   * Block description for '<S5>/Diff':
   *
   *  Add in CPU
   *
   * Block description for '<S5>/UD':
   *
   *  Store in Global RAM
   */
  u0 = ((rtb_TSamp - SimulinkLogic_Robot_DW.UD_DSTATE) * Kd + Kp *
        rtb_DiscreteTimeIntegrator2) + Ki *
    SimulinkLogic_Robot_DW.DiscreteTimeIntegrator3_DSTATE;

  /* Saturate: '<S1>/Saturation1' */
  if (u0 > 1.0) {
    /* Outport: '<Root>/Req_M2' */
    SimulinkLogic_Robot_Y.Req_M2 = 1.0F;
  } else if (u0 < 0.0) {
    /* Outport: '<Root>/Req_M2' */
    SimulinkLogic_Robot_Y.Req_M2 = 0.0F;
  } else {
    /* Outport: '<Root>/Req_M2' */
    SimulinkLogic_Robot_Y.Req_M2 = (real32_T)u0;
  }

  /* End of Saturate: '<S1>/Saturation1' */

  /* Sum: '<S1>/Add2' incorporates:
   *  DiscreteIntegrator: '<S13>/Integrator'
   *  Inport: '<Root>/Enc_M1'
   */
  rtb_Add2 = SimulinkLogic_Robot_DW.Integrator_DSTATE -
    SimulinkLogic_Robot_U.Enc_M1;

  /* SampleTimeMath: '<S4>/TSamp'
   *
   * About '<S4>/TSamp':
   *  y = u * K where K = 1 / ( w * Ts )
   */
  rtb_TSamp_d = rtb_Add2 * (1.0 / MODEL_TS_D);

  /* Sum: '<S1>/Add3' incorporates:
   *  DiscreteIntegrator: '<S1>/Discrete-Time Integrator2'
   *  Gain: '<S1>/Gain'
   *  Gain: '<S1>/Gain1'
   *  Gain: '<S1>/Gain2'
   *  Sum: '<S4>/Diff'
   *  UnitDelay: '<S4>/UD'
   *
   * Block description for '<S4>/Diff':
   *
   *  Add in CPU
   *
   * Block description for '<S4>/UD':
   *
   *  Store in Global RAM
   */
  u0 = ((rtb_TSamp_d - SimulinkLogic_Robot_DW.UD_DSTATE_d) * Kd + Kp * rtb_Add2)
    + Ki * SimulinkLogic_Robot_DW.DiscreteTimeIntegrator2_DSTATE;

  /* Saturate: '<S1>/Saturation' */
  if (u0 > 1.0) {
    /* Outport: '<Root>/Req_M1' */
    SimulinkLogic_Robot_Y.Req_M1 = 1.0F;
  } else if (u0 < 0.0) {
    /* Outport: '<Root>/Req_M1' */
    SimulinkLogic_Robot_Y.Req_M1 = 0.0F;
  } else {
    /* Outport: '<Root>/Req_M1' */
    SimulinkLogic_Robot_Y.Req_M1 = (real32_T)u0;
  }

  /* End of Saturate: '<S1>/Saturation' */

  /* MinMax: '<S7>/Max' incorporates:
   *  Constant: '<S7>/Time constant'
   */
  rtb_Max = fmaxf(SimulinkLogic_Robot_B.Probe[0], LowPass_TimeConst);

  /* Update for DiscreteIntegrator: '<S1>/Discrete-Time Integrator1' incorporates:
   *  Constant: '<S1>/Constant'
   *  Inport: '<Root>/In_Accel_Y'
   *  Inport: '<Root>/In_Accel_Z'
   *  Product: '<S1>/Product1'
   *  Product: '<S1>/Product2'
   *  Sum: '<S1>/Add1'
   *  Trigonometry: '<S1>/Cos'
   *  Trigonometry: '<S1>/Cos1'
   */
  SimulinkLogic_Robot_DW.DiscreteTimeIntegrator1_DSTATE += (- sinf(Theta) *
    SimulinkLogic_Robot_U.In_Accel_Z + SimulinkLogic_Robot_U.In_Accel_Y * cosf
  (Theta)) * MODEL_TS_F;

  /* Update for DiscreteIntegrator: '<S13>/Integrator' incorporates:
   *  Fcn: '<S7>/Avoid Divide by Zero'
   *  Product: '<S6>/1//T'
   *  Sum: '<S6>/Sum1'
   */
  SimulinkLogic_Robot_DW.Integrator_IC_LOADING = 0U;
  SimulinkLogic_Robot_DW.Integrator_DSTATE += 1.0F / ((real32_T)(rtb_Max == 0.0F)
    * 2.22044605e-16F + rtb_Max) * (rtb_K -
    SimulinkLogic_Robot_DW.Integrator_DSTATE) * MODEL_TS_F;
  SimulinkLogic_Robot_DW.Integrator_PrevResetState = (int8_T)rtb_LogicalOperator;

  /* Update for UnitDelay: '<S5>/UD'
   *
   * Block description for '<S5>/UD':
   *
   *  Store in Global RAM
   */
  SimulinkLogic_Robot_DW.UD_DSTATE = rtb_TSamp;

  /* Switch: '<S1>/Switch1' incorporates:
   *  Constant: '<S1>/Constant3'
   *  Constant: '<S2>/Constant'
   *  Logic: '<S1>/AND'
   *  Outport: '<Root>/Req_M2'
   *  RelationalOperator: '<S1>/Equal1'
   *  RelationalOperator: '<S2>/Compare'
   */
  if ((rtb_DiscreteTimeIntegrator2 >= 0.0) && (SimulinkLogic_Robot_Y.Req_M2 ==
       1.0F)) {
    rtb_DiscreteTimeIntegrator2 = 0.0;
  }

  /* Update for DiscreteIntegrator: '<S1>/Discrete-Time Integrator3' incorporates:
   *  Switch: '<S1>/Switch1'
   */
  SimulinkLogic_Robot_DW.DiscreteTimeIntegrator3_DSTATE += MODEL_TS_D *
    rtb_DiscreteTimeIntegrator2;

  /* Update for UnitDelay: '<S4>/UD'
   *
   * Block description for '<S4>/UD':
   *
   *  Store in Global RAM
   */
  SimulinkLogic_Robot_DW.UD_DSTATE_d = rtb_TSamp_d;

  /* Switch: '<S1>/Switch' incorporates:
   *  Constant: '<S1>/Constant1'
   *  Constant: '<S1>/Constant2'
   *  Constant: '<S3>/Constant'
   *  Logic: '<S1>/AND1'
   *  Outport: '<Root>/Req_M1'
   *  RelationalOperator: '<S1>/Equal'
   *  RelationalOperator: '<S3>/Compare'
   */
  if ((rtb_Add2 >= 0.0) && (SimulinkLogic_Robot_Y.Req_M1 == 1.0F)) {
    rtb_Add2 = 0.0;
  }

  /* Update for DiscreteIntegrator: '<S1>/Discrete-Time Integrator2' incorporates:
   *  Switch: '<S1>/Switch'
   */
  SimulinkLogic_Robot_DW.DiscreteTimeIntegrator2_DSTATE += MODEL_TS_D * rtb_Add2;

  /* End of Outputs for RootInportFunctionCallGenerator generated from: '<Root>/PeriodicCaller' */
}

/* Model initialize function */
void SimulinkLogic_Robot_initialize(void)
{
  /* SystemInitialize for RootInportFunctionCallGenerator generated from: '<Root>/PeriodicCaller' incorporates:
   *  SubSystem: '<Root>/Function-Call Subsystem'
   */

  /* Start for Probe: '<S7>/Probe' */
  SimulinkLogic_Robot_B.Probe[0] = MODEL_TS_F;
  SimulinkLogic_Robot_B.Probe[1] = 0.0F;

  /* InitializeConditions for DiscreteIntegrator: '<S13>/Integrator' */
  SimulinkLogic_Robot_DW.Integrator_IC_LOADING = 1U;
  SimulinkLogic_Robot_DW.DiscreteTimeIntegrator2_DSTATE = 1U; // Trying to add init values to req calculation so that robot can assume to be at 100% at start
  SimulinkLogic_Robot_DW.DiscreteTimeIntegrator3_DSTATE = 1U; // Trying to add init values to req calculation so that robot can assume to be at 100% at start

  /* End of SystemInitialize for RootInportFunctionCallGenerator generated from: '<Root>/PeriodicCaller' */
}

/* Model terminate function */
void SimulinkLogic_Robot_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
