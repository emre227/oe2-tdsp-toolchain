/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: tdsp_model_wrapper_private.h
 *
 * Code generated for Simulink model 'tdsp_model_wrapper'.
 *
 * Model version                  : 1.157
 * Simulink Coder version         : 25.1 (R2025a) 21-Nov-2024
 * C/C++ source code generated on : Thu Nov 26 16:23:51 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Custom Processor->Custom Processor
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef tdsp_model_wrapper_private_h_
#define tdsp_model_wrapper_private_h_
#include "rtwtypes.h"
#include "multiword_types.h"
#include "zero_crossing_types.h"
#include "tdsp_model_wrapper_types.h"
#include "tdsp_model_wrapper.h"
#ifndef UCHAR_MAX
#include <limits.h>
#endif

#if ( UCHAR_MAX != (0xFFU) ) || ( SCHAR_MAX != (0x7F) )
#error Code was generated for compiler with different sized uchar/char. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( USHRT_MAX != (0xFFFFU) ) || ( SHRT_MAX != (0x7FFF) )
#error Code was generated for compiler with different sized ushort/short. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( UINT_MAX != (0xFFFFFFFFU) ) || ( INT_MAX != (0x7FFFFFFF) )
#error Code was generated for compiler with different sized uint/int. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

#if ( ULONG_MAX != (0xFFFFFFFFU) ) || ( LONG_MAX != (0x7FFFFFFF) )
#error Code was generated for compiler with different sized ulong/long. \
Consider adjusting Test hardware word size settings on the \
Hardware Implementation pane to match your compiler word sizes as \
defined in limits.h of the compiler. Alternatively, you can \
select the Test hardware is the same as production hardware option and \
select the Enable portable word sizes option on the Code Generation > \
Verification pane for ERT based targets, which will disable the \
preprocessor word size checks.
#endif

/* Skipping ulong_long/long_long check: insufficient preprocessor integer range. */
extern uint64_T sMultiWord2uLongSat(const uint64_T u1[], int32_T n1);
extern void sMultiWord2uMultiWordSat(const uint64_T u1[], int32_T n1, uint64_T
  y[], int32_T n);
extern void sMultiWordShrNear(const uint64_T u1[], int32_T n1, uint32_T n2,
  uint64_T y[], int32_T n);
extern void sMultiWordShr(const uint64_T u1[], int32_T n1, uint32_T n2, uint64_T
  y[], int32_T n);
extern void sMultiWord2sMultiWordSat(const uint64_T u1[], int32_T n1, uint64_T
  y[], int32_T n);
extern void sMultiWordShl(const uint64_T u1[], int32_T n1, uint32_T n2, uint64_T
  y[], int32_T n);
extern void sMultiWord2MultiWord(const uint64_T u1[], int32_T n1, uint64_T y[],
  int32_T n);
extern void MultiWordAdd(const uint64_T u1[], const uint64_T u2[], uint64_T y[],
  int32_T n);
extern void MultiWordSignedWrap(const uint64_T u1[], int32_T n1, uint32_T n2,
  uint64_T y[]);
extern void sLong2MultiWord(int64_T u, uint64_T y[], int32_T n);
extern void ssuMultiWordMul(const uint64_T u1[], int32_T n1, const uint64_T u2[],
  int32_T n2, uint64_T y[], int32_T n);
extern void MultiWordUnsignedWrap(const uint64_T u1[], int32_T n1, uint32_T n2,
  uint64_T y[]);
extern void uMultiWordShl(const uint64_T u1[], int32_T n1, uint32_T n2, uint64_T
  y[], int32_T n);
extern void uMultiWordShr(const uint64_T u1[], int32_T n1, uint32_T n2, uint64_T
  y[], int32_T n);
extern int64_T MultiWord2sLong(const uint64_T u[]);
extern void MultiWordSub(const uint64_T u1[], const uint64_T u2[], uint64_T y[],
  int32_T n);
extern int64_T sMultiWord2sLongSat(const uint64_T u1[], int32_T n1);
extern void sMultiWordMul(const uint64_T u1[], int32_T n1, const uint64_T u2[],
  int32_T n2, uint64_T y[], int32_T n);
extern void sMultiWordDivZero(const uint64_T u1[], int32_T n1, const uint64_T
  u2[], int32_T n2, uint64_T y1[], int32_T m1, uint64_T y2[], int32_T m2,
  uint64_T t1[], int32_T l1, uint64_T t2[], int32_T l2);
extern void MultiWordNeg(const uint64_T u1[], uint64_T y[], int32_T n);
extern void MultiWordSetSignedMin(uint64_T y[], int32_T n);
extern void MultiWordSetSignedMax(uint64_T y[], int32_T n);
extern int32_T uMultiWordDiv(uint64_T a[], int32_T na, uint64_T b[], int32_T nb,
  uint64_T q[], int32_T nq, uint64_T r[], int32_T nr);
extern void uLong2MultiWord(uint64_T u, uint64_T y[], int32_T n);
extern boolean_T sMultiWordLt(const uint64_T u1[], const uint64_T u2[], int32_T
  n);
extern int32_T sMultiWordCmp(const uint64_T u1[], const uint64_T u2[], int32_T n);
extern void sMultiWordShrCeil(const uint64_T u1[], int32_T n1, uint32_T n2,
  uint64_T y[], int32_T n);
extern int64_T div_nde_s64_floor(int64_T numerator, int64_T denominator);
extern int64_T div_s64su32(int32_T numerator, uint32_T denominator);

#endif                                 /* tdsp_model_wrapper_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
