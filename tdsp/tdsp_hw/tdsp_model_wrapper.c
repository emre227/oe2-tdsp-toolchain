/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: tdsp_model_wrapper.c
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

#include "tdsp_model_wrapper.h"
#include "rtwtypes.h"
#include "multiword_types.h"
#include <string.h>
#include "tdsp_model_wrapper_private.h"
#include "zero_crossing_types.h"

/* Named constants for Chart: '<S4>/INIT-RUN-CHART' */
#define tdsp_model_w_IN_NO_ACTIVE_CHILD ((uint8_T)0U)
#define tdsp_model_wrapper_IN_INIT     ((uint8_T)1U)
#define tdsp_model_wrapper_IN_RUN      ((uint8_T)2U)

/* Block signals (default storage) */
B_tdsp_model_wrapper_T tdsp_model_wrapper_B;

/* Block states (default storage) */
DW_tdsp_model_wrapper_T tdsp_model_wrapper_DW;

/* Previous zero-crossings (trigger) states */
PrevZCX_tdsp_model_wrapper_T tdsp_model_wrapper_PrevZCX;

/* External inputs (root inport signals with default storage) */
ExtU_tdsp_model_wrapper_T tdsp_model_wrapper_U;

/* External outputs (root outports fed by signals with default storage) */
ExtY_tdsp_model_wrapper_T tdsp_model_wrapper_Y;

/* Real-time model */
static RT_MODEL_tdsp_model_wrapper_T tdsp_model_wrapper_M_;
RT_MODEL_tdsp_model_wrapper_T *const tdsp_model_wrapper_M =
  &tdsp_model_wrapper_M_;

/* Forward declaration for local functions */
static int64_T tdsp_model_wrap_localCORDICSQRT(int64_T v);
static int32_T tdsp_model_wrapper_cordicatan2(int32_T y, int32_T x);
static void eml_al_cordic_quad_correction_b(uint64_T theta, boolean_T
  *needToNegate, int64_T *theta_in_range);
static void cordic_rotation_kernel_private(int64_T *x, int64_T *y, int64_T z);
static int32_T tdsp_model_wr_iScalarCordicACos(int32_T cosValue, int16_T nIters,
  const int32_T LUT[30]);
static void eml_al_cordic_quad_correctio_bz(int64_T theta, boolean_T
  *needToNegate, int64_T *theta_in_range);
static void cordic_rotation_kernel_privat_m(int64_T *x, int64_T *y, int64_T z);
uint64_T sMultiWord2uLongSat(const uint64_T u1[], int32_T n1)
{
  uint64_T ret;
  sMultiWord2uMultiWordSat(u1, n1, &ret, 1);
  return ret;
}

void sMultiWord2uMultiWordSat(const uint64_T u1[], int32_T n1, uint64_T y[],
  int32_T n)
{
  uint64_T ys;
  int32_T i;
  int32_T nc;
  boolean_T doSaturation;
  ys = (u1[n1 - 1] & 9223372036854775808ULL) != 0ULL ? MAX_uint64_T : 0ULL;
  doSaturation = (ys != 0ULL);
  i = n1 - 1;
  while ((!doSaturation) && (i >= n)) {
    doSaturation = (u1[i] != 0ULL);
    i--;
  }

  if (doSaturation) {
    ys = ~ys;
    for (i = 0; i < n; i++) {
      y[i] = ys;
    }
  } else {
    nc = n1 < n ? n1 : n;
    for (i = 0; i < nc; i++) {
      y[i] = u1[i];
    }

    while (i < n) {
      y[i] = ys;
      i++;
    }
  }
}

void sMultiWordShrNear(const uint64_T u1[], int32_T n1, uint32_T n2, uint64_T y[],
  int32_T n)
{
  int32_T nb;
  boolean_T doNearest;
  nb = (int32_T)((n2 - 1U) >> 6);
  if (nb < n1) {
    doNearest = ((1ULL << ((n2 - (uint32_T)(nb << 6)) - 1U) & u1[nb]) != 0ULL);
  } else {
    doNearest = (((u1[n1 - 1] & 9223372036854775808ULL) != 0ULL ? MAX_uint64_T :
                  0ULL) != 0ULL);
  }

  sMultiWordShr(u1, n1, n2, y, n);
  nb = 0;
  while (doNearest && (nb < n)) {
    y[nb]++;
    if (y[nb] != 0ULL) {
      doNearest = false;
    }

    nb++;
  }
}

void sMultiWordShr(const uint64_T u1[], int32_T n1, uint32_T n2, uint64_T y[],
                   int32_T n)
{
  uint64_T u1i;
  uint64_T yi;
  uint64_T ys;
  int32_T i;
  int32_T i1;
  int32_T nb;
  int32_T nc;
  uint32_T nr;
  nb = (int32_T)(n2 >> 6);
  i = 0;
  ys = (u1[n1 - 1] & 9223372036854775808ULL) != 0ULL ? MAX_uint64_T : 0ULL;
  if (nb < n1) {
    nc = n + nb;
    if (nc > n1) {
      nc = n1;
    }

    nr = n2 - ((uint32_T)nb << 6);
    if (nr > 0U) {
      u1i = u1[nb];
      for (i1 = nb + 1; i1 < nc; i1++) {
        yi = u1i >> nr;
        u1i = u1[i1];
        y[i] = u1i << (64U - nr) | yi;
        i++;
      }

      y[i] = (nc < n1 ? u1[nc] : ys) << (64U - nr) | u1i >> nr;
      i++;
    } else {
      for (i1 = nb; i1 < nc; i1++) {
        y[i] = u1[i1];
        i++;
      }
    }
  }

  while (i < n) {
    y[i] = ys;
    i++;
  }
}

void sMultiWord2sMultiWordSat(const uint64_T u1[], int32_T n1, uint64_T y[],
  int32_T n)
{
  uint64_T ys;
  int32_T i;
  int32_T nm1;
  boolean_T doSaturation = false;
  nm1 = n - 1;
  ys = (u1[n1 - 1] & 9223372036854775808ULL) != 0ULL ? MAX_uint64_T : 0ULL;
  if (n1 > n) {
    doSaturation = (((u1[n1 - 1] ^ u1[n - 1]) & 9223372036854775808ULL) != 0ULL);
    i = n1 - 1;
    while ((!doSaturation) && (i >= n)) {
      doSaturation = (u1[i] != ys);
      i--;
    }
  }

  if (doSaturation) {
    ys = ~ys;
    for (i = 0; i < nm1; i++) {
      y[i] = ys;
    }

    y[i] = ys ^ 9223372036854775808ULL;
  } else {
    nm1 = n1 < n ? n1 : n;
    for (i = 0; i < nm1; i++) {
      y[i] = u1[i];
    }

    while (i < n) {
      y[i] = ys;
      i++;
    }
  }
}

void sMultiWordShl(const uint64_T u1[], int32_T n1, uint32_T n2, uint64_T y[],
                   int32_T n)
{
  uint64_T u1i;
  uint64_T yi;
  uint64_T ys;
  int32_T i;
  int32_T nb;
  int32_T nc;
  uint32_T nl;
  nb = (int32_T)(n2 >> 6);
  ys = (u1[n1 - 1] & 9223372036854775808ULL) != 0ULL ? MAX_uint64_T : 0ULL;
  nc = nb > n ? n : nb;
  u1i = 0ULL;
  for (i = 0; i < nc; i++) {
    y[i] = 0ULL;
  }

  if (nb < n) {
    nl = n2 - ((uint32_T)nb << 6);
    nb += n1;
    if (nb > n) {
      nb = n;
    }

    nb -= i;
    if (nl > 0U) {
      for (nc = 0; nc < nb; nc++) {
        yi = u1i >> (64U - nl);
        u1i = u1[nc];
        y[i] = u1i << nl | yi;
        i++;
      }

      if (i < n) {
        y[i] = u1i >> (64U - nl) | ys << nl;
        i++;
      }
    } else {
      for (nc = 0; nc < nb; nc++) {
        y[i] = u1[nc];
        i++;
      }
    }
  }

  while (i < n) {
    y[i] = ys;
    i++;
  }
}

void sMultiWord2MultiWord(const uint64_T u1[], int32_T n1, uint64_T y[], int32_T
  n)
{
  uint64_T u1i;
  int32_T i;
  int32_T nm;
  nm = n1 < n ? n1 : n;
  for (i = 0; i < nm; i++) {
    y[i] = u1[i];
  }

  if (n > n1) {
    u1i = (u1[n1 - 1] & 9223372036854775808ULL) != 0ULL ? MAX_uint64_T : 0ULL;
    for (i = nm; i < n; i++) {
      y[i] = u1i;
    }
  }
}

void MultiWordAdd(const uint64_T u1[], const uint64_T u2[], uint64_T y[],
                  int32_T n)
{
  uint64_T carry = 0ULL;
  uint64_T u1i;
  uint64_T yi;
  int32_T i;
  for (i = 0; i < n; i++) {
    u1i = u1[i];
    yi = (u1i + u2[i]) + carry;
    y[i] = yi;
    carry = carry != 0ULL ? (uint64_T)(yi <= u1i) : (uint64_T)(yi < u1i);
  }
}

void MultiWordSignedWrap(const uint64_T u1[], int32_T n1, uint32_T n2, uint64_T
  y[])
{
  uint64_T mask;
  uint64_T ys;
  int32_T i;
  int32_T n1m1;
  n1m1 = n1 - 1;
  for (i = 0; i < n1m1; i++) {
    y[i] = u1[i];
  }

  mask = 1ULL << (63U - n2);
  ys = (u1[n1 - 1] & mask) != 0ULL ? MAX_uint64_T : 0ULL;
  mask = (mask << 1U) - 1ULL;
  y[n1 - 1] = (u1[n1 - 1] & mask) | (~mask & ys);
}

void sLong2MultiWord(int64_T u, uint64_T y[], int32_T n)
{
  uint64_T yi;
  int32_T i;
  y[0] = (uint64_T)u;
  yi = u < 0LL ? MAX_uint64_T : 0ULL;
  for (i = 1; i < n; i++) {
    y[i] = yi;
  }
}

void ssuMultiWordMul(const uint64_T u1[], int32_T n1, const uint64_T u2[],
                     int32_T n2, uint64_T y[], int32_T n)
{
  uint64_T a0;
  uint64_T a1;
  uint64_T b1;
  uint64_T cb;
  uint64_T cb1;
  uint64_T u1i;
  uint64_T w01;
  uint64_T w10;
  uint64_T yk;
  int32_T i;
  int32_T j;
  int32_T k;
  int32_T ni;
  boolean_T isNegative1;
  isNegative1 = ((u1[n1 - 1] & 9223372036854775808ULL) != 0ULL);
  cb1 = 1ULL;

  /* Initialize output to zero */
  for (k = 0; k < n; k++) {
    y[k] = 0ULL;
  }

  for (i = 0; i < n1; i++) {
    cb = 0ULL;
    u1i = u1[i];
    if (isNegative1) {
      u1i = ~u1i + cb1;
      cb1 = (uint64_T)(u1i < cb1);
    }

    a1 = u1i >> 32U;
    a0 = u1i & 4294967295ULL;
    ni = n - i;
    ni = n2 <= ni ? n2 : ni;
    k = i;
    for (j = 0; j < ni; j++) {
      u1i = u2[j];
      b1 = u1i >> 32U;
      u1i &= 4294967295ULL;
      w10 = a1 * u1i;
      w01 = a0 * b1;
      yk = y[k] + cb;
      cb = (uint64_T)(yk < cb);
      u1i *= a0;
      yk += u1i;
      cb += (uint64_T)(yk < u1i);
      u1i = w10 << 32U;
      yk += u1i;
      cb += (uint64_T)(yk < u1i);
      u1i = w01 << 32U;
      yk += u1i;
      cb += (uint64_T)(yk < u1i);
      y[k] = yk;
      cb += w10 >> 32U;
      cb += w01 >> 32U;
      cb += a1 * b1;
      k++;
    }

    if (k < n) {
      y[k] = cb;
    }
  }

  /* Apply sign */
  if (isNegative1) {
    cb = 1ULL;
    for (k = 0; k < n; k++) {
      yk = ~y[k] + cb;
      y[k] = yk;
      cb = (uint64_T)(yk < cb);
    }
  }
}

void MultiWordUnsignedWrap(const uint64_T u1[], int32_T n1, uint32_T n2,
  uint64_T y[])
{
  int32_T i;
  int32_T n1m1;
  n1m1 = n1 - 1;
  for (i = 0; i < n1m1; i++) {
    y[i] = u1[i];
  }

  y[n1 - 1] = ((1ULL << (64U - n2)) - 1ULL) & u1[n1 - 1];
}

void uMultiWordShl(const uint64_T u1[], int32_T n1, uint32_T n2, uint64_T y[],
                   int32_T n)
{
  uint64_T u1i;
  uint64_T yi;
  uint64_T ys;
  int32_T i;
  int32_T nb;
  int32_T nc;
  uint32_T nl;
  nb = (int32_T)(n2 >> 6);
  ys = (u1[n1 - 1] & 9223372036854775808ULL) != 0ULL ? MAX_uint64_T : 0ULL;
  nc = nb > n ? n : nb;
  u1i = 0ULL;
  for (i = 0; i < nc; i++) {
    y[i] = 0ULL;
  }

  if (nb < n) {
    nl = n2 - ((uint32_T)nb << 6);
    nb += n1;
    if (nb > n) {
      nb = n;
    }

    nb -= i;
    if (nl > 0U) {
      for (nc = 0; nc < nb; nc++) {
        yi = u1i >> (64U - nl);
        u1i = u1[nc];
        y[i] = u1i << nl | yi;
        i++;
      }

      if (i < n) {
        y[i] = u1i >> (64U - nl) | ys << nl;
        i++;
      }
    } else {
      for (nc = 0; nc < nb; nc++) {
        y[i] = u1[nc];
        i++;
      }
    }
  }

  while (i < n) {
    y[i] = ys;
    i++;
  }
}

void uMultiWordShr(const uint64_T u1[], int32_T n1, uint32_T n2, uint64_T y[],
                   int32_T n)
{
  uint64_T u1i;
  uint64_T yi;
  int32_T i;
  int32_T i1;
  int32_T nb;
  int32_T nc;
  uint32_T nr;
  nb = (int32_T)(n2 >> 6);
  i = 0;
  if (nb < n1) {
    nc = n + nb;
    if (nc > n1) {
      nc = n1;
    }

    nr = n2 - ((uint32_T)nb << 6);
    if (nr > 0U) {
      u1i = u1[nb];
      for (i1 = nb + 1; i1 < nc; i1++) {
        yi = u1i >> nr;
        u1i = u1[i1];
        y[i] = u1i << (64U - nr) | yi;
        i++;
      }

      yi = u1i >> nr;
      if (nc < n1) {
        yi |= u1[nc] << (64U - nr);
      }

      y[i] = yi;
      i++;
    } else {
      for (i1 = nb; i1 < nc; i1++) {
        y[i] = u1[i1];
        i++;
      }
    }
  }

  while (i < n) {
    y[i] = 0ULL;
    i++;
  }
}

int64_T MultiWord2sLong(const uint64_T u[])
{
  return (int64_T)u[0];
}

void MultiWordSub(const uint64_T u1[], const uint64_T u2[], uint64_T y[],
                  int32_T n)
{
  uint64_T borrow = 0ULL;
  uint64_T u1i;
  uint64_T yi;
  int32_T i;
  for (i = 0; i < n; i++) {
    u1i = u1[i];
    yi = (u1i - u2[i]) - borrow;
    y[i] = yi;
    borrow = borrow != 0ULL ? (uint64_T)(yi >= u1i) : (uint64_T)(yi > u1i);
  }
}

int64_T sMultiWord2sLongSat(const uint64_T u1[], int32_T n1)
{
  uint64_T y;
  sMultiWord2sMultiWordSat(u1, n1, &y, 1);
  return (int64_T)y;
}

void sMultiWordMul(const uint64_T u1[], int32_T n1, const uint64_T u2[], int32_T
                   n2, uint64_T y[], int32_T n)
{
  uint64_T a0;
  uint64_T a1;
  uint64_T b1;
  uint64_T cb;
  uint64_T cb1;
  uint64_T cb2;
  uint64_T u1i;
  uint64_T w01;
  uint64_T w10;
  uint64_T yk;
  int32_T i;
  int32_T j;
  int32_T k;
  int32_T ni;
  boolean_T isNegative1;
  boolean_T isNegative2;
  isNegative1 = ((u1[n1 - 1] & 9223372036854775808ULL) != 0ULL);
  isNegative2 = ((u2[n2 - 1] & 9223372036854775808ULL) != 0ULL);
  cb1 = 1ULL;

  /* Initialize output to zero */
  for (k = 0; k < n; k++) {
    y[k] = 0ULL;
  }

  for (i = 0; i < n1; i++) {
    cb = 0ULL;
    u1i = u1[i];
    if (isNegative1) {
      u1i = ~u1i + cb1;
      cb1 = (uint64_T)(u1i < cb1);
    }

    a1 = u1i >> 32U;
    a0 = u1i & 4294967295ULL;
    cb2 = 1ULL;
    ni = n - i;
    ni = n2 <= ni ? n2 : ni;
    k = i;
    for (j = 0; j < ni; j++) {
      u1i = u2[j];
      if (isNegative2) {
        u1i = ~u1i + cb2;
        cb2 = (uint64_T)(u1i < cb2);
      }

      b1 = u1i >> 32U;
      u1i &= 4294967295ULL;
      w10 = a1 * u1i;
      w01 = a0 * b1;
      yk = y[k] + cb;
      cb = (uint64_T)(yk < cb);
      u1i *= a0;
      yk += u1i;
      cb += (uint64_T)(yk < u1i);
      u1i = w10 << 32U;
      yk += u1i;
      cb += (uint64_T)(yk < u1i);
      u1i = w01 << 32U;
      yk += u1i;
      cb += (uint64_T)(yk < u1i);
      y[k] = yk;
      cb += w10 >> 32U;
      cb += w01 >> 32U;
      cb += a1 * b1;
      k++;
    }

    if (k < n) {
      y[k] = cb;
    }
  }

  /* Apply sign */
  if (isNegative1 != isNegative2) {
    cb = 1ULL;
    for (k = 0; k < n; k++) {
      yk = ~y[k] + cb;
      y[k] = yk;
      cb = (uint64_T)(yk < cb);
    }
  }
}

void sMultiWordDivZero(const uint64_T u1[], int32_T n1, const uint64_T u2[],
  int32_T n2, uint64_T y1[], int32_T m1, uint64_T y2[], int32_T m2, uint64_T t1[],
  int32_T l1, uint64_T t2[], int32_T l2)
{
  boolean_T denNeg;
  boolean_T numNeg;
  numNeg = ((u1[n1 - 1] & 9223372036854775808ULL) != 0ULL);
  denNeg = ((u2[n2 - 1] & 9223372036854775808ULL) != 0ULL);
  if (numNeg) {
    MultiWordNeg(u1, t1, n1);
  } else {
    sMultiWord2MultiWord(u1, n1, t1, l1);
  }

  if (denNeg) {
    MultiWordNeg(u2, t2, n2);
  } else {
    sMultiWord2MultiWord(u2, n2, t2, l2);
  }

  if (uMultiWordDiv(t1, l1, t2, l2, y1, m1, y2, m2) < 0) {
    if (numNeg) {
      MultiWordSetSignedMin(y1, m1);
    } else {
      MultiWordSetSignedMax(y1, m1);
    }
  } else if ((boolean_T)(numNeg ^ denNeg)) {
    MultiWordNeg(y1, y1, m1);
  }
}

void MultiWordNeg(const uint64_T u1[], uint64_T y[], int32_T n)
{
  uint64_T carry = 1ULL;
  uint64_T yi;
  int32_T i;
  for (i = 0; i < n; i++) {
    yi = ~u1[i] + carry;
    y[i] = yi;
    carry = (uint64_T)(yi < carry);
  }
}

void MultiWordSetSignedMin(uint64_T y[], int32_T n)
{
  int32_T i;
  int32_T n1;
  n1 = n - 1;
  for (i = 0; i < n1; i++) {
    y[i] = 0ULL;
  }

  y[n - 1] = 9223372036854775808ULL;
}

void MultiWordSetSignedMax(uint64_T y[], int32_T n)
{
  int32_T i;
  int32_T n1;
  n1 = n - 1;
  for (i = 0; i < n1; i++) {
    y[i] = MAX_uint64_T;
  }

  y[n - 1] = 9223372036854775807ULL;
}

int32_T uMultiWordDiv(uint64_T a[], int32_T na, uint64_T b[], int32_T nb,
                      uint64_T q[], int32_T nq, uint64_T r[], int32_T nr)
{
  uint64_T ak;
  uint64_T bb;
  uint64_T bk;
  uint64_T mask;
  uint64_T t;
  int32_T ka;
  int32_T kr;
  int32_T na1;
  int32_T nb1;
  int32_T nza;
  int32_T nzb;
  int32_T tpi;
  int32_T y;
  uint32_T kba;
  uint32_T kbb;
  uint32_T nba;
  uint32_T nbb;
  uint32_T nbq;
  uint32_T tnb;
  nzb = nb;
  tpi = nb - 1;
  while ((nzb > 0) && (b[tpi] == 0ULL)) {
    nzb--;
    tpi--;
  }

  if (nzb > 0) {
    nza = na;
    for (tpi = 0; tpi < nq; tpi++) {
      q[tpi] = 0ULL;
    }

    tpi = na - 1;
    while ((nza > 0) && (a[tpi] == 0ULL)) {
      nza--;
      tpi--;
    }

    if ((nza > 0) && (nza >= nzb)) {
      nb1 = nzb - 1;
      na1 = nza - 1;
      for (kr = 0; kr < nr; kr++) {
        r[kr] = 0ULL;
      }

      /* Quick return if dividend and divisor fit into single word. */
      if (nza == 1) {
        ak = a[0];
        bk = b[0];
        bb = ak / bk;
        q[0] = bb;
        r[0] = ak - bb * bk;
        y = 7;
      } else {
        /* Remove leading zeros from both, dividend and divisor. */
        kbb = 1U;
        t = b[nzb - 1] >> 1U;
        while (t != 0ULL) {
          kbb++;
          t >>= 1U;
        }

        kba = 1U;
        t = a[nza - 1] >> 1U;
        while (t != 0ULL) {
          kba++;
          t >>= 1U;
        }

        /* Quick return if quotient is zero. */
        if ((nza > nzb) || (kba >= kbb)) {
          nba = ((uint32_T)(nza - 1) << 6) + kba;
          nbb = ((uint32_T)(nzb - 1) << 6) + kbb;

          /* Normalize b. */
          if (kbb != 64U) {
            bk = b[nzb - 1];
            for (kr = nzb - 1; kr > 0; kr--) {
              t = bk << (64U - kbb);
              bk = b[kr - 1];
              t |= bk >> kbb;
              b[kr] = t;
            }

            b[kr] = bk << (64U - kbb);
            mask = ~((1ULL << (64U - kbb)) - 1ULL);
          } else {
            mask = MAX_uint64_T;
          }

          /* Initialize quotient to zero. */
          tnb = 0U;
          y = 0;

          /* Until exit conditions have been met, do */
          do {
            /* Normalize a */
            if (kba != 64U) {
              tnb = (tnb - kba) + 64U;
              ak = a[na1];
              for (ka = na1; ka > 0; ka--) {
                t = ak << (64U - kba);
                ak = a[ka - 1];
                t |= ak >> kba;
                a[ka] = t;
              }

              a[ka] = ak << (64U - kba);
            }

            /* Compare b against the a. */
            ak = a[na1];
            bk = b[nzb - 1];
            if (((nzb - 1 == 0 ? mask : MAX_uint64_T) & ak) == bk) {
              tpi = 0;
              ka = na1;
              kr = nzb - 1;
              while ((tpi == 0) && (kr > 0)) {
                ka--;
                ak = a[ka];
                kr--;
                bk = b[kr];
                if (((kr == 0 ? mask : MAX_uint64_T) & ak) != bk) {
                  tpi = ak > bk ? 1 : -1;
                }
              }
            } else {
              tpi = ak > bk ? 1 : -1;
            }

            /* If the remainder in a is still greater or equal to b, subtract normalized divisor from a. */
            if ((tpi >= 0) || (nba > nbb)) {
              nbq = nba - nbb;

              /* If the remainder and the divisor are equal, set remainder to zero. */
              if (tpi == 0) {
                ka = na1;
                for (kr = nzb - 1; kr > 0; kr--) {
                  a[ka] = 0ULL;
                  ka--;
                }

                a[ka] -= b[kr];
              } else {
                /* Otherwise, subtract the divisor from the remainder */
                if (tpi < 0) {
                  ak = a[na1];
                  kba = 63U;
                  for (ka = na1; ka > 0; ka--) {
                    t = ak << 1U;
                    ak = a[ka - 1];
                    t |= ak >> 63U;
                    a[ka] = t;
                  }

                  a[ka] = ak << 1U;
                  tnb++;
                  nbq--;
                }

                bb = 0ULL;
                ka = (na1 - nzb) + 1;
                for (kr = 0; kr < nzb; kr++) {
                  t = a[ka];
                  ak = (t - b[kr]) - bb;
                  bb = bb != 0ULL ? (uint64_T)(ak >= t) : (uint64_T)(ak > t);
                  a[ka] = ak;
                  ka++;
                }
              }

              /* Update the quotient. */
              tpi = (int32_T)(nbq >> 6);
              q[tpi] |= 1ULL << (nbq - ((uint32_T)tpi << 6));

              /* Remove leading zeros from the remainder and check whether the exit conditions have been met. */
              tpi = na1;
              while ((nza > 0) && (a[tpi] == 0ULL)) {
                nza--;
                tpi--;
              }

              if (nza >= nzb) {
                na1 = nza - 1;
                kba = 1U;
                t = a[nza - 1] >> 1U;
                while (t != 0ULL) {
                  kba++;
                  t >>= 1U;
                }

                nba = (((uint32_T)(nza - 1) << 6) + kba) - tnb;
                if (nba < nbb) {
                  y = 2;
                }
              } else if (nza == 0) {
                y = 1;
              } else {
                na1 = nza - 1;
                y = 4;
              }
            } else {
              y = 3;
            }
          } while (y == 0);

          /* Return the remainder. */
          if (y == 1) {
            r[0] = a[0];
          } else {
            tpi = (int32_T)(tnb >> 6);
            kba = tnb - ((uint32_T)tpi << 6);
            if (kba == 0U) {
              ka = tpi;
              for (kr = 0; kr <= nb1; kr++) {
                r[kr] = a[ka];
                ka++;
              }
            } else {
              ak = a[tpi];
              kr = 0;
              for (ka = tpi + 1; ka <= na1; ka++) {
                t = ak >> kba;
                ak = a[ka];
                t |= ak << (64U - kba);
                r[kr] = t;
                kr++;
              }

              r[kr] = ak >> kba;
            }
          }

          /* Restore b. */
          if (kbb != 64U) {
            bk = b[0];
            for (kr = 0; kr < nb1; kr++) {
              t = bk >> (64U - kbb);
              bk = b[kr + 1];
              t |= bk << kbb;
              b[kr] = t;
            }

            b[kr] = bk >> (64U - kbb);
          }
        } else {
          for (kr = 0; kr < nr; kr++) {
            r[kr] = a[kr];
          }

          y = 6;
        }
      }
    } else {
      for (kr = 0; kr < nr; kr++) {
        r[kr] = a[kr];
      }

      y = 5;
    }
  } else {
    y = -1;
  }

  return y;
}

void uLong2MultiWord(uint64_T u, uint64_T y[], int32_T n)
{
  int32_T i;
  y[0] = u;
  for (i = 1; i < n; i++) {
    y[i] = 0ULL;
  }
}

boolean_T sMultiWordLt(const uint64_T u1[], const uint64_T u2[], int32_T n)
{
  return sMultiWordCmp(u1, u2, n) < 0;
}

int32_T sMultiWordCmp(const uint64_T u1[], const uint64_T u2[], int32_T n)
{
  uint64_T su1;
  uint64_T u2i;
  int32_T i;
  int32_T y;
  su1 = u1[n - 1] & 9223372036854775808ULL;
  if ((u2[n - 1] & 9223372036854775808ULL) != su1) {
    y = su1 != 0ULL ? -1 : 1;
  } else {
    y = 0;
    i = n;
    while ((y == 0) && (i > 0)) {
      i--;
      su1 = u1[i];
      u2i = u2[i];
      if (su1 != u2i) {
        y = su1 > u2i ? 1 : -1;
      }
    }
  }

  return y;
}

void sMultiWordShrCeil(const uint64_T u1[], int32_T n1, uint32_T n2, uint64_T y[],
  int32_T n)
{
  int32_T i1;
  int32_T nb;
  boolean_T doCeiling = false;
  nb = (int32_T)((n2 - 1U) >> 6);
  if (nb < n1) {
    doCeiling = ((((2ULL << ((n2 - (uint32_T)(nb << 6)) - 1U)) - 1ULL) & u1[nb])
                 != 0ULL);
  } else {
    nb = n1;
  }

  i1 = 0;
  while ((!doCeiling) && (i1 < nb)) {
    doCeiling = (u1[i1] != 0ULL);
    i1++;
  }

  sMultiWordShr(u1, n1, n2, y, n);
  nb = 0;
  while (doCeiling && (nb < n)) {
    y[nb]++;
    if (y[nb] != 0ULL) {
      doCeiling = false;
    }

    nb++;
  }
}

int64_T div_nde_s64_floor(int64_T numerator, int64_T denominator)
{
  return (((numerator < 0LL) != (denominator < 0LL)) && (numerator % denominator
           != 0LL) ? -1LL : 0LL) + numerator / denominator;
}

int64_T div_s64su32(int32_T numerator, uint32_T denominator)
{
  int64_T quotient;
  uint32_T tempAbsQuotient;
  if (denominator == 0U) {
    quotient = numerator >= 0 ? MAX_int64_T : MIN_int64_T;

    /* Divide by zero handler */
  } else {
    tempAbsQuotient = (numerator < 0 ? ~(uint32_T)numerator + 1U : (uint32_T)
                       numerator) / denominator;
    quotient = numerator < 0 ? -/*MW:OvOk*/ ((int64_T)tempAbsQuotient) :
      (int64_T)tempAbsQuotient;
  }

  return quotient;
}

/* Function for MATLAB Function: '<S14>/calc_q_cf_FixPt' */
static int64_T tdsp_model_wrap_localCORDICSQRT(int64_T v)
{
  int64_T tmp;
  int64_T x;
  int64_T xtmp;
  int64_T y;
  int32_T idx;
  int32_T k;
  x = ((uint64_T)(v + 2147483648LL) & 68719476736ULL) != 0ULL ? (v +
    2147483648LL) | -68719476736LL : (int64_T)((uint64_T)(v + 2147483648LL) &
    68719476735ULL);
  y = ((uint64_T)(v - 2147483648LL) & 68719476736ULL) != 0ULL ? (v -
    2147483648LL) | -68719476736LL : (int64_T)((uint64_T)(v - 2147483648LL) &
    68719476735ULL);
  k = 4;
  for (idx = 0; idx < 31; idx++) {
    xtmp = x >> (idx + 1);
    if (y < 0LL) {
      tmp = (y >> (idx + 1)) + x;
      x = ((uint64_T)tmp & 68719476736ULL) != 0ULL ? tmp | -68719476736LL :
        (int64_T)((uint64_T)tmp & 68719476735ULL);
      tmp = y + xtmp;
      y = ((uint64_T)tmp & 68719476736ULL) != 0ULL ? tmp | -68719476736LL :
        (int64_T)((uint64_T)tmp & 68719476735ULL);
    } else {
      tmp = x - (y >> (idx + 1));
      x = ((uint64_T)tmp & 68719476736ULL) != 0ULL ? tmp | -68719476736LL :
        (int64_T)((uint64_T)tmp & 68719476735ULL);
      tmp = y - xtmp;
      y = ((uint64_T)tmp & 68719476736ULL) != 0ULL ? tmp | -68719476736LL :
        (int64_T)((uint64_T)tmp & 68719476735ULL);
    }

    if (idx + 1 == k) {
      xtmp = x >> (idx + 1);
      if (y < 0LL) {
        tmp = (y >> (idx + 1)) + x;
        x = ((uint64_T)tmp & 68719476736ULL) != 0ULL ? tmp | -68719476736LL :
          (int64_T)((uint64_T)tmp & 68719476735ULL);
        tmp = y + xtmp;
        y = ((uint64_T)tmp & 68719476736ULL) != 0ULL ? tmp | -68719476736LL :
          (int64_T)((uint64_T)tmp & 68719476735ULL);
      } else {
        tmp = x - (y >> (idx + 1));
        x = ((uint64_T)tmp & 68719476736ULL) != 0ULL ? tmp | -68719476736LL :
          (int64_T)((uint64_T)tmp & 68719476735ULL);
        tmp = y - xtmp;
        y = ((uint64_T)tmp & 68719476736ULL) != 0ULL ? tmp | -68719476736LL :
          (int64_T)((uint64_T)tmp & 68719476735ULL);
      }

      k = 3 * k + 1;
    }
  }

  return x;
}

/* Function for MATLAB Function: '<S9>/calc_init_FixPt' */
static int32_T tdsp_model_wrapper_cordicatan2(int32_T y, int32_T x)
{
  int64_T ytmp;
  int32_T idx;
  int32_T theta;
  boolean_T x_quad_adjust;
  boolean_T y_nonzero;
  boolean_T y_quad_adjust;
  static const int32_T inpLUT[31] = { 421657428, 248918915, 131521918, 66762579,
    33510843, 16771758, 8387925, 4194219, 2097141, 1048575, 524288, 262144,
    131072, 65536, 32768, 16384, 8192, 4096, 2048, 1024, 512, 256, 128, 64, 32,
    16, 8, 4, 2, 1, 1 };

  if (y < 0) {
    tdsp_model_wrapper_B.a__1 = -(int64_T)y;
    y_quad_adjust = true;
    y_nonzero = true;
  } else {
    tdsp_model_wrapper_B.a__1 = y;
    y_quad_adjust = false;
    y_nonzero = (y > 0);
  }

  if (x < 0) {
    tdsp_model_wrapper_B.xN = -(int64_T)x;
    x_quad_adjust = true;
  } else {
    tdsp_model_wrapper_B.xN = x;
    x_quad_adjust = false;
  }

  theta = 0;
  tdsp_model_wrapper_B.xtmp_m = tdsp_model_wrapper_B.xN;
  ytmp = tdsp_model_wrapper_B.a__1;
  for (idx = 0; idx < 31; idx++) {
    if (tdsp_model_wrapper_B.a__1 < 0LL) {
      ytmp = tdsp_model_wrapper_B.xN - ytmp;
      tdsp_model_wrapper_B.xN = ((uint64_T)ytmp & 8589934592ULL) != 0ULL ? ytmp |
        -8589934592LL : (int64_T)((uint64_T)ytmp & 8589934591ULL);
      ytmp = tdsp_model_wrapper_B.a__1 + tdsp_model_wrapper_B.xtmp_m;
      tdsp_model_wrapper_B.a__1 = ((uint64_T)ytmp & 8589934592ULL) != 0ULL ?
        ytmp | -8589934592LL : (int64_T)((uint64_T)ytmp & 8589934591ULL);
      theta -= inpLUT[idx];
    } else {
      ytmp += tdsp_model_wrapper_B.xN;
      tdsp_model_wrapper_B.xN = ((uint64_T)ytmp & 8589934592ULL) != 0ULL ? ytmp |
        -8589934592LL : (int64_T)((uint64_T)ytmp & 8589934591ULL);
      ytmp = tdsp_model_wrapper_B.a__1 - tdsp_model_wrapper_B.xtmp_m;
      tdsp_model_wrapper_B.a__1 = ((uint64_T)ytmp & 8589934592ULL) != 0ULL ?
        ytmp | -8589934592LL : (int64_T)((uint64_T)ytmp & 8589934591ULL);
      theta += inpLUT[idx];
    }

    tdsp_model_wrapper_B.xtmp_m = tdsp_model_wrapper_B.xN >> (idx + 1);
    ytmp = tdsp_model_wrapper_B.a__1 >> (idx + 1);
  }

  if (y_nonzero) {
    if (x_quad_adjust) {
      if (y_quad_adjust) {
        ytmp = theta - 1686629713LL;
        if (theta - 1686629713LL < -2147483648LL) {
          ytmp = -2147483648LL;
        }

        theta = (int32_T)ytmp;
      } else {
        ytmp = 1686629713LL - theta;
        if (1686629713LL - theta > 2147483647LL) {
          ytmp = 2147483647LL;
        }

        theta = (int32_T)ytmp;
      }
    } else if (y_quad_adjust) {
      if (theta <= MIN_int32_T) {
        theta = MAX_int32_T;
      } else {
        theta = -theta;
      }
    }
  } else if (x_quad_adjust) {
    theta = 1686629713;
  } else {
    theta = 0;
  }

  return theta;
}

/* Function for MATLAB Function: '<S11>/calc_delta_q_gyro_FixPt' */
static void eml_al_cordic_quad_correction_b(uint64_T theta, boolean_T
  *needToNegate, int64_T *theta_in_range)
{
  int64_T thetaMinusOnePi_tmp;
  *needToNegate = false;
  thetaMinusOnePi_tmp = (int64_T)theta >> 1;
  if (thetaMinusOnePi_tmp > 1686629713LL) {
    if (thetaMinusOnePi_tmp - 3373259426LL <= 1686629713LL) {
      thetaMinusOnePi_tmp = (thetaMinusOnePi_tmp - 3373259426LL) << 2;
      *theta_in_range = ((uint64_T)thetaMinusOnePi_tmp & 8589934592ULL) != 0ULL ?
        thetaMinusOnePi_tmp | -8589934592LL : (int64_T)((uint64_T)
        thetaMinusOnePi_tmp & 8589934591ULL);
      *needToNegate = true;
    } else {
      thetaMinusOnePi_tmp = (((uint64_T)(thetaMinusOnePi_tmp - 6746518852LL) &
        8589934592ULL) != 0ULL ? (thetaMinusOnePi_tmp - 6746518852LL) |
        -8589934592LL : (int64_T)((uint64_T)(thetaMinusOnePi_tmp - 6746518852LL)
        & 8589934591ULL)) << 2;
      *theta_in_range = ((uint64_T)thetaMinusOnePi_tmp & 8589934592ULL) != 0ULL ?
        thetaMinusOnePi_tmp | -8589934592LL : (int64_T)((uint64_T)
        thetaMinusOnePi_tmp & 8589934591ULL);
    }
  } else if (thetaMinusOnePi_tmp < -1686629713LL) {
    if (thetaMinusOnePi_tmp + 3373259426LL >= -1686629713LL) {
      thetaMinusOnePi_tmp = (thetaMinusOnePi_tmp + 3373259426LL) << 2;
      *theta_in_range = ((uint64_T)thetaMinusOnePi_tmp & 8589934592ULL) != 0ULL ?
        thetaMinusOnePi_tmp | -8589934592LL : (int64_T)((uint64_T)
        thetaMinusOnePi_tmp & 8589934591ULL);
      *needToNegate = true;
    } else {
      thetaMinusOnePi_tmp = (((uint64_T)(thetaMinusOnePi_tmp + 6746518852LL) &
        8589934592ULL) != 0ULL ? (thetaMinusOnePi_tmp + 6746518852LL) |
        -8589934592LL : (int64_T)((uint64_T)(thetaMinusOnePi_tmp + 6746518852LL)
        & 8589934591ULL)) << 2;
      *theta_in_range = ((uint64_T)thetaMinusOnePi_tmp & 8589934592ULL) != 0ULL ?
        thetaMinusOnePi_tmp | -8589934592LL : (int64_T)((uint64_T)
        thetaMinusOnePi_tmp & 8589934591ULL);
    }
  } else {
    thetaMinusOnePi_tmp = (int64_T)theta << 1;
    *theta_in_range = ((uint64_T)thetaMinusOnePi_tmp & 8589934592ULL) != 0ULL ?
      thetaMinusOnePi_tmp | -8589934592LL : (int64_T)((uint64_T)
      thetaMinusOnePi_tmp & 8589934591ULL);
  }
}

/* Function for MATLAB Function: '<S11>/calc_delta_q_gyro_FixPt' */
static void cordic_rotation_kernel_private(int64_T *x, int64_T *y, int64_T z)
{
  int64_T b_z;
  int64_T xtmp;
  int64_T ytmp;
  int32_T idx;
  static const int64_T inpLUT[32] = { 1686629713LL, 995675659LL, 526087673LL,
    267050317LL, 134043374LL, 67087031LL, 33551702LL, 16776875LL, 8388565LL,
    4194299LL, 2097151LL, 1048576LL, 524288LL, 262144LL, 131072LL, 65536LL,
    32768LL, 16384LL, 8192LL, 4096LL, 2048LL, 1024LL, 512LL, 256LL, 128LL, 64LL,
    32LL, 16LL, 8LL, 4LL, 2LL, 1LL };

  b_z = z;
  xtmp = *x;
  ytmp = *y;
  for (idx = 0; idx < 32; idx++) {
    if (b_z < 0LL) {
      ytmp += *x;
      *x = ((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
        (int64_T)((uint64_T)ytmp & 4294967295ULL);
      ytmp = *y - xtmp;
      *y = ((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
        (int64_T)((uint64_T)ytmp & 4294967295ULL);
      ytmp = (b_z >> 1) + inpLUT[idx];
      b_z = (((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
             (int64_T)((uint64_T)ytmp & 4294967295ULL)) << 1;
    } else {
      ytmp = *x - ytmp;
      *x = ((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
        (int64_T)((uint64_T)ytmp & 4294967295ULL);
      ytmp = *y + xtmp;
      *y = ((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
        (int64_T)((uint64_T)ytmp & 4294967295ULL);
      ytmp = (b_z >> 1) - inpLUT[idx];
      b_z = (((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
             (int64_T)((uint64_T)ytmp & 4294967295ULL)) << 1;
    }

    xtmp = *x >> (idx + 1);
    ytmp = *y >> (idx + 1);
  }
}

/* Function for MATLAB Function: '<S14>/calc_q_cf_FixPt' */
static int32_T tdsp_model_wr_iScalarCordicACos(int32_T cosValue, int16_T nIters,
  const int32_T LUT[30])
{
  int32_T b;
  int32_T b_cosValue;
  int32_T i;
  int32_T x;
  int32_T xDShift;
  int32_T xShift;
  int32_T y;
  int32_T yDShift;
  int32_T z;
  int16_T j;
  int16_T k;
  b_cosValue = cosValue >> 1;
  if (b_cosValue < 379625062) {
    x = 0;
    y = 1073741824;
    z = 843314856;
  } else {
    x = 1073741824;
    y = 0;
    z = 0;
  }

  b_cosValue <<= 1;
  b = nIters - 1;
  if (nIters - 1 < -32768) {
    b = -32768;
  }

  for (i = 0; i < b; i++) {
    j = (int16_T)((i + 1) << 1);
    if (j > 31) {
      j = 31;
    }

    if (i <= 31) {
      k = (int16_T)i;
    } else {
      k = 31;
    }

    xShift = x >> k;
    xDShift = x >> j;
    yDShift = y >> j;
    if (x == b_cosValue) {
      x += xDShift;
      y += yDShift;
    } else if (((x > b_cosValue) && (y >= 0)) || ((x < b_cosValue) && (y < 0)))
    {
      x = (x - xDShift) - (y >> k);
      y = (y - yDShift) + xShift;
      z += LUT[i];
    } else {
      x = (x - xDShift) + (y >> k);
      y = (y - yDShift) - xShift;
      z -= LUT[i];
    }

    b_cosValue += b_cosValue >> j;
  }

  if (z < 0) {
    z = -z;
  }

  return z;
}

/* Function for MATLAB Function: '<S14>/calc_q_cf_FixPt' */
static void eml_al_cordic_quad_correctio_bz(int64_T theta, boolean_T
  *needToNegate, int64_T *theta_in_range)
{
  int64_T thetaMinusOnePi_tmp;
  *needToNegate = false;
  thetaMinusOnePi_tmp = theta >> 1;
  if (thetaMinusOnePi_tmp > 843314857LL) {
    if (thetaMinusOnePi_tmp - 1686629713LL <= 843314857LL) {
      thetaMinusOnePi_tmp = (thetaMinusOnePi_tmp - 1686629713LL) << 2;
      *theta_in_range = ((uint64_T)thetaMinusOnePi_tmp & 4294967296ULL) != 0ULL ?
        thetaMinusOnePi_tmp | -4294967296LL : (int64_T)((uint64_T)
        thetaMinusOnePi_tmp & 4294967295ULL);
      *needToNegate = true;
    } else {
      thetaMinusOnePi_tmp = (((uint64_T)(thetaMinusOnePi_tmp - 3373259426LL) &
        4294967296ULL) != 0ULL ? (thetaMinusOnePi_tmp - 3373259426LL) |
        -4294967296LL : (int64_T)((uint64_T)(thetaMinusOnePi_tmp - 3373259426LL)
        & 4294967295ULL)) << 2;
      *theta_in_range = ((uint64_T)thetaMinusOnePi_tmp & 4294967296ULL) != 0ULL ?
        thetaMinusOnePi_tmp | -4294967296LL : (int64_T)((uint64_T)
        thetaMinusOnePi_tmp & 4294967295ULL);
    }
  } else if (thetaMinusOnePi_tmp < -843314857LL) {
    if (thetaMinusOnePi_tmp + 1686629713LL >= -843314857LL) {
      thetaMinusOnePi_tmp = (thetaMinusOnePi_tmp + 1686629713LL) << 2;
      *theta_in_range = ((uint64_T)thetaMinusOnePi_tmp & 4294967296ULL) != 0ULL ?
        thetaMinusOnePi_tmp | -4294967296LL : (int64_T)((uint64_T)
        thetaMinusOnePi_tmp & 4294967295ULL);
      *needToNegate = true;
    } else {
      thetaMinusOnePi_tmp = (((uint64_T)(thetaMinusOnePi_tmp + 3373259426LL) &
        4294967296ULL) != 0ULL ? (thetaMinusOnePi_tmp + 3373259426LL) |
        -4294967296LL : (int64_T)((uint64_T)(thetaMinusOnePi_tmp + 3373259426LL)
        & 4294967295ULL)) << 2;
      *theta_in_range = ((uint64_T)thetaMinusOnePi_tmp & 4294967296ULL) != 0ULL ?
        thetaMinusOnePi_tmp | -4294967296LL : (int64_T)((uint64_T)
        thetaMinusOnePi_tmp & 4294967295ULL);
    }
  } else {
    thetaMinusOnePi_tmp = theta << 1;
    *theta_in_range = ((uint64_T)thetaMinusOnePi_tmp & 4294967296ULL) != 0ULL ?
      thetaMinusOnePi_tmp | -4294967296LL : (int64_T)((uint64_T)
      thetaMinusOnePi_tmp & 4294967295ULL);
  }
}

/* Function for MATLAB Function: '<S14>/calc_q_cf_FixPt' */
static void cordic_rotation_kernel_privat_m(int64_T *x, int64_T *y, int64_T z)
{
  int64_T b_z;
  int64_T xtmp;
  int64_T ytmp;
  int32_T idx;
  static const int64_T inpLUT[32] = { 1686629713LL, 995675659LL, 526087673LL,
    267050317LL, 134043374LL, 67087031LL, 33551702LL, 16776875LL, 8388565LL,
    4194299LL, 2097151LL, 1048576LL, 524288LL, 262144LL, 131072LL, 65536LL,
    32768LL, 16384LL, 8192LL, 4096LL, 2048LL, 1024LL, 512LL, 256LL, 128LL, 64LL,
    32LL, 16LL, 8LL, 4LL, 2LL, 1LL };

  b_z = z;
  xtmp = *x;
  ytmp = *y;
  for (idx = 0; idx < 32; idx++) {
    if (b_z < 0LL) {
      ytmp += *x;
      *x = ((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
        (int64_T)((uint64_T)ytmp & 4294967295ULL);
      ytmp = *y - xtmp;
      *y = ((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
        (int64_T)((uint64_T)ytmp & 4294967295ULL);
      ytmp = b_z + inpLUT[idx];
      b_z = ((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
        (int64_T)((uint64_T)ytmp & 4294967295ULL);
    } else {
      ytmp = *x - ytmp;
      *x = ((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
        (int64_T)((uint64_T)ytmp & 4294967295ULL);
      ytmp = *y + xtmp;
      *y = ((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
        (int64_T)((uint64_T)ytmp & 4294967295ULL);
      ytmp = b_z - inpLUT[idx];
      b_z = ((uint64_T)ytmp & 4294967296ULL) != 0ULL ? ytmp | -4294967296LL :
        (int64_T)((uint64_T)ytmp & 4294967295ULL);
    }

    xtmp = *x >> (idx + 1);
    ytmp = *y >> (idx + 1);
  }
}

/* Model step function for TID0 */
void tdsp_model_wrapper_step0(void)    /* Sample time: [2.08333e-05s, 0.0s] */
{
  int32_T acc1;
  int32_T cff;
  int32_T j;
  int32_T tableOffset;
  uint32_T tmp_0;
  uint32_T tmp_1;
  boolean_T tmp;

  /* Update the flag to indicate when data transfers from
   *  Sample time: [2.0833333333333333E-5s, 0.0s] to Sample time: [0.01s, 0.0s]  */
  (tdsp_model_wrapper_M->Timing.RateInteraction.TID0_1)++;
  if ((tdsp_model_wrapper_M->Timing.RateInteraction.TID0_1) > 479) {
    tdsp_model_wrapper_M->Timing.RateInteraction.TID0_1 = 0;
  }

  /* RateTransition: '<Root>/Rate Transition4' incorporates:
   *  RateTransition: '<Root>/Rate Transition'
   */
  tmp = (tdsp_model_wrapper_M->Timing.RateInteraction.TID0_1 == 1);
  if (tmp) {
    /* RateTransition: '<Root>/Rate Transition4' */
    tdsp_model_wrapper_B.RateTransition4 =
      tdsp_model_wrapper_DW.RateTransition4_Buffer0;
  }

  /* End of RateTransition: '<Root>/Rate Transition4' */

  /* Outputs for Atomic SubSystem: '<Root>/HRIR_SELECTION_AND_FILTERING' */
  /* LookupNDDirect: '<S5>/Direct Lookup Table (n-D)' incorporates:
   *  Inport: '<Root>/data_container'
   *  RateTransition: '<Root>/Rate Transition4'
   *
   * About '<S5>/Direct Lookup Table (n-D)':
   *  3-dimensional Direct Look-Up returning a Vector,
   *  which is contiguous for column-major array
   *     Remove protection against out-of-range input in generated code: 'off'
   *   */
  if (tdsp_model_wrapper_U.data_container.channel_select <= 1U) {
    tmp_0 = tdsp_model_wrapper_U.data_container.channel_select;
  } else {
    tmp_0 = 1U;
  }

  if (tdsp_model_wrapper_B.RateTransition4 <= 49U) {
    tmp_1 = tdsp_model_wrapper_B.RateTransition4;
  } else {
    tmp_1 = 49U;
  }

  tableOffset = (int32_T)tmp_0 * 10900 + (int32_T)tmp_1 * 218;

  /* DiscreteFir: '<S5>/Discrete FIR Filter' incorporates:
   *  Inport: '<Root>/audio_in'
   *  LookupNDDirect: '<S5>/Direct Lookup Table (n-D)'
   *
   * About '<S5>/Direct Lookup Table (n-D)':
   *  3-dimensional Direct Look-Up returning a Vector,
   *  which is contiguous for column-major array
   *     Remove protection against out-of-range input in generated code: 'off'
   *   */
  acc1 = (tdsp_model_wrapper_U.audio_in *
          tdsp_model_wrapper_ConstP.DirectLookupTablenD_table[tableOffset]) >> 2;
  cff = 1;
  for (j = tdsp_model_wrapper_DW.DiscreteFIRFilter_circBuf; j < 217; j++) {
    acc1 += (tdsp_model_wrapper_ConstP.DirectLookupTablenD_table[cff +
             tableOffset] * tdsp_model_wrapper_DW.DiscreteFIRFilter_states[j]) >>
      2;
    cff++;
  }

  for (j = 0; j < tdsp_model_wrapper_DW.DiscreteFIRFilter_circBuf; j++) {
    acc1 += (tdsp_model_wrapper_ConstP.DirectLookupTablenD_table[cff +
             tableOffset] * tdsp_model_wrapper_DW.DiscreteFIRFilter_states[j]) >>
      2;
    cff++;
  }

  /* Update for DiscreteFir: '<S5>/Discrete FIR Filter' incorporates:
   *  Inport: '<Root>/audio_in'
   */
  /* Update circular buffer index */
  tdsp_model_wrapper_DW.DiscreteFIRFilter_circBuf--;
  if (tdsp_model_wrapper_DW.DiscreteFIRFilter_circBuf < 0) {
    tdsp_model_wrapper_DW.DiscreteFIRFilter_circBuf = 216;
  }

  /* Update circular buffer */
  tdsp_model_wrapper_DW.DiscreteFIRFilter_states[tdsp_model_wrapper_DW.DiscreteFIRFilter_circBuf]
    = tdsp_model_wrapper_U.audio_in;

  /* End of Update for DiscreteFir: '<S5>/Discrete FIR Filter' */

  /* DataTypeConversion: '<S5>/Data Type Conversion' incorporates:
   *  DiscreteFir: '<S5>/Discrete FIR Filter'
   */
  tableOffset = (((uint32_T)acc1 & 16384U) != 0U) + (acc1 >> 15);
  if (tableOffset > 32767) {
    tableOffset = 32767;
  } else if (tableOffset < -32768) {
    tableOffset = -32768;
  }

  /* Outport: '<Root>/audio_out' incorporates:
   *  DataTypeConversion: '<S5>/Data Type Conversion'
   */
  tdsp_model_wrapper_Y.audio_out = (int16_T)tableOffset;

  /* End of Outputs for SubSystem: '<Root>/HRIR_SELECTION_AND_FILTERING' */

  /* RateTransition: '<Root>/Rate Transition' incorporates:
   *  Inport: '<Root>/data_container'
   */
  if (tmp) {
    tdsp_model_wrapper_DW.RateTransition_Buffer[0] =
      tdsp_model_wrapper_U.data_container.imu_x_gyro;
    tdsp_model_wrapper_DW.RateTransition_Buffer[1] =
      tdsp_model_wrapper_U.data_container.imu_y_gyro;
    tdsp_model_wrapper_DW.RateTransition_Buffer[2] =
      tdsp_model_wrapper_U.data_container.imu_z_gyro;

    /* RateTransition: '<Root>/Rate Transition1' incorporates:
     *  Inport: '<Root>/data_container'
     */
    tdsp_model_wrapper_DW.RateTransition1_Buffer[0] =
      tdsp_model_wrapper_U.data_container.imu_x_acc;
    tdsp_model_wrapper_DW.RateTransition1_Buffer[1] =
      tdsp_model_wrapper_U.data_container.imu_y_acc;
    tdsp_model_wrapper_DW.RateTransition1_Buffer[2] =
      tdsp_model_wrapper_U.data_container.imu_z_acc;

    /* RateTransition: '<Root>/Rate Transition2' incorporates:
     *  Inport: '<Root>/data_container'
     */
    tdsp_model_wrapper_DW.RateTransition2_Buffer =
      tdsp_model_wrapper_U.data_container.imu_time_us;
  }
}

/* Model step function for TID1 */
void tdsp_model_wrapper_step1(void)    /* Sample time: [0.01s, 0.0s] */
{
  int32_T n_idx_0;
  int32_T n_idx_1;
  int32_T n_idx_2;
  int32_T rtb_delta_q_gyro_idx_3;
  uint32_T rtb_imu_dt_s;
  int16_T normBitsVal;
  boolean_T x_quad_adjust;
  boolean_T y_nonzero;
  boolean_T y_quad_adjust;
  static const int128m_T tmp = { { 1152921504606846976ULL, 0ULL }/* chunks */
  };

  static const int128m_T tmp_0 = { { 0ULL, 0ULL }/* chunks */
  };

  static const int32_T e[30] = { 497837829, 263043836, 133525158, 67021686,
    33543515, 16775850, 8388437, 4194282, 2097149, 1048575, 524287, 262143,
    131071, 65535, 32767, 16383, 8191, 4095, 2047, 1023, 511, 255, 127, 63, 31,
    15, 8, 4, 2, 1 };

  static const int32_T inpLUT[31] = { 421657428, 248918915, 131521918, 66762579,
    33510843, 16771758, 8387925, 4194219, 2097141, 1048575, 524288, 262144,
    131072, 65536, 32768, 16384, 8192, 4096, 2048, 1024, 512, 256, 128, 64, 32,
    16, 8, 4, 2, 1, 1 };

  /* Gain: '<S1>/Gain1' incorporates:
   *  Gain: '<Root>/rescale'
   *  RateTransition: '<Root>/Rate Transition'
   */
  tdsp_model_wrapper_B.RateTransition[0] = (int32_T)
    (((tdsp_model_wrapper_DW.RateTransition_Buffer[0] << 4) * 18301LL) >> 20);

  /* Gain: '<Root>/rescale1' incorporates:
   *  RateTransition: '<Root>/Rate Transition1'
   */
  tdsp_model_wrapper_B.RateTransition1[0] =
    tdsp_model_wrapper_DW.RateTransition1_Buffer[0] << 10;

  /* Gain: '<S1>/Gain1' incorporates:
   *  Gain: '<Root>/rescale'
   *  RateTransition: '<Root>/Rate Transition'
   */
  tdsp_model_wrapper_B.RateTransition[1] = (int32_T)
    (((tdsp_model_wrapper_DW.RateTransition_Buffer[1] << 4) * 18301LL) >> 20);

  /* Gain: '<Root>/rescale1' incorporates:
   *  RateTransition: '<Root>/Rate Transition1'
   */
  tdsp_model_wrapper_B.RateTransition1[1] =
    tdsp_model_wrapper_DW.RateTransition1_Buffer[1] << 10;

  /* Gain: '<S1>/Gain1' incorporates:
   *  Gain: '<Root>/rescale'
   *  RateTransition: '<Root>/Rate Transition'
   */
  tdsp_model_wrapper_B.RateTransition[2] = (int32_T)
    (((tdsp_model_wrapper_DW.RateTransition_Buffer[2] << 4) * 18301LL) >> 20);

  /* Gain: '<Root>/rescale1' incorporates:
   *  RateTransition: '<Root>/Rate Transition1'
   */
  tdsp_model_wrapper_B.RateTransition1[2] =
    tdsp_model_wrapper_DW.RateTransition1_Buffer[2] << 10;

  /* RateTransition: '<Root>/Rate Transition2' */
  tdsp_model_wrapper_B.RateTransition2 =
    tdsp_model_wrapper_DW.RateTransition2_Buffer;

  /* Gain: '<Root>/Gain' incorporates:
   *  Sum: '<S3>/Diff'
   *  UnitDelay: '<S3>/UD'
   *
   * Block description for '<S3>/Diff':
   *
   *  Add in CPU
   *
   * Block description for '<S3>/UD':
   *
   *  Store in Global RAM
   */
  rtb_imu_dt_s = (uint32_T)((((uint32_T)((int32_T)
    tdsp_model_wrapper_B.RateTransition2 - (int32_T)
    tdsp_model_wrapper_DW.UD_DSTATE) << 8) * 1125899907ULL) >> 30);

  /* Outputs for Enabled SubSystem: '<Root>/HEADTRACKING' incorporates:
   *  EnablePort: '<S4>/Enable'
   */
  /* RelationalOperator: '<S2>/FixPt Relational Operator' incorporates:
   *  UnitDelay: '<S2>/Delay Input1'
   *
   * Block description for '<S2>/Delay Input1':
   *
   *  Store in Global RAM
   */
  if (tdsp_model_wrapper_B.RateTransition2 !=
      tdsp_model_wrapper_DW.DelayInput1_DSTATE) {
    /* Chart: '<S4>/INIT-RUN-CHART' incorporates:
     *  Gain: '<Root>/Gain'
     */
    if (tdsp_model_wrapper_DW.is_active_c1_tdsp_model_wrapper == 0) {
      tdsp_model_wrapper_DW.is_active_c1_tdsp_model_wrapper = 1U;
      tdsp_model_wrapper_DW.is_c1_tdsp_model_wrapper =
        tdsp_model_wrapper_IN_INIT;
      tdsp_model_wrapper_B.reset = true;
      tdsp_model_wrapper_B.collect = true;
      tdsp_model_wrapper_DW.counter_i = 0U;
    } else if (tdsp_model_wrapper_DW.is_c1_tdsp_model_wrapper ==
               tdsp_model_wrapper_IN_INIT) {
      if (tdsp_model_wrapper_DW.counter_i >= 50) {
        tdsp_model_wrapper_B.collect = false;
        tdsp_model_wrapper_DW.is_c1_tdsp_model_wrapper =
          tdsp_model_wrapper_IN_RUN;
        tdsp_model_wrapper_B.reset = true;
        tdsp_model_wrapper_B.finalize = true;
      } else {
        tdsp_model_wrapper_DW.counter_i++;
      }

      /* case IN_RUN: */
    } else if (rtb_imu_dt_s > 1342177280U) {
      tdsp_model_wrapper_DW.is_c1_tdsp_model_wrapper =
        tdsp_model_wrapper_IN_INIT;
      tdsp_model_wrapper_B.reset = true;
      tdsp_model_wrapper_B.collect = true;
      tdsp_model_wrapper_DW.counter_i = 0U;
    } else {
      tdsp_model_wrapper_B.reset = false;
      tdsp_model_wrapper_B.finalize = false;
    }

    /* End of Chart: '<S4>/INIT-RUN-CHART' */

    /* Outputs for Atomic SubSystem: '<S4>/calc_init' */
    /* MATLAB Function: '<S9>/calc_init_FixPt' incorporates:
     *  Gain: '<Root>/rescale1'
     *  Gain: '<S1>/Gain1'
     */
    if (tdsp_model_wrapper_B.collect) {
      if (tdsp_model_wrapper_DW.counter == 0U) {
        tdsp_model_wrapper_DW.g_sum[0] = 0;
        tdsp_model_wrapper_DW.a_sum[0] = 0;
        tdsp_model_wrapper_DW.g_sum[1] = 0;
        tdsp_model_wrapper_DW.a_sum[1] = 0;
        tdsp_model_wrapper_DW.g_sum[2] = 0;
        tdsp_model_wrapper_DW.a_sum[2] = 0;
      }

      tdsp_model_wrapper_B.ytmp = (int64_T)tdsp_model_wrapper_DW.g_sum[0] +
        tdsp_model_wrapper_B.RateTransition[0];
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.g_sum[0] = (int32_T)tdsp_model_wrapper_B.ytmp;
      tdsp_model_wrapper_B.ytmp = ((((int64_T)tdsp_model_wrapper_DW.a_sum[0] <<
        5) + tdsp_model_wrapper_B.RateTransition1[0]) + 16LL) >> 5;
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.a_sum[0] = (int32_T)tdsp_model_wrapper_B.ytmp;
      tdsp_model_wrapper_B.ytmp = (int64_T)tdsp_model_wrapper_DW.g_sum[1] +
        tdsp_model_wrapper_B.RateTransition[1];
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.g_sum[1] = (int32_T)tdsp_model_wrapper_B.ytmp;
      tdsp_model_wrapper_B.ytmp = ((((int64_T)tdsp_model_wrapper_DW.a_sum[1] <<
        5) + tdsp_model_wrapper_B.RateTransition1[1]) + 16LL) >> 5;
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.a_sum[1] = (int32_T)tdsp_model_wrapper_B.ytmp;
      tdsp_model_wrapper_B.ytmp = (int64_T)tdsp_model_wrapper_DW.g_sum[2] +
        tdsp_model_wrapper_B.RateTransition[2];
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.g_sum[2] = (int32_T)tdsp_model_wrapper_B.ytmp;
      tdsp_model_wrapper_B.ytmp = ((((int64_T)tdsp_model_wrapper_DW.a_sum[2] <<
        5) + tdsp_model_wrapper_B.RateTransition1[2]) + 16LL) >> 5;
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.a_sum[2] = (int32_T)tdsp_model_wrapper_B.ytmp;
      tdsp_model_wrapper_B.u_c = tdsp_model_wrapper_DW.counter + 67108864ULL;
      if (tdsp_model_wrapper_DW.counter + 67108864ULL > 4294967295ULL) {
        tdsp_model_wrapper_B.u_c = 4294967295ULL;
      }

      tdsp_model_wrapper_DW.counter = (uint32_T)tdsp_model_wrapper_B.u_c;
    }

    if (tdsp_model_wrapper_B.finalize && (tdsp_model_wrapper_DW.counter > 0U)) {
      tdsp_model_wrapper_B.c1 = ((int64_T)tdsp_model_wrapper_DW.g_sum[0] << 32) /
        tdsp_model_wrapper_DW.counter;
      tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.c1 & 1ULL) !=
        0ULL) + (tdsp_model_wrapper_B.c1 >> 1);
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.gb[0] = (int32_T)tdsp_model_wrapper_B.ytmp;
      tdsp_model_wrapper_B.c1 = ((int64_T)tdsp_model_wrapper_DW.a_sum[0] << 31) /
        tdsp_model_wrapper_DW.counter;
      if (tdsp_model_wrapper_B.c1 > 1073741823LL) {
        tdsp_model_wrapper_B.idx_k = MAX_int32_T;
      } else if (tdsp_model_wrapper_B.c1 <= -1073741824LL) {
        tdsp_model_wrapper_B.idx_k = MIN_int32_T;
      } else {
        tdsp_model_wrapper_B.idx_k = (int32_T)tdsp_model_wrapper_B.c1 << 1;
      }

      tdsp_model_wrapper_B.c1 = ((int64_T)tdsp_model_wrapper_DW.g_sum[1] << 32) /
        tdsp_model_wrapper_DW.counter;
      tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.c1 & 1ULL) !=
        0ULL) + (tdsp_model_wrapper_B.c1 >> 1);
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.gb[1] = (int32_T)tdsp_model_wrapper_B.ytmp;
      tdsp_model_wrapper_B.c1 = ((int64_T)tdsp_model_wrapper_DW.a_sum[1] << 31) /
        tdsp_model_wrapper_DW.counter;
      if (tdsp_model_wrapper_B.c1 > 1073741823LL) {
        n_idx_0 = MAX_int32_T;
      } else if (tdsp_model_wrapper_B.c1 <= -1073741824LL) {
        n_idx_0 = MIN_int32_T;
      } else {
        n_idx_0 = (int32_T)tdsp_model_wrapper_B.c1 << 1;
      }

      tdsp_model_wrapper_B.c1 = ((int64_T)tdsp_model_wrapper_DW.g_sum[2] << 32) /
        tdsp_model_wrapper_DW.counter;
      tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.c1 & 1ULL) !=
        0ULL) + (tdsp_model_wrapper_B.c1 >> 1);
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.gb[2] = (int32_T)tdsp_model_wrapper_B.ytmp;
      tdsp_model_wrapper_B.c1 = ((int64_T)tdsp_model_wrapper_DW.a_sum[2] << 31) /
        tdsp_model_wrapper_DW.counter;
      if (tdsp_model_wrapper_B.c1 > 1073741823LL) {
        n_idx_2 = MAX_int32_T;
      } else if (tdsp_model_wrapper_B.c1 <= -1073741824LL) {
        n_idx_2 = MIN_int32_T;
      } else {
        n_idx_2 = (int32_T)tdsp_model_wrapper_B.c1 << 1;
      }

      sLong2MultiWord((int64_T)tdsp_model_wrapper_B.idx_k *
                      tdsp_model_wrapper_B.idx_k,
                      &tdsp_model_wrapper_B.r15.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r15.chunks[0U], 2, 63U,
                          &tdsp_model_wrapper_B.r14.chunks[0U]);
      sLong2MultiWord((int64_T)n_idx_0 * n_idx_0,
                      &tdsp_model_wrapper_B.r16.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r16.chunks[0U], 2, 63U,
                          &tdsp_model_wrapper_B.r15.chunks[0U]);
      MultiWordAdd(&tdsp_model_wrapper_B.r14.chunks[0U],
                   &tdsp_model_wrapper_B.r15.chunks[0U],
                   &tdsp_model_wrapper_B.r13.chunks[0U], 2);
      sMultiWord2MultiWord(&tdsp_model_wrapper_B.r13.chunks[0U], 2,
                           &tdsp_model_wrapper_B.r3.chunks[0U], 3);
      sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 63U,
                    &tdsp_model_wrapper_B.r2.chunks[0U], 3);
      sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
        &tdsp_model_wrapper_B.r12.chunks[0U], 2);
      sMultiWordShr(&tdsp_model_wrapper_B.r12.chunks[0U], 2, 63U,
                    &tdsp_model_wrapper_B.r11.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r11.chunks[0U], 2, 62U,
                          &tdsp_model_wrapper_B.r10.chunks[0U]);
      sLong2MultiWord((int64_T)n_idx_2 * n_idx_2,
                      &tdsp_model_wrapper_B.r12.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r12.chunks[0U], 2, 62U,
                          &tdsp_model_wrapper_B.r11.chunks[0U]);
      MultiWordAdd(&tdsp_model_wrapper_B.r10.chunks[0U],
                   &tdsp_model_wrapper_B.r11.chunks[0U],
                   &tdsp_model_wrapper_B.r9.chunks[0U], 2);
      sMultiWord2MultiWord(&tdsp_model_wrapper_B.r9.chunks[0U], 2,
                           &tdsp_model_wrapper_B.r1.chunks[0U], 3);
      sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 62U,
                    &tdsp_model_wrapper_B.r.chunks[0U], 3);
      sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
        &tdsp_model_wrapper_B.r8.chunks[0U], 2);
      sMultiWordShr(&tdsp_model_wrapper_B.r8.chunks[0U], 2, 62U,
                    &tdsp_model_wrapper_B.r7.chunks[0U], 2);
      sMultiWordShrNear(&tdsp_model_wrapper_B.r7.chunks[0U], 2, 29U,
                        &tdsp_model_wrapper_B.r6.chunks[0U], 2);
      tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
        (&tdsp_model_wrapper_B.r6.chunks[0U], 2);
      if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
        tdsp_model_wrapper_B.u_c = 4294967295ULL;
      }

      if ((uint32_T)tdsp_model_wrapper_B.u_c <= 0U) {
        tdsp_model_wrapper_B.s = 0U;
      } else {
        if ((uint32_T)tdsp_model_wrapper_B.u_c > 65535U) {
          normBitsVal = 16;
        } else {
          normBitsVal = 0;
        }

        tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c >>
          normBitsVal;
        if (tdsp_model_wrapper_B.s > 255U) {
          tdsp_model_wrapper_B.s >>= 8;
          normBitsVal = (int16_T)(normBitsVal | 8);
        }

        if (tdsp_model_wrapper_B.s > 15U) {
          tdsp_model_wrapper_B.s >>= 4;
          normBitsVal = (int16_T)(normBitsVal | 4);
        }

        if (tdsp_model_wrapper_B.s > 3U) {
          tdsp_model_wrapper_B.s >>= 2;
          normBitsVal = (int16_T)(normBitsVal | 2);
        }

        tdsp_model_wrapper_B.s >>= 1;
        if (tdsp_model_wrapper_B.s > 32767U) {
          tdsp_model_wrapper_B.s = 32767U;
        }

        n_idx_1 = (int32_T)((uint32_T)normBitsVal | tdsp_model_wrapper_B.s) + 1;
        if (n_idx_1 > 32767) {
          n_idx_1 = 32767;
        }

        if (n_idx_1 - 25 >= 0) {
          tdsp_model_wrapper_B.u_c = (tdsp_model_wrapper_B.u_c << 32) >>
            (n_idx_1 - 25);
          tdsp_model_wrapper_B.u_c = (uint64_T)((tdsp_model_wrapper_B.u_c &
            16777216ULL) != 0ULL) + (tdsp_model_wrapper_B.u_c >> 25);
          if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
            tdsp_model_wrapper_B.u_c = 4294967295ULL;
          }

          tdsp_model_wrapper_B.y = (int64_T)tdsp_model_wrapper_B.u_c << 1;
        } else {
          tdsp_model_wrapper_B.u_c <<= 25 - n_idx_1;
          if (tdsp_model_wrapper_B.u_c > 33554431ULL) {
            tdsp_model_wrapper_B.s = MAX_uint32_T;
          } else {
            tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c << 7;
          }

          tdsp_model_wrapper_B.y = (int64_T)tdsp_model_wrapper_B.s << 1;
        }

        normBitsVal = (int16_T)((n_idx_1 - 25) >> 1);
        if (normBitsVal << 1 != n_idx_1 - 25) {
          tdsp_model_wrapper_B.y <<= 1;
        }

        tdsp_model_wrapper_B.xNrm = tdsp_model_wrap_localCORDICSQRT
          (tdsp_model_wrapper_B.y);
        if (normBitsVal <= 0) {
          tdsp_model_wrapper_B.u_c = 41489283328ULL;
          sLong2MultiWord(tdsp_model_wrapper_B.xNrm,
                          &tdsp_model_wrapper_B.r11.chunks[0U], 2);
          sMultiWordShl(&tdsp_model_wrapper_B.r11.chunks[0U], 2, 37U,
                        &tdsp_model_wrapper_B.r10.chunks[0U], 2);
          sMultiWord2MultiWord(&tdsp_model_wrapper_B.r10.chunks[0U], 2,
                               &tdsp_model_wrapper_B.r19.chunks[0U], 2);
          MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r19.chunks[0U], 2, 54U,
                                &tdsp_model_wrapper_B.r18.chunks[0U]);
          uMultiWordShr(&tdsp_model_wrapper_B.r18.chunks[0U], 2, (uint32_T)
                        -normBitsVal, &tdsp_model_wrapper_B.r17.chunks[0U], 2);
          ssuMultiWordMul(&tdsp_model_wrapper_B.u_c, 1,
                          &tdsp_model_wrapper_B.r17.chunks[0U], 2,
                          &tdsp_model_wrapper_B.r9.chunks[0U], 2);
          sMultiWordShrNear(&tdsp_model_wrapper_B.r9.chunks[0U], 2, 77U,
                            &tdsp_model_wrapper_B.r8.chunks[0U], 2);
          tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
            (&tdsp_model_wrapper_B.r8.chunks[0U], 2);
          if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
            tdsp_model_wrapper_B.u_c = 4294967295ULL;
          }

          tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c;
        } else {
          tdsp_model_wrapper_B.u_c = 41489283328ULL;
          sLong2MultiWord(tdsp_model_wrapper_B.xNrm,
                          &tdsp_model_wrapper_B.r20.chunks[0U], 2);
          MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r20.chunks[0U], 2, 54U,
                                &tdsp_model_wrapper_B.r19.chunks[0U]);
          uMultiWordShl(&tdsp_model_wrapper_B.r19.chunks[0U], 2, (uint32_T)
                        normBitsVal, &tdsp_model_wrapper_B.r18.chunks[0U], 2);
          MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r18.chunks[0U], 2, 54U,
                                &tdsp_model_wrapper_B.r17.chunks[0U]);
          ssuMultiWordMul(&tdsp_model_wrapper_B.u_c, 1,
                          &tdsp_model_wrapper_B.r17.chunks[0U], 2,
                          &tdsp_model_wrapper_B.r8.chunks[0U], 2);
          sMultiWordShrNear(&tdsp_model_wrapper_B.r8.chunks[0U], 2, 40U,
                            &tdsp_model_wrapper_B.r7.chunks[0U], 2);
          tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
            (&tdsp_model_wrapper_B.r7.chunks[0U], 2);
          if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
            tdsp_model_wrapper_B.u_c = 4294967295ULL;
          }

          tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c;
        }
      }

      if (tdsp_model_wrapper_B.s == 0U) {
        if (tdsp_model_wrapper_B.idx_k < 0) {
          tdsp_model_wrapper_B.b_c1 = MIN_int64_T;
        } else {
          tdsp_model_wrapper_B.b_c1 = MAX_int64_T;
        }
      } else {
        tdsp_model_wrapper_B.b_c1 = ((int64_T)tdsp_model_wrapper_B.idx_k << 29) /
          tdsp_model_wrapper_B.s;
      }

      if (tdsp_model_wrapper_B.b_c1 > 536870911LL) {
        tdsp_model_wrapper_B.idx_k = MAX_int32_T;
      } else if (tdsp_model_wrapper_B.b_c1 <= -536870912LL) {
        tdsp_model_wrapper_B.idx_k = MIN_int32_T;
      } else {
        tdsp_model_wrapper_B.idx_k = (int32_T)tdsp_model_wrapper_B.b_c1 << 2;
      }

      if (tdsp_model_wrapper_B.s == 0U) {
        if (n_idx_0 < 0) {
          tdsp_model_wrapper_B.b_c1 = MIN_int64_T;
        } else {
          tdsp_model_wrapper_B.b_c1 = MAX_int64_T;
        }
      } else {
        tdsp_model_wrapper_B.b_c1 = ((int64_T)n_idx_0 << 29) /
          tdsp_model_wrapper_B.s;
      }

      if (tdsp_model_wrapper_B.b_c1 > 536870911LL) {
        n_idx_0 = MAX_int32_T;
      } else if (tdsp_model_wrapper_B.b_c1 <= -536870912LL) {
        n_idx_0 = MIN_int32_T;
      } else {
        n_idx_0 = (int32_T)tdsp_model_wrapper_B.b_c1 << 2;
      }

      if (tdsp_model_wrapper_B.s == 0U) {
        if (n_idx_2 < 0) {
          tdsp_model_wrapper_B.b_c1 = MIN_int64_T;
        } else {
          tdsp_model_wrapper_B.b_c1 = MAX_int64_T;
        }
      } else {
        tdsp_model_wrapper_B.b_c1 = ((int64_T)n_idx_2 << 29) /
          tdsp_model_wrapper_B.s;
      }

      n_idx_2 = 0;
      tdsp_model_wrapper_B.ytmp = -(int64_T)tdsp_model_wrapper_B.idx_k;
      if (-(int64_T)tdsp_model_wrapper_B.idx_k > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      }

      n_idx_1 = (int32_T)tdsp_model_wrapper_B.ytmp;
      sLong2MultiWord((int64_T)n_idx_0 * n_idx_0,
                      &tdsp_model_wrapper_B.r14.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r14.chunks[0U], 2, 63U,
                          &tdsp_model_wrapper_B.r13.chunks[0U]);
      sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp * (int32_T)
                      tdsp_model_wrapper_B.ytmp,
                      &tdsp_model_wrapper_B.r15.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r15.chunks[0U], 2, 63U,
                          &tdsp_model_wrapper_B.r14.chunks[0U]);
      MultiWordAdd(&tdsp_model_wrapper_B.r13.chunks[0U],
                   &tdsp_model_wrapper_B.r14.chunks[0U],
                   &tdsp_model_wrapper_B.r12.chunks[0U], 2);
      sMultiWord2MultiWord(&tdsp_model_wrapper_B.r12.chunks[0U], 2,
                           &tdsp_model_wrapper_B.r1.chunks[0U], 3);
      sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 63U,
                    &tdsp_model_wrapper_B.r.chunks[0U], 3);
      sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
        &tdsp_model_wrapper_B.r11.chunks[0U], 2);
      sMultiWordShr(&tdsp_model_wrapper_B.r11.chunks[0U], 2, 63U,
                    &tdsp_model_wrapper_B.r10.chunks[0U], 2);
      sMultiWordShrNear(&tdsp_model_wrapper_B.r10.chunks[0U], 2, 29U,
                        &tdsp_model_wrapper_B.r9.chunks[0U], 2);
      tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
        (&tdsp_model_wrapper_B.r9.chunks[0U], 2);
      if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
        tdsp_model_wrapper_B.u_c = 4294967295ULL;
      }

      if ((uint32_T)tdsp_model_wrapper_B.u_c <= 0U) {
        tdsp_model_wrapper_B.n_norm = 0U;
      } else {
        if ((uint32_T)tdsp_model_wrapper_B.u_c > 65535U) {
          normBitsVal = 16;
        } else {
          normBitsVal = 0;
        }

        tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c >>
          normBitsVal;
        if (tdsp_model_wrapper_B.s > 255U) {
          tdsp_model_wrapper_B.s >>= 8;
          normBitsVal = (int16_T)(normBitsVal | 8);
        }

        if (tdsp_model_wrapper_B.s > 15U) {
          tdsp_model_wrapper_B.s >>= 4;
          normBitsVal = (int16_T)(normBitsVal | 4);
        }

        if (tdsp_model_wrapper_B.s > 3U) {
          tdsp_model_wrapper_B.s >>= 2;
          normBitsVal = (int16_T)(normBitsVal | 2);
        }

        tdsp_model_wrapper_B.s >>= 1;
        if (tdsp_model_wrapper_B.s > 32767U) {
          tdsp_model_wrapper_B.s = 32767U;
        }

        tdsp_model_wrapper_B.idx_k = (int32_T)((uint32_T)normBitsVal |
          tdsp_model_wrapper_B.s) + 1;
        if (tdsp_model_wrapper_B.idx_k > 32767) {
          tdsp_model_wrapper_B.idx_k = 32767;
        }

        if (tdsp_model_wrapper_B.idx_k - 31 >= 0) {
          tdsp_model_wrapper_B.u_c = (tdsp_model_wrapper_B.u_c << 32) >>
            (tdsp_model_wrapper_B.idx_k - 31);
          tdsp_model_wrapper_B.u_c = (uint64_T)((tdsp_model_wrapper_B.u_c &
            1073741824ULL) != 0ULL) + (tdsp_model_wrapper_B.u_c >> 31);
          if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
            tdsp_model_wrapper_B.u_c = 4294967295ULL;
          }

          tdsp_model_wrapper_B.c_varargin_1 = (int64_T)tdsp_model_wrapper_B.u_c <<
            1;
        } else {
          tdsp_model_wrapper_B.u_c <<= 31 - tdsp_model_wrapper_B.idx_k;
          if (tdsp_model_wrapper_B.u_c > 2147483647ULL) {
            tdsp_model_wrapper_B.s = MAX_uint32_T;
          } else {
            tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c << 1;
          }

          tdsp_model_wrapper_B.c_varargin_1 = (int64_T)tdsp_model_wrapper_B.s <<
            1;
        }

        normBitsVal = (int16_T)((tdsp_model_wrapper_B.idx_k - 31) >> 1);
        if (normBitsVal << 1 != tdsp_model_wrapper_B.idx_k - 31) {
          tdsp_model_wrapper_B.c_varargin_1 <<= 1;
        }

        tdsp_model_wrapper_B.u_c = 41489283328ULL;
        sLong2MultiWord(tdsp_model_wrap_localCORDICSQRT
                        (tdsp_model_wrapper_B.c_varargin_1),
                        &tdsp_model_wrapper_B.r13.chunks[0U], 2);
        sMultiWordShl(&tdsp_model_wrapper_B.r13.chunks[0U], 2, 37U,
                      &tdsp_model_wrapper_B.r12.chunks[0U], 2);
        sMultiWord2MultiWord(&tdsp_model_wrapper_B.r12.chunks[0U], 2,
                             &tdsp_model_wrapper_B.r19.chunks[0U], 2);
        MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r19.chunks[0U], 2, 54U,
                              &tdsp_model_wrapper_B.r18.chunks[0U]);
        uMultiWordShr(&tdsp_model_wrapper_B.r18.chunks[0U], 2, (uint32_T)
                      -normBitsVal, &tdsp_model_wrapper_B.r17.chunks[0U], 2);
        ssuMultiWordMul(&tdsp_model_wrapper_B.u_c, 1,
                        &tdsp_model_wrapper_B.r17.chunks[0U], 2,
                        &tdsp_model_wrapper_B.r11.chunks[0U], 2);
        sMultiWordShrNear(&tdsp_model_wrapper_B.r11.chunks[0U], 2, 74U,
                          &tdsp_model_wrapper_B.r10.chunks[0U], 2);
        tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
          (&tdsp_model_wrapper_B.r10.chunks[0U], 2);
        if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
          tdsp_model_wrapper_B.u_c = 4294967295ULL;
        }

        tdsp_model_wrapper_B.n_norm = (uint32_T)tdsp_model_wrapper_B.u_c;
      }

      tdsp_model_wrapper_B.s = (uint32_T)((tdsp_model_wrapper_B.n_norm & 1U) !=
        0U) + (tdsp_model_wrapper_B.n_norm >> 1);
      if (tdsp_model_wrapper_B.s > 2147483647U) {
        tdsp_model_wrapper_B.s = 2147483647U;
      }

      if (tdsp_model_wrapper_B.b_c1 > 536870911LL) {
        tdsp_model_wrapper_B.idx_k = MAX_int32_T;
      } else if (tdsp_model_wrapper_B.b_c1 <= -536870912LL) {
        tdsp_model_wrapper_B.idx_k = MIN_int32_T;
      } else {
        tdsp_model_wrapper_B.idx_k = (int32_T)tdsp_model_wrapper_B.b_c1 << 2;
      }

      tdsp_model_wrapper_B.idx_k = tdsp_model_wrapper_cordicatan2((int32_T)
        tdsp_model_wrapper_B.s, tdsp_model_wrapper_B.idx_k);
      if (tdsp_model_wrapper_B.idx_k <= 0) {
        tdsp_model_wrapper_B.s = 0U;
      } else {
        tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.idx_k << 1;
      }

      if (tdsp_model_wrapper_B.n_norm > 2147456U) {
        tdsp_model_wrapper_B.b_c1 = ((int64_T)n_idx_0 << 32) /
          tdsp_model_wrapper_B.n_norm;
        tdsp_model_wrapper_B.b_c1 = (((uint64_T)tdsp_model_wrapper_B.b_c1 & 1ULL)
          != 0ULL) + (tdsp_model_wrapper_B.b_c1 >> 1);
        if (tdsp_model_wrapper_B.b_c1 > 2147483647LL) {
          tdsp_model_wrapper_B.b_c1 = 2147483647LL;
        } else if (tdsp_model_wrapper_B.b_c1 < -2147483648LL) {
          tdsp_model_wrapper_B.b_c1 = -2147483648LL;
        }

        n_idx_0 = (int32_T)tdsp_model_wrapper_B.b_c1;
        tdsp_model_wrapper_B.b_c1 = ((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp
          << 32) / tdsp_model_wrapper_B.n_norm;
        tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.b_c1 & 1ULL)
          != 0ULL) + (tdsp_model_wrapper_B.b_c1 >> 1);
        if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
          tdsp_model_wrapper_B.ytmp = 2147483647LL;
        } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
          tdsp_model_wrapper_B.ytmp = -2147483648LL;
        }

        n_idx_1 = (int32_T)tdsp_model_wrapper_B.ytmp;
        tdsp_model_wrapper_B.b_c1 = div_s64su32(0, tdsp_model_wrapper_B.n_norm);
        tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.b_c1 & 1ULL)
          != 0ULL) + (tdsp_model_wrapper_B.b_c1 >> 1);
        if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
          tdsp_model_wrapper_B.ytmp = 2147483647LL;
        } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
          tdsp_model_wrapper_B.ytmp = -2147483648LL;
        }

        n_idx_2 = (int32_T)tdsp_model_wrapper_B.ytmp;
      }

      tdsp_model_wrapper_B.u_c = ((uint64_T)tdsp_model_wrapper_B.s << 1) >> 1;
      eml_al_cordic_quad_correction_b(tdsp_model_wrapper_B.u_c, &y_quad_adjust,
        &tdsp_model_wrapper_B.z0);
      tdsp_model_wrapper_B.x = 1304065748LL;
      tdsp_model_wrapper_B.c_varargin_1 = 0LL;
      cordic_rotation_kernel_private(&tdsp_model_wrapper_B.x,
        &tdsp_model_wrapper_B.c_varargin_1, tdsp_model_wrapper_B.z0);
      if (y_quad_adjust) {
        tdsp_model_wrapper_B.ytmp = ((uint64_T)
          -tdsp_model_wrapper_B.c_varargin_1 & 4294967296ULL) != 0ULL ?
          -tdsp_model_wrapper_B.c_varargin_1 | -4294967296LL : (int64_T)
          ((uint64_T)-tdsp_model_wrapper_B.c_varargin_1 & 4294967295ULL);
        if (tdsp_model_wrapper_B.ytmp < 0LL) {
          tdsp_model_wrapper_B.ytmp = 0LL;
        }

        tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.ytmp;
      } else {
        if (tdsp_model_wrapper_B.c_varargin_1 < 0LL) {
          tdsp_model_wrapper_B.c_varargin_1 = 0LL;
        }

        tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.c_varargin_1;
      }

      eml_al_cordic_quad_correction_b(tdsp_model_wrapper_B.u_c, &y_quad_adjust,
        &tdsp_model_wrapper_B.z0);
      tdsp_model_wrapper_B.x = 1304065748LL;
      tdsp_model_wrapper_B.ytmp = 0LL;
      cordic_rotation_kernel_private(&tdsp_model_wrapper_B.x,
        &tdsp_model_wrapper_B.ytmp, tdsp_model_wrapper_B.z0);
      if (y_quad_adjust) {
        tdsp_model_wrapper_B.ytmp = ((((uint64_T)-tdsp_model_wrapper_B.x &
          4294967296ULL) != 0ULL ? -tdsp_model_wrapper_B.x | -4294967296LL :
          (int64_T)((uint64_T)-tdsp_model_wrapper_B.x & 4294967295ULL)) + 1LL) >>
          1;
        if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
          tdsp_model_wrapper_B.ytmp = 2147483647LL;
        }

        tdsp_model_wrapper_DW.q[0] = (int32_T)tdsp_model_wrapper_B.ytmp;
      } else {
        tdsp_model_wrapper_B.ytmp = (tdsp_model_wrapper_B.x + 1LL) >> 1;
        if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
          tdsp_model_wrapper_B.ytmp = 2147483647LL;
        } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
          tdsp_model_wrapper_B.ytmp = -2147483648LL;
        }

        tdsp_model_wrapper_DW.q[0] = (int32_T)tdsp_model_wrapper_B.ytmp;
      }

      tdsp_model_wrapper_B.ytmp = (int64_T)n_idx_0 * tdsp_model_wrapper_B.s;
      tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.ytmp &
        1073741824ULL) != 0ULL) + (tdsp_model_wrapper_B.ytmp >> 31);
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.q[1] = (int32_T)tdsp_model_wrapper_B.ytmp;
      tdsp_model_wrapper_B.ytmp = (int64_T)n_idx_1 * tdsp_model_wrapper_B.s;
      tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.ytmp &
        1073741824ULL) != 0ULL) + (tdsp_model_wrapper_B.ytmp >> 31);
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.q[2] = (int32_T)tdsp_model_wrapper_B.ytmp;
      tdsp_model_wrapper_B.ytmp = (int64_T)n_idx_2 * tdsp_model_wrapper_B.s;
      tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.ytmp &
        1073741824ULL) != 0ULL) + (tdsp_model_wrapper_B.ytmp >> 31);
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_DW.q[3] = (int32_T)tdsp_model_wrapper_B.ytmp;
      sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.q[0] *
                      tdsp_model_wrapper_DW.q[3],
                      &tdsp_model_wrapper_B.r22.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r22.chunks[0U], 2, 63U,
                          &tdsp_model_wrapper_B.r21.chunks[0U]);
      sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.q[1] *
                      tdsp_model_wrapper_DW.q[2],
                      &tdsp_model_wrapper_B.r23.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r23.chunks[0U], 2, 63U,
                          &tdsp_model_wrapper_B.r22.chunks[0U]);
      MultiWordAdd(&tdsp_model_wrapper_B.r21.chunks[0U],
                   &tdsp_model_wrapper_B.r22.chunks[0U],
                   &tdsp_model_wrapper_B.r16.chunks[0U], 2);
      sMultiWord2MultiWord(&tdsp_model_wrapper_B.r16.chunks[0U], 2,
                           &tdsp_model_wrapper_B.r1.chunks[0U], 3);
      sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 63U,
                    &tdsp_model_wrapper_B.r.chunks[0U], 3);
      sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
        &tdsp_model_wrapper_B.r15.chunks[0U], 2);
      sMultiWordShr(&tdsp_model_wrapper_B.r15.chunks[0U], 2, 63U,
                    &tdsp_model_wrapper_B.r14.chunks[0U], 2);
      sMultiWordShl(&tdsp_model_wrapper_B.r14.chunks[0U], 2, 1U,
                    &tdsp_model_wrapper_B.r13.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r13.chunks[0U], 2, 61U,
                          &tdsp_model_wrapper_B.r12.chunks[0U]);
      sMultiWordShrNear(&tdsp_model_wrapper_B.r12.chunks[0U], 2, 30U,
                        &tdsp_model_wrapper_B.r11.chunks[0U], 2);
      tdsp_model_wrapper_B.ytmp = MultiWord2sLong
        (&tdsp_model_wrapper_B.r11.chunks[0U]);
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
        tdsp_model_wrapper_B.ytmp = -2147483648LL;
      }

      tdsp_model_wrapper_B.r16 = tmp;
      sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.q[2] *
                      tdsp_model_wrapper_DW.q[2],
                      &tdsp_model_wrapper_B.r28.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r28.chunks[0U], 2, 63U,
                          &tdsp_model_wrapper_B.r27.chunks[0U]);
      sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.q[3] *
                      tdsp_model_wrapper_DW.q[3],
                      &tdsp_model_wrapper_B.r29.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r29.chunks[0U], 2, 63U,
                          &tdsp_model_wrapper_B.r28.chunks[0U]);
      MultiWordAdd(&tdsp_model_wrapper_B.r27.chunks[0U],
                   &tdsp_model_wrapper_B.r28.chunks[0U],
                   &tdsp_model_wrapper_B.r26.chunks[0U], 2);
      sMultiWord2MultiWord(&tdsp_model_wrapper_B.r26.chunks[0U], 2,
                           &tdsp_model_wrapper_B.r3.chunks[0U], 3);
      sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 63U,
                    &tdsp_model_wrapper_B.r2.chunks[0U], 3);
      sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
        &tdsp_model_wrapper_B.r25.chunks[0U], 2);
      sMultiWordShr(&tdsp_model_wrapper_B.r25.chunks[0U], 2, 63U,
                    &tdsp_model_wrapper_B.r24.chunks[0U], 2);
      sMultiWordShl(&tdsp_model_wrapper_B.r24.chunks[0U], 2, 1U,
                    &tdsp_model_wrapper_B.r23.chunks[0U], 2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r23.chunks[0U], 2, 61U,
                          &tdsp_model_wrapper_B.r22.chunks[0U]);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r22.chunks[0U], 2, 60U,
                          &tdsp_model_wrapper_B.r21.chunks[0U]);
      MultiWordSub(&tmp.chunks[0U], &tdsp_model_wrapper_B.r21.chunks[0U],
                   &tdsp_model_wrapper_B.r15.chunks[0U], 2);
      sMultiWord2MultiWord(&tdsp_model_wrapper_B.r15.chunks[0U], 2,
                           &tdsp_model_wrapper_B.r1.chunks[0U], 3);
      sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 60U,
                    &tdsp_model_wrapper_B.r.chunks[0U], 3);
      sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
        &tdsp_model_wrapper_B.r14.chunks[0U], 2);
      sMultiWordShr(&tdsp_model_wrapper_B.r14.chunks[0U], 2, 60U,
                    &tdsp_model_wrapper_B.r13.chunks[0U], 2);
      sMultiWordShrNear(&tdsp_model_wrapper_B.r13.chunks[0U], 2, 30U,
                        &tdsp_model_wrapper_B.r12.chunks[0U], 2);
      tdsp_model_wrapper_B.b_c1 = MultiWord2sLong
        (&tdsp_model_wrapper_B.r12.chunks[0U]);
      if (tdsp_model_wrapper_B.b_c1 > 2147483647LL) {
        tdsp_model_wrapper_B.b_c1 = 2147483647LL;
      } else if (tdsp_model_wrapper_B.b_c1 < -2147483648LL) {
        tdsp_model_wrapper_B.b_c1 = -2147483648LL;
      }

      tdsp_model_wrapper_DW.psi = tdsp_model_wrapper_cordicatan2((int32_T)
        tdsp_model_wrapper_B.ytmp, (int32_T)tdsp_model_wrapper_B.b_c1);
      tdsp_model_wrapper_DW.counter = 0U;
    }

    /* Sum: '<S4>/Add' incorporates:
     *  Gain: '<S1>/Gain1'
     *  MATLAB Function: '<S9>/calc_init_FixPt'
     */
    tdsp_model_wrapper_B.RateTransition[0] =
      (tdsp_model_wrapper_B.RateTransition[0] << 5) - tdsp_model_wrapper_DW.gb[0];
    tdsp_model_wrapper_B.RateTransition[1] =
      (tdsp_model_wrapper_B.RateTransition[1] << 5) - tdsp_model_wrapper_DW.gb[1];
    tdsp_model_wrapper_B.RateTransition[2] =
      (tdsp_model_wrapper_B.RateTransition[2] << 5) - tdsp_model_wrapper_DW.gb[2];

    /* End of Outputs for SubSystem: '<S4>/calc_init' */

    /* Outputs for Atomic SubSystem: '<S4>/RUN_CF_HEADTRACKING' */
    /* Delay: '<S8>/Delay' incorporates:
     *  MATLAB Function: '<S9>/calc_init_FixPt'
     */
    tdsp_model_wrapper_DW.icLoad =
      ((((tdsp_model_wrapper_PrevZCX.Delay_Reset_ZCE == POS_ZCSIG) != (int32_T)
         tdsp_model_wrapper_B.reset) &&
        (tdsp_model_wrapper_PrevZCX.Delay_Reset_ZCE != UNINITIALIZED_ZCSIG)) ||
       tdsp_model_wrapper_B.reset || tdsp_model_wrapper_DW.icLoad);
    tdsp_model_wrapper_PrevZCX.Delay_Reset_ZCE = tdsp_model_wrapper_B.reset;
    if (tdsp_model_wrapper_DW.icLoad) {
      /* Outputs for Atomic SubSystem: '<S4>/calc_init' */
      tdsp_model_wrapper_DW.Delay_DSTATE[0] = tdsp_model_wrapper_DW.q[0];
      tdsp_model_wrapper_DW.Delay_DSTATE[1] = tdsp_model_wrapper_DW.q[1];
      tdsp_model_wrapper_DW.Delay_DSTATE[2] = tdsp_model_wrapper_DW.q[2];
      tdsp_model_wrapper_DW.Delay_DSTATE[3] = tdsp_model_wrapper_DW.q[3];

      /* End of Outputs for SubSystem: '<S4>/calc_init' */
    }

    /* Outputs for Atomic SubSystem: '<S8>/calc_delta_q_gyro' */
    /* MATLAB Function: '<S11>/calc_delta_q_gyro_FixPt' incorporates:
     *  Gain: '<Root>/Gain'
     */
    n_idx_0 = 0;
    n_idx_2 = 0;
    rtb_delta_q_gyro_idx_3 = 0;
    n_idx_1 = 1073741824;
    sLong2MultiWord((int64_T)tdsp_model_wrapper_B.RateTransition[0] *
                    tdsp_model_wrapper_B.RateTransition[0],
                    &tdsp_model_wrapper_B.r26.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r26.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r25.chunks[0U]);
    sLong2MultiWord((int64_T)tdsp_model_wrapper_B.RateTransition[1] *
                    tdsp_model_wrapper_B.RateTransition[1],
                    &tdsp_model_wrapper_B.r27.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r27.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r26.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r25.chunks[0U],
                 &tdsp_model_wrapper_B.r26.chunks[0U],
                 &tdsp_model_wrapper_B.r24.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r24.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r23.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r23.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r22.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r22.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r21.chunks[0U]);
    sLong2MultiWord((int64_T)tdsp_model_wrapper_B.RateTransition[2] *
                    tdsp_model_wrapper_B.RateTransition[2],
                    &tdsp_model_wrapper_B.r23.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r23.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r22.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r21.chunks[0U],
                 &tdsp_model_wrapper_B.r22.chunks[0U],
                 &tdsp_model_wrapper_B.r16.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r16.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r15.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r15.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r14.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r14.chunks[0U], 2, 29U,
                      &tdsp_model_wrapper_B.r13.chunks[0U], 2);
    tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
      (&tdsp_model_wrapper_B.r13.chunks[0U], 2);
    if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
      tdsp_model_wrapper_B.u_c = 4294967295ULL;
    }

    if ((uint32_T)tdsp_model_wrapper_B.u_c <= 0U) {
      tdsp_model_wrapper_B.s = 0U;
    } else {
      if ((uint32_T)tdsp_model_wrapper_B.u_c > 65535U) {
        normBitsVal = 16;
      } else {
        normBitsVal = 0;
      }

      tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c >> normBitsVal;
      if (tdsp_model_wrapper_B.s > 255U) {
        tdsp_model_wrapper_B.s >>= 8;
        normBitsVal = (int16_T)(normBitsVal | 8);
      }

      if (tdsp_model_wrapper_B.s > 15U) {
        tdsp_model_wrapper_B.s >>= 4;
        normBitsVal = (int16_T)(normBitsVal | 4);
      }

      if (tdsp_model_wrapper_B.s > 3U) {
        tdsp_model_wrapper_B.s >>= 2;
        normBitsVal = (int16_T)(normBitsVal | 2);
      }

      tdsp_model_wrapper_B.s >>= 1;
      if (tdsp_model_wrapper_B.s > 32767U) {
        tdsp_model_wrapper_B.s = 32767U;
      }

      tdsp_model_wrapper_B.idx_k = (int32_T)((uint32_T)normBitsVal |
        tdsp_model_wrapper_B.s) + 1;
      if (tdsp_model_wrapper_B.idx_k > 32767) {
        tdsp_model_wrapper_B.idx_k = 32767;
      }

      if (tdsp_model_wrapper_B.idx_k - 21 >= 0) {
        tdsp_model_wrapper_B.u_c = (tdsp_model_wrapper_B.u_c << 32) >>
          (tdsp_model_wrapper_B.idx_k - 21);
        tdsp_model_wrapper_B.u_c = (uint64_T)((tdsp_model_wrapper_B.u_c &
          1048576ULL) != 0ULL) + (tdsp_model_wrapper_B.u_c >> 21);
        if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
          tdsp_model_wrapper_B.u_c = 4294967295ULL;
        }

        tdsp_model_wrapper_B.y = (int64_T)tdsp_model_wrapper_B.u_c << 1;
      } else {
        tdsp_model_wrapper_B.u_c <<= 21 - tdsp_model_wrapper_B.idx_k;
        if (tdsp_model_wrapper_B.u_c > 2097151ULL) {
          tdsp_model_wrapper_B.s = MAX_uint32_T;
        } else {
          tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c << 11;
        }

        tdsp_model_wrapper_B.y = (int64_T)tdsp_model_wrapper_B.s << 1;
      }

      normBitsVal = (int16_T)((tdsp_model_wrapper_B.idx_k - 21) >> 1);
      if (normBitsVal << 1 != tdsp_model_wrapper_B.idx_k - 21) {
        tdsp_model_wrapper_B.y <<= 1;
      }

      tdsp_model_wrapper_B.xNrm = tdsp_model_wrapper_B.y + 2147483648LL;
      tdsp_model_wrapper_B.y = ((uint64_T)(tdsp_model_wrapper_B.y - 2147483648LL)
        & 68719476736ULL) != 0ULL ? (tdsp_model_wrapper_B.y - 2147483648LL) |
        -68719476736LL : (int64_T)((uint64_T)(tdsp_model_wrapper_B.y -
        2147483648LL) & 68719476735ULL);
      tdsp_model_wrapper_B.k = 4;
      for (tdsp_model_wrapper_B.idx_k = 0; tdsp_model_wrapper_B.idx_k < 31;
           tdsp_model_wrapper_B.idx_k++) {
        tdsp_model_wrapper_B.xtmp = tdsp_model_wrapper_B.xNrm >>
          (tdsp_model_wrapper_B.idx_k + 1);
        if (tdsp_model_wrapper_B.y < 0LL) {
          tdsp_model_wrapper_B.ytmp = (tdsp_model_wrapper_B.y >>
            (tdsp_model_wrapper_B.idx_k + 1)) + tdsp_model_wrapper_B.xNrm;
          tdsp_model_wrapper_B.xNrm = ((uint64_T)tdsp_model_wrapper_B.ytmp &
            68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp | -68719476736LL
            : (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp & 68719476735ULL);
          tdsp_model_wrapper_B.ytmp = tdsp_model_wrapper_B.y +
            tdsp_model_wrapper_B.xtmp;
          tdsp_model_wrapper_B.y = ((uint64_T)tdsp_model_wrapper_B.ytmp &
            68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp | -68719476736LL
            : (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp & 68719476735ULL);
        } else {
          tdsp_model_wrapper_B.ytmp = tdsp_model_wrapper_B.xNrm -
            (tdsp_model_wrapper_B.y >> (tdsp_model_wrapper_B.idx_k + 1));
          tdsp_model_wrapper_B.xNrm = ((uint64_T)tdsp_model_wrapper_B.ytmp &
            68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp | -68719476736LL
            : (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp & 68719476735ULL);
          tdsp_model_wrapper_B.ytmp = tdsp_model_wrapper_B.y -
            tdsp_model_wrapper_B.xtmp;
          tdsp_model_wrapper_B.y = ((uint64_T)tdsp_model_wrapper_B.ytmp &
            68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp | -68719476736LL
            : (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp & 68719476735ULL);
        }

        if (tdsp_model_wrapper_B.idx_k + 1 == tdsp_model_wrapper_B.k) {
          tdsp_model_wrapper_B.xtmp = tdsp_model_wrapper_B.xNrm >>
            (tdsp_model_wrapper_B.idx_k + 1);
          if (tdsp_model_wrapper_B.y < 0LL) {
            tdsp_model_wrapper_B.ytmp = (tdsp_model_wrapper_B.y >>
              (tdsp_model_wrapper_B.idx_k + 1)) + tdsp_model_wrapper_B.xNrm;
            tdsp_model_wrapper_B.xNrm = ((uint64_T)tdsp_model_wrapper_B.ytmp &
              68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp |
              -68719476736LL : (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp &
              68719476735ULL);
            tdsp_model_wrapper_B.ytmp = tdsp_model_wrapper_B.y +
              tdsp_model_wrapper_B.xtmp;
            tdsp_model_wrapper_B.y = ((uint64_T)tdsp_model_wrapper_B.ytmp &
              68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp |
              -68719476736LL : (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp &
              68719476735ULL);
          } else {
            tdsp_model_wrapper_B.ytmp = tdsp_model_wrapper_B.xNrm -
              (tdsp_model_wrapper_B.y >> (tdsp_model_wrapper_B.idx_k + 1));
            tdsp_model_wrapper_B.xNrm = ((uint64_T)tdsp_model_wrapper_B.ytmp &
              68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp |
              -68719476736LL : (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp &
              68719476735ULL);
            tdsp_model_wrapper_B.ytmp = tdsp_model_wrapper_B.y -
              tdsp_model_wrapper_B.xtmp;
            tdsp_model_wrapper_B.y = ((uint64_T)tdsp_model_wrapper_B.ytmp &
              68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp |
              -68719476736LL : (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp &
              68719476735ULL);
          }

          tdsp_model_wrapper_B.k = 3 * tdsp_model_wrapper_B.k + 1;
        }
      }

      if (normBitsVal <= 0) {
        tdsp_model_wrapper_B.u_c = 41489283328ULL;
        sLong2MultiWord(tdsp_model_wrapper_B.xNrm,
                        &tdsp_model_wrapper_B.r22.chunks[0U], 2);
        sMultiWordShl(&tdsp_model_wrapper_B.r22.chunks[0U], 2, 37U,
                      &tdsp_model_wrapper_B.r21.chunks[0U], 2);
        sMultiWord2MultiWord(&tdsp_model_wrapper_B.r21.chunks[0U], 2,
                             &tdsp_model_wrapper_B.r19.chunks[0U], 2);
        MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r19.chunks[0U], 2, 54U,
                              &tdsp_model_wrapper_B.r18.chunks[0U]);
        uMultiWordShr(&tdsp_model_wrapper_B.r18.chunks[0U], 2, (uint32_T)
                      -normBitsVal, &tdsp_model_wrapper_B.r17.chunks[0U], 2);
        ssuMultiWordMul(&tdsp_model_wrapper_B.u_c, 1,
                        &tdsp_model_wrapper_B.r17.chunks[0U], 2,
                        &tdsp_model_wrapper_B.r16.chunks[0U], 2);
        sMultiWordShrNear(&tdsp_model_wrapper_B.r16.chunks[0U], 2, 79U,
                          &tdsp_model_wrapper_B.r15.chunks[0U], 2);
        tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
          (&tdsp_model_wrapper_B.r15.chunks[0U], 2);
        if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
          tdsp_model_wrapper_B.u_c = 4294967295ULL;
        }

        tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c;
      } else {
        tdsp_model_wrapper_B.u_c = 41489283328ULL;
        sLong2MultiWord(tdsp_model_wrapper_B.xNrm,
                        &tdsp_model_wrapper_B.r20.chunks[0U], 2);
        MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r20.chunks[0U], 2, 54U,
                              &tdsp_model_wrapper_B.r19.chunks[0U]);
        uMultiWordShl(&tdsp_model_wrapper_B.r19.chunks[0U], 2, (uint32_T)
                      normBitsVal, &tdsp_model_wrapper_B.r18.chunks[0U], 2);
        MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r18.chunks[0U], 2, 54U,
                              &tdsp_model_wrapper_B.r17.chunks[0U]);
        ssuMultiWordMul(&tdsp_model_wrapper_B.u_c, 1,
                        &tdsp_model_wrapper_B.r17.chunks[0U], 2,
                        &tdsp_model_wrapper_B.r15.chunks[0U], 2);
        sMultiWordShrNear(&tdsp_model_wrapper_B.r15.chunks[0U], 2, 42U,
                          &tdsp_model_wrapper_B.r14.chunks[0U], 2);
        tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
          (&tdsp_model_wrapper_B.r14.chunks[0U], 2);
        if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
          tdsp_model_wrapper_B.u_c = 4294967295ULL;
        }

        tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c;
      }
    }

    if (tdsp_model_wrapper_B.s >= 67108U) {
      tdsp_model_wrapper_B.b_c1 = ((int64_T)tdsp_model_wrapper_B.RateTransition
        [0] << 27) / tdsp_model_wrapper_B.s;
      tdsp_model_wrapper_B.c1 = ((int64_T)tdsp_model_wrapper_B.RateTransition[1]
        << 27) / tdsp_model_wrapper_B.s;
      tdsp_model_wrapper_B.xtmp = ((int64_T)tdsp_model_wrapper_B.RateTransition
        [2] << 27) / tdsp_model_wrapper_B.s;
      tdsp_model_wrapper_B.u_c = (uint64_T)tdsp_model_wrapper_B.s * rtb_imu_dt_s;
      tdsp_model_wrapper_B.u_c = (uint64_T)((tdsp_model_wrapper_B.u_c &
        8388608ULL) != 0ULL) + (tdsp_model_wrapper_B.u_c >> 24);
      if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
        tdsp_model_wrapper_B.u_c = 4294967295ULL;
      }

      tdsp_model_wrapper_B.u_c = (tdsp_model_wrapper_B.u_c << 1) >> 1;
      eml_al_cordic_quad_correction_b(tdsp_model_wrapper_B.u_c, &y_quad_adjust,
        &tdsp_model_wrapper_B.z0);
      tdsp_model_wrapper_B.x = 1304065748LL;
      tdsp_model_wrapper_B.c_varargin_1 = 0LL;
      cordic_rotation_kernel_private(&tdsp_model_wrapper_B.x,
        &tdsp_model_wrapper_B.c_varargin_1, tdsp_model_wrapper_B.z0);
      if (y_quad_adjust) {
        tdsp_model_wrapper_B.ytmp = ((uint64_T)
          -tdsp_model_wrapper_B.c_varargin_1 & 4294967296ULL) != 0ULL ?
          -tdsp_model_wrapper_B.c_varargin_1 | -4294967296LL : (int64_T)
          ((uint64_T)-tdsp_model_wrapper_B.c_varargin_1 & 4294967295ULL);
        if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
          tdsp_model_wrapper_B.ytmp = 2147483647LL;
        } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
          tdsp_model_wrapper_B.ytmp = -2147483648LL;
        }

        rtb_delta_q_gyro_idx_3 = (int32_T)tdsp_model_wrapper_B.ytmp;
      } else {
        if (tdsp_model_wrapper_B.c_varargin_1 > 2147483647LL) {
          tdsp_model_wrapper_B.c_varargin_1 = 2147483647LL;
        } else if (tdsp_model_wrapper_B.c_varargin_1 < -2147483648LL) {
          tdsp_model_wrapper_B.c_varargin_1 = -2147483648LL;
        }

        rtb_delta_q_gyro_idx_3 = (int32_T)tdsp_model_wrapper_B.c_varargin_1;
      }

      eml_al_cordic_quad_correction_b(tdsp_model_wrapper_B.u_c, &y_quad_adjust,
        &tdsp_model_wrapper_B.z0);
      tdsp_model_wrapper_B.x = 1304065748LL;
      tdsp_model_wrapper_B.ytmp = 0LL;
      cordic_rotation_kernel_private(&tdsp_model_wrapper_B.x,
        &tdsp_model_wrapper_B.ytmp, tdsp_model_wrapper_B.z0);
      if (y_quad_adjust) {
        tdsp_model_wrapper_B.ytmp = ((((uint64_T)-tdsp_model_wrapper_B.x &
          4294967296ULL) != 0ULL ? -tdsp_model_wrapper_B.x | -4294967296LL :
          (int64_T)((uint64_T)-tdsp_model_wrapper_B.x & 4294967295ULL)) + 1LL) >>
          1;
        if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
          tdsp_model_wrapper_B.ytmp = 2147483647LL;
        }

        n_idx_1 = (int32_T)tdsp_model_wrapper_B.ytmp;
      } else {
        tdsp_model_wrapper_B.ytmp = (tdsp_model_wrapper_B.x + 1LL) >> 1;
        if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
          tdsp_model_wrapper_B.ytmp = 2147483647LL;
        } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
          tdsp_model_wrapper_B.ytmp = -2147483648LL;
        }

        n_idx_1 = (int32_T)tdsp_model_wrapper_B.ytmp;
      }

      if (tdsp_model_wrapper_B.b_c1 > 134217727LL) {
        tdsp_model_wrapper_B.idx_k = MAX_int32_T;
      } else if (tdsp_model_wrapper_B.b_c1 <= -134217728LL) {
        tdsp_model_wrapper_B.idx_k = MIN_int32_T;
      } else {
        tdsp_model_wrapper_B.idx_k = (int32_T)tdsp_model_wrapper_B.b_c1 << 4;
      }

      tdsp_model_wrapper_B.ytmp = (int64_T)tdsp_model_wrapper_B.idx_k *
        rtb_delta_q_gyro_idx_3;
      tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.ytmp &
        1073741824ULL) != 0ULL) + (tdsp_model_wrapper_B.ytmp >> 31);
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      }

      n_idx_0 = (int32_T)tdsp_model_wrapper_B.ytmp;
      if (tdsp_model_wrapper_B.c1 > 134217727LL) {
        tdsp_model_wrapper_B.idx_k = MAX_int32_T;
      } else if (tdsp_model_wrapper_B.c1 <= -134217728LL) {
        tdsp_model_wrapper_B.idx_k = MIN_int32_T;
      } else {
        tdsp_model_wrapper_B.idx_k = (int32_T)tdsp_model_wrapper_B.c1 << 4;
      }

      tdsp_model_wrapper_B.ytmp = (int64_T)tdsp_model_wrapper_B.idx_k *
        rtb_delta_q_gyro_idx_3;
      tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.ytmp &
        1073741824ULL) != 0ULL) + (tdsp_model_wrapper_B.ytmp >> 31);
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      }

      n_idx_2 = (int32_T)tdsp_model_wrapper_B.ytmp;
      if (tdsp_model_wrapper_B.xtmp > 134217727LL) {
        tdsp_model_wrapper_B.idx_k = MAX_int32_T;
      } else if (tdsp_model_wrapper_B.xtmp <= -134217728LL) {
        tdsp_model_wrapper_B.idx_k = MIN_int32_T;
      } else {
        tdsp_model_wrapper_B.idx_k = (int32_T)tdsp_model_wrapper_B.xtmp << 4;
      }

      tdsp_model_wrapper_B.ytmp = (int64_T)tdsp_model_wrapper_B.idx_k *
        rtb_delta_q_gyro_idx_3;
      tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.ytmp &
        1073741824ULL) != 0ULL) + (tdsp_model_wrapper_B.ytmp >> 31);
      if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
        tdsp_model_wrapper_B.ytmp = 2147483647LL;
      }

      rtb_delta_q_gyro_idx_3 = (int32_T)tdsp_model_wrapper_B.ytmp;
    }

    /* End of Outputs for SubSystem: '<S8>/calc_delta_q_gyro' */

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* MATLAB Function: '<S15>/calc_q_gyro_orientaion_FixPt' incorporates:
     *  Delay: '<S8>/Delay'
     */
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[0] * n_idx_1,
                    &tdsp_model_wrapper_B.r33.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r33.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r32.chunks[0U]);
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[1] * n_idx_0,
                    &tdsp_model_wrapper_B.r34.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r34.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r33.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r32.chunks[0U],
                 &tdsp_model_wrapper_B.r33.chunks[0U],
                 &tdsp_model_wrapper_B.r31.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r31.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r5.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r5.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r4.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r4.chunks[0U], 3,
      &tdsp_model_wrapper_B.r30.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r30.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r29.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r29.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r28.chunks[0U]);
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[2] * n_idx_2,
                    &tdsp_model_wrapper_B.r30.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r30.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r29.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r28.chunks[0U],
                 &tdsp_model_wrapper_B.r29.chunks[0U],
                 &tdsp_model_wrapper_B.r27.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r27.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r26.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r26.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r25.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r25.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r24.chunks[0U]);
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[3] *
                    rtb_delta_q_gyro_idx_3, &tdsp_model_wrapper_B.r26.chunks[0U],
                    2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r26.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r25.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r24.chunks[0U],
                 &tdsp_model_wrapper_B.r25.chunks[0U],
                 &tdsp_model_wrapper_B.r23.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r23.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r22.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r22.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r21.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r21.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r16.chunks[0U], 2);
    tdsp_model_wrapper_B.ytmp = MultiWord2sLong
      (&tdsp_model_wrapper_B.r16.chunks[0U]);
    if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
      tdsp_model_wrapper_B.ytmp = 2147483647LL;
    } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
      tdsp_model_wrapper_B.ytmp = -2147483648LL;
    }

    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[0] * n_idx_0,
                    &tdsp_model_wrapper_B.r34.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r34.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r33.chunks[0U]);
    sLong2MultiWord((int64_T)n_idx_1 * tdsp_model_wrapper_DW.Delay_DSTATE[1],
                    &tdsp_model_wrapper_B.r35.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r35.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r34.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r33.chunks[0U],
                 &tdsp_model_wrapper_B.r34.chunks[0U],
                 &tdsp_model_wrapper_B.r32.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r32.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r5.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r5.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r4.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r4.chunks[0U], 3,
      &tdsp_model_wrapper_B.r31.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r31.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r30.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r30.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r29.chunks[0U]);
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[2] *
                    rtb_delta_q_gyro_idx_3, &tdsp_model_wrapper_B.r31.chunks[0U],
                    2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r31.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r30.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r29.chunks[0U],
                 &tdsp_model_wrapper_B.r30.chunks[0U],
                 &tdsp_model_wrapper_B.r28.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r28.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r27.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r27.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r26.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r26.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r25.chunks[0U]);
    sLong2MultiWord((int64_T)n_idx_2 * tdsp_model_wrapper_DW.Delay_DSTATE[3],
                    &tdsp_model_wrapper_B.r27.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r27.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r26.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r25.chunks[0U],
                 &tdsp_model_wrapper_B.r26.chunks[0U],
                 &tdsp_model_wrapper_B.r24.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r24.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r23.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r23.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r22.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r22.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r21.chunks[0U], 2);
    tdsp_model_wrapper_B.b_c1 = MultiWord2sLong
      (&tdsp_model_wrapper_B.r21.chunks[0U]);
    if (tdsp_model_wrapper_B.b_c1 > 2147483647LL) {
      tdsp_model_wrapper_B.b_c1 = 2147483647LL;
    } else if (tdsp_model_wrapper_B.b_c1 < -2147483648LL) {
      tdsp_model_wrapper_B.b_c1 = -2147483648LL;
    }

    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[0] * n_idx_2,
                    &tdsp_model_wrapper_B.r35.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r35.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r34.chunks[0U]);
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[1] *
                    rtb_delta_q_gyro_idx_3, &tdsp_model_wrapper_B.r36.chunks[0U],
                    2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r36.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r35.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r34.chunks[0U],
                 &tdsp_model_wrapper_B.r35.chunks[0U],
                 &tdsp_model_wrapper_B.r33.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r33.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r5.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r5.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r4.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r4.chunks[0U], 3,
      &tdsp_model_wrapper_B.r32.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r32.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r31.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r31.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r30.chunks[0U]);
    sLong2MultiWord((int64_T)n_idx_1 * tdsp_model_wrapper_DW.Delay_DSTATE[2],
                    &tdsp_model_wrapper_B.r32.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r32.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r31.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r30.chunks[0U],
                 &tdsp_model_wrapper_B.r31.chunks[0U],
                 &tdsp_model_wrapper_B.r29.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r29.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r28.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r28.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r27.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r27.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r26.chunks[0U]);
    sLong2MultiWord((int64_T)n_idx_0 * tdsp_model_wrapper_DW.Delay_DSTATE[3],
                    &tdsp_model_wrapper_B.r28.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r28.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r27.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r26.chunks[0U],
                 &tdsp_model_wrapper_B.r27.chunks[0U],
                 &tdsp_model_wrapper_B.r25.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r25.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r24.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r24.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r23.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r23.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r22.chunks[0U], 2);
    tdsp_model_wrapper_B.c1 = MultiWord2sLong(&tdsp_model_wrapper_B.r22.chunks
      [0U]);
    if (tdsp_model_wrapper_B.c1 > 2147483647LL) {
      tdsp_model_wrapper_B.c1 = 2147483647LL;
    } else if (tdsp_model_wrapper_B.c1 < -2147483648LL) {
      tdsp_model_wrapper_B.c1 = -2147483648LL;
    }

    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[0] *
                    rtb_delta_q_gyro_idx_3, &tdsp_model_wrapper_B.r36.chunks[0U],
                    2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r36.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r35.chunks[0U]);
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[1] * n_idx_2,
                    &tdsp_model_wrapper_B.r37.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r37.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r36.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r35.chunks[0U],
                 &tdsp_model_wrapper_B.r36.chunks[0U],
                 &tdsp_model_wrapper_B.r34.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r34.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r5.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r5.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r4.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r4.chunks[0U], 3,
      &tdsp_model_wrapper_B.r33.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r33.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r32.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r32.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r31.chunks[0U]);
    sLong2MultiWord((int64_T)n_idx_0 * tdsp_model_wrapper_DW.Delay_DSTATE[2],
                    &tdsp_model_wrapper_B.r33.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r33.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r32.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r31.chunks[0U],
                 &tdsp_model_wrapper_B.r32.chunks[0U],
                 &tdsp_model_wrapper_B.r30.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r30.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r29.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r29.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r28.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r28.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r27.chunks[0U]);
    sLong2MultiWord((int64_T)n_idx_1 * tdsp_model_wrapper_DW.Delay_DSTATE[3],
                    &tdsp_model_wrapper_B.r29.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r29.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r28.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r27.chunks[0U],
                 &tdsp_model_wrapper_B.r28.chunks[0U],
                 &tdsp_model_wrapper_B.r26.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r26.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r25.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r25.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r24.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r24.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r23.chunks[0U], 2);
    tdsp_model_wrapper_B.xtmp = MultiWord2sLong
      (&tdsp_model_wrapper_B.r23.chunks[0U]);
    if (tdsp_model_wrapper_B.xtmp > 2147483647LL) {
      tdsp_model_wrapper_B.xtmp = 2147483647LL;
    } else if (tdsp_model_wrapper_B.xtmp < -2147483648LL) {
      tdsp_model_wrapper_B.xtmp = -2147483648LL;
    }

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_world' */
    /* MATLAB Function: '<S13>/calc_q_accel_world_FixPt' incorporates:
     *  MATLAB Function: '<S12>/calc_q_accel_body_FixPt'
     *  MATLAB Function: '<S15>/calc_q_gyro_orientaion_FixPt'
     */
    tdsp_model_wrapper_B.c_c = -(int64_T)(int32_T)tdsp_model_wrapper_B.b_c1;
    if (-(int64_T)(int32_T)tdsp_model_wrapper_B.b_c1 > 2147483647LL) {
      tdsp_model_wrapper_B.c_c = 2147483647LL;
    }

    tdsp_model_wrapper_B.c_varargin_1 = -(int64_T)(int32_T)
      tdsp_model_wrapper_B.c1;
    if (-(int64_T)(int32_T)tdsp_model_wrapper_B.c1 > 2147483647LL) {
      tdsp_model_wrapper_B.c_varargin_1 = 2147483647LL;
    }

    tdsp_model_wrapper_B.xNrm = -(int64_T)(int32_T)tdsp_model_wrapper_B.xtmp;
    if (-(int64_T)(int32_T)tdsp_model_wrapper_B.xtmp > 2147483647LL) {
      tdsp_model_wrapper_B.xNrm = 2147483647LL;
    }

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    tdsp_model_wrapper_B.r36 = tmp_0;

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.b_c1 *
                    tdsp_model_wrapper_B.RateTransition1[0],
                    &tdsp_model_wrapper_B.r38.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r38.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r37.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    MultiWordSub(&tmp_0.chunks[0U], &tdsp_model_wrapper_B.r37.chunks[0U],
                 &tdsp_model_wrapper_B.r35.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r35.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r5.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r5.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r4.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r4.chunks[0U], 3,
      &tdsp_model_wrapper_B.r34.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r34.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r33.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r33.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r32.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.c1 *
                    tdsp_model_wrapper_B.RateTransition1[1],
                    &tdsp_model_wrapper_B.r34.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r34.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r33.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r32.chunks[0U],
                 &tdsp_model_wrapper_B.r33.chunks[0U],
                 &tdsp_model_wrapper_B.r31.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r31.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r30.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r30.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r29.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r29.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r28.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.xtmp *
                    tdsp_model_wrapper_B.RateTransition1[2],
                    &tdsp_model_wrapper_B.r30.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r30.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r29.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r28.chunks[0U],
                 &tdsp_model_wrapper_B.r29.chunks[0U],
                 &tdsp_model_wrapper_B.r27.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r27.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r26.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r26.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r25.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r25.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r24.chunks[0U], 2);
    tdsp_model_wrapper_B.y = MultiWord2sLong(&tdsp_model_wrapper_B.r24.chunks[0U]);
    if (tdsp_model_wrapper_B.y > 2147483647LL) {
      tdsp_model_wrapper_B.y = 2147483647LL;
    } else if (tdsp_model_wrapper_B.y < -2147483648LL) {
      tdsp_model_wrapper_B.y = -2147483648LL;
    }

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp *
                    tdsp_model_wrapper_B.RateTransition1[0],
                    &tdsp_model_wrapper_B.r34.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r34.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r33.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.c1 *
                    tdsp_model_wrapper_B.RateTransition1[2],
                    &tdsp_model_wrapper_B.r35.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r35.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r34.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r33.chunks[0U],
                 &tdsp_model_wrapper_B.r34.chunks[0U],
                 &tdsp_model_wrapper_B.r32.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r32.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r31.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r31.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r30.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r30.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r29.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)tdsp_model_wrapper_B.RateTransition1[1] * (int32_T)
                    tdsp_model_wrapper_B.xtmp, &tdsp_model_wrapper_B.r31.chunks
                    [0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r31.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r30.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r29.chunks[0U],
                 &tdsp_model_wrapper_B.r30.chunks[0U],
                 &tdsp_model_wrapper_B.r28.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r28.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r27.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r27.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r26.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r26.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r25.chunks[0U], 2);
    tdsp_model_wrapper_B.i3 = MultiWord2sLong(&tdsp_model_wrapper_B.r25.chunks
      [0U]);
    if (tdsp_model_wrapper_B.i3 > 2147483647LL) {
      tdsp_model_wrapper_B.i3 = 2147483647LL;
    } else if (tdsp_model_wrapper_B.i3 < -2147483648LL) {
      tdsp_model_wrapper_B.i3 = -2147483648LL;
    }

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp *
                    tdsp_model_wrapper_B.RateTransition1[1],
                    &tdsp_model_wrapper_B.r35.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r35.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r34.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.b_c1 *
                    tdsp_model_wrapper_B.RateTransition1[2],
                    &tdsp_model_wrapper_B.r36.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r36.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r35.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r34.chunks[0U],
                 &tdsp_model_wrapper_B.r35.chunks[0U],
                 &tdsp_model_wrapper_B.r33.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r33.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r32.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r32.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r31.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r31.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r30.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)tdsp_model_wrapper_B.RateTransition1[0] * (int32_T)
                    tdsp_model_wrapper_B.xtmp, &tdsp_model_wrapper_B.r32.chunks
                    [0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r32.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r31.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r30.chunks[0U],
                 &tdsp_model_wrapper_B.r31.chunks[0U],
                 &tdsp_model_wrapper_B.r29.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r29.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r28.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r28.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r27.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r27.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r26.chunks[0U], 2);
    tdsp_model_wrapper_B.i2 = MultiWord2sLong(&tdsp_model_wrapper_B.r26.chunks
      [0U]);
    if (tdsp_model_wrapper_B.i2 > 2147483647LL) {
      tdsp_model_wrapper_B.i2 = 2147483647LL;
    } else if (tdsp_model_wrapper_B.i2 < -2147483648LL) {
      tdsp_model_wrapper_B.i2 = -2147483648LL;
    }

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp *
                    tdsp_model_wrapper_B.RateTransition1[2],
                    &tdsp_model_wrapper_B.r36.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r36.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r35.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.b_c1 *
                    tdsp_model_wrapper_B.RateTransition1[1],
                    &tdsp_model_wrapper_B.r37.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r37.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r36.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r35.chunks[0U],
                 &tdsp_model_wrapper_B.r36.chunks[0U],
                 &tdsp_model_wrapper_B.r34.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r34.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r33.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r33.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r32.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r32.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r31.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_body' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)tdsp_model_wrapper_B.RateTransition1[0] * (int32_T)
                    tdsp_model_wrapper_B.c1, &tdsp_model_wrapper_B.r33.chunks[0U],
                    2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_body' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r33.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r32.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r31.chunks[0U],
                 &tdsp_model_wrapper_B.r32.chunks[0U],
                 &tdsp_model_wrapper_B.r30.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r30.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r29.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r29.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r28.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r28.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r27.chunks[0U], 2);
    tdsp_model_wrapper_B.i1 = MultiWord2sLong(&tdsp_model_wrapper_B.r27.chunks
      [0U]);
    if (tdsp_model_wrapper_B.i1 > 2147483647LL) {
      tdsp_model_wrapper_B.i1 = 2147483647LL;
    } else if (tdsp_model_wrapper_B.i1 < -2147483648LL) {
      tdsp_model_wrapper_B.i1 = -2147483648LL;
    }

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.y * (int32_T)
                    tdsp_model_wrapper_B.ytmp, &tdsp_model_wrapper_B.r41.chunks
                    [0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r41.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r40.chunks[0U]);
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.i3 * (int32_T)
                    tdsp_model_wrapper_B.c_c, &tdsp_model_wrapper_B.r42.chunks
                    [0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r42.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r41.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r40.chunks[0U],
                 &tdsp_model_wrapper_B.r41.chunks[0U],
                 &tdsp_model_wrapper_B.r39.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r39.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r5.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r5.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r4.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r4.chunks[0U], 3,
      &tdsp_model_wrapper_B.r38.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r38.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r37.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r37.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r36.chunks[0U]);
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.i2 * (int32_T)
                    tdsp_model_wrapper_B.c_varargin_1,
                    &tdsp_model_wrapper_B.r38.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r38.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r37.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r36.chunks[0U],
                 &tdsp_model_wrapper_B.r37.chunks[0U],
                 &tdsp_model_wrapper_B.r35.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r35.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r34.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r34.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r33.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r33.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r32.chunks[0U]);
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.i1 * (int32_T)
                    tdsp_model_wrapper_B.xNrm, &tdsp_model_wrapper_B.r34.chunks
                    [0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r34.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r33.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r32.chunks[0U],
                 &tdsp_model_wrapper_B.r33.chunks[0U],
                 &tdsp_model_wrapper_B.r31.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r31.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r30.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r30.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r29.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r29.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r28.chunks[0U], 2);
    tdsp_model_wrapper_B.i = MultiWord2sLong(&tdsp_model_wrapper_B.r28.chunks[0U]);
    if (tdsp_model_wrapper_B.i > 2147483647LL) {
      tdsp_model_wrapper_B.i = 2147483647LL;
    } else if (tdsp_model_wrapper_B.i < -2147483648LL) {
      tdsp_model_wrapper_B.i = -2147483648LL;
    }

    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.y * (int32_T)
                    tdsp_model_wrapper_B.c_c, &tdsp_model_wrapper_B.r42.chunks
                    [0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r42.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r41.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp * (int32_T)
                    tdsp_model_wrapper_B.i3, &tdsp_model_wrapper_B.r43.chunks[0U],
                    2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r43.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r42.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r41.chunks[0U],
                 &tdsp_model_wrapper_B.r42.chunks[0U],
                 &tdsp_model_wrapper_B.r40.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r40.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r5.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r5.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r4.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r4.chunks[0U], 3,
      &tdsp_model_wrapper_B.r39.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r39.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r38.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r38.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r37.chunks[0U]);
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.i2 * (int32_T)
                    tdsp_model_wrapper_B.xNrm, &tdsp_model_wrapper_B.r39.chunks
                    [0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r39.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r38.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r37.chunks[0U],
                 &tdsp_model_wrapper_B.r38.chunks[0U],
                 &tdsp_model_wrapper_B.r36.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r36.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r35.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r35.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r34.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r34.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r33.chunks[0U]);
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.c_varargin_1 *
                    (int32_T)tdsp_model_wrapper_B.i1,
                    &tdsp_model_wrapper_B.r35.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r35.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r34.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r33.chunks[0U],
                 &tdsp_model_wrapper_B.r34.chunks[0U],
                 &tdsp_model_wrapper_B.r32.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r32.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r31.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r31.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r30.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r30.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r29.chunks[0U], 2);
    tdsp_model_wrapper_B.x = MultiWord2sLong(&tdsp_model_wrapper_B.r29.chunks[0U]);
    if (tdsp_model_wrapper_B.x > 2147483647LL) {
      tdsp_model_wrapper_B.x = 2147483647LL;
    } else if (tdsp_model_wrapper_B.x < -2147483648LL) {
      tdsp_model_wrapper_B.x = -2147483648LL;
    }

    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.y * (int32_T)
                    tdsp_model_wrapper_B.c_varargin_1,
                    &tdsp_model_wrapper_B.r43.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r43.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r42.chunks[0U]);
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.i3 * (int32_T)
                    tdsp_model_wrapper_B.xNrm, &tdsp_model_wrapper_B.r44.chunks
                    [0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r44.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r43.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r42.chunks[0U],
                 &tdsp_model_wrapper_B.r43.chunks[0U],
                 &tdsp_model_wrapper_B.r41.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r41.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r5.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r5.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r4.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r4.chunks[0U], 3,
      &tdsp_model_wrapper_B.r40.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r40.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r39.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r39.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r38.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp * (int32_T)
                    tdsp_model_wrapper_B.i2, &tdsp_model_wrapper_B.r40.chunks[0U],
                    2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r40.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r39.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r38.chunks[0U],
                 &tdsp_model_wrapper_B.r39.chunks[0U],
                 &tdsp_model_wrapper_B.r37.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r37.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r36.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r36.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r35.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r35.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r34.chunks[0U]);
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.c_c * (int32_T)
                    tdsp_model_wrapper_B.i1, &tdsp_model_wrapper_B.r36.chunks[0U],
                    2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r36.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r35.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r34.chunks[0U],
                 &tdsp_model_wrapper_B.r35.chunks[0U],
                 &tdsp_model_wrapper_B.r33.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r33.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r32.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r32.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r31.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r31.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r30.chunks[0U], 2);
    tdsp_model_wrapper_B.z0 = MultiWord2sLong(&tdsp_model_wrapper_B.r30.chunks
      [0U]);
    if (tdsp_model_wrapper_B.z0 > 2147483647LL) {
      tdsp_model_wrapper_B.z0 = 2147483647LL;
    } else if (tdsp_model_wrapper_B.z0 < -2147483648LL) {
      tdsp_model_wrapper_B.z0 = -2147483648LL;
    }

    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.y * (int32_T)
                    tdsp_model_wrapper_B.xNrm, &tdsp_model_wrapper_B.r44.chunks
                    [0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r44.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r43.chunks[0U]);
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.i3 * (int32_T)
                    tdsp_model_wrapper_B.c_varargin_1,
                    &tdsp_model_wrapper_B.r45.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r45.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r44.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r43.chunks[0U],
                 &tdsp_model_wrapper_B.r44.chunks[0U],
                 &tdsp_model_wrapper_B.r42.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r42.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r5.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r5.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r4.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r4.chunks[0U], 3,
      &tdsp_model_wrapper_B.r41.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r41.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r40.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r40.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r39.chunks[0U]);
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.c_c * (int32_T)
                    tdsp_model_wrapper_B.i2, &tdsp_model_wrapper_B.r41.chunks[0U],
                    2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r41.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r40.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r39.chunks[0U],
                 &tdsp_model_wrapper_B.r40.chunks[0U],
                 &tdsp_model_wrapper_B.r38.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r38.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r37.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r37.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r36.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r36.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r35.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp * (int32_T)
                    tdsp_model_wrapper_B.i1, &tdsp_model_wrapper_B.r37.chunks[0U],
                    2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r37.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r36.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r35.chunks[0U],
                 &tdsp_model_wrapper_B.r36.chunks[0U],
                 &tdsp_model_wrapper_B.r34.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r34.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r33.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r33.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r32.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r32.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r31.chunks[0U], 2);
    tdsp_model_wrapper_B.c_c = MultiWord2sLong(&tdsp_model_wrapper_B.r31.chunks
      [0U]);
    if (tdsp_model_wrapper_B.c_c > 2147483647LL) {
      tdsp_model_wrapper_B.c_c = 2147483647LL;
    } else if (tdsp_model_wrapper_B.c_c < -2147483648LL) {
      tdsp_model_wrapper_B.c_c = -2147483648LL;
    }

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_world' */

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_cf' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_delta_q_gyro' */
    /* MATLAB Function: '<S14>/calc_q_cf_FixPt' incorporates:
     *  Constant: '<Root>/cf_alpha'
     *  MATLAB Function: '<S11>/calc_delta_q_gyro_FixPt'
     *  MATLAB Function: '<S13>/calc_q_accel_world_FixPt'
     */
    n_idx_1 = 0;
    rtb_delta_q_gyro_idx_3 = 0;

    /* End of Outputs for SubSystem: '<S8>/calc_delta_q_gyro' */
    n_idx_2 = 1073741824;

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_world' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.i * (int32_T)
                    tdsp_model_wrapper_B.i, &tdsp_model_wrapper_B.r45.chunks[0U],
                    2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_world' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r45.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r44.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_world' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.x * (int32_T)
                    tdsp_model_wrapper_B.x, &tdsp_model_wrapper_B.r46.chunks[0U],
                    2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_world' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r46.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r45.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r44.chunks[0U],
                 &tdsp_model_wrapper_B.r45.chunks[0U],
                 &tdsp_model_wrapper_B.r43.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r43.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r5.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r5.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r4.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r4.chunks[0U], 3,
      &tdsp_model_wrapper_B.r42.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r42.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r41.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r41.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r40.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_world' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.z0 * (int32_T)
                    tdsp_model_wrapper_B.z0, &tdsp_model_wrapper_B.r42.chunks[0U],
                    2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_world' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r42.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r41.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r40.chunks[0U],
                 &tdsp_model_wrapper_B.r41.chunks[0U],
                 &tdsp_model_wrapper_B.r39.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r39.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r38.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r38.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r37.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r37.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r36.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_world' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.c_c * (int32_T)
                    tdsp_model_wrapper_B.c_c, &tdsp_model_wrapper_B.r38.chunks
                    [0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_accel_world' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r38.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r37.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r36.chunks[0U],
                 &tdsp_model_wrapper_B.r37.chunks[0U],
                 &tdsp_model_wrapper_B.r35.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r35.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r34.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r34.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r33.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r33.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r32.chunks[0U], 2);
    tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
      (&tdsp_model_wrapper_B.r32.chunks[0U], 2);
    if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
      tdsp_model_wrapper_B.u_c = 4294967295ULL;
    }

    if ((uint32_T)tdsp_model_wrapper_B.u_c <= 0U) {
      rtb_imu_dt_s = 0U;
    } else {
      if ((uint32_T)tdsp_model_wrapper_B.u_c > 65535U) {
        normBitsVal = 16;
      } else {
        normBitsVal = 0;
      }

      tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c >> normBitsVal;
      if (tdsp_model_wrapper_B.s > 255U) {
        tdsp_model_wrapper_B.s >>= 8;
        normBitsVal = (int16_T)(normBitsVal | 8);
      }

      if (tdsp_model_wrapper_B.s > 15U) {
        tdsp_model_wrapper_B.s >>= 4;
        normBitsVal = (int16_T)(normBitsVal | 4);
      }

      if (tdsp_model_wrapper_B.s > 3U) {
        tdsp_model_wrapper_B.s >>= 2;
        normBitsVal = (int16_T)(normBitsVal | 2);
      }

      tdsp_model_wrapper_B.s >>= 1;
      if (tdsp_model_wrapper_B.s > 32767U) {
        tdsp_model_wrapper_B.s = 32767U;
      }

      tdsp_model_wrapper_B.idx_k = (int32_T)((uint32_T)normBitsVal |
        tdsp_model_wrapper_B.s) + 1;
      if (tdsp_model_wrapper_B.idx_k > 32767) {
        tdsp_model_wrapper_B.idx_k = 32767;
      }

      if (tdsp_model_wrapper_B.idx_k - 22 >= 0) {
        tdsp_model_wrapper_B.u_c = (tdsp_model_wrapper_B.u_c << 32) >>
          (tdsp_model_wrapper_B.idx_k - 22);
        tdsp_model_wrapper_B.u_c = (uint64_T)((tdsp_model_wrapper_B.u_c &
          2097152ULL) != 0ULL) + (tdsp_model_wrapper_B.u_c >> 22);
        if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
          tdsp_model_wrapper_B.u_c = 4294967295ULL;
        }

        tdsp_model_wrapper_B.y = (int64_T)tdsp_model_wrapper_B.u_c << 1;
      } else {
        tdsp_model_wrapper_B.u_c <<= 22 - tdsp_model_wrapper_B.idx_k;
        if (tdsp_model_wrapper_B.u_c > 4194303ULL) {
          tdsp_model_wrapper_B.s = MAX_uint32_T;
        } else {
          tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c << 10;
        }

        tdsp_model_wrapper_B.y = (int64_T)tdsp_model_wrapper_B.s << 1;
      }

      normBitsVal = (int16_T)((tdsp_model_wrapper_B.idx_k - 22) >> 1);
      if (normBitsVal << 1 != tdsp_model_wrapper_B.idx_k - 22) {
        tdsp_model_wrapper_B.y <<= 1;
      }

      tdsp_model_wrapper_B.xNrm = tdsp_model_wrap_localCORDICSQRT
        (tdsp_model_wrapper_B.y);
      if (normBitsVal <= 0) {
        tdsp_model_wrapper_B.u_c = 41489283328ULL;
        sLong2MultiWord(tdsp_model_wrapper_B.xNrm,
                        &tdsp_model_wrapper_B.r37.chunks[0U], 2);
        sMultiWordShl(&tdsp_model_wrapper_B.r37.chunks[0U], 2, 37U,
                      &tdsp_model_wrapper_B.r36.chunks[0U], 2);
        sMultiWord2MultiWord(&tdsp_model_wrapper_B.r36.chunks[0U], 2,
                             &tdsp_model_wrapper_B.r19.chunks[0U], 2);
        MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r19.chunks[0U], 2, 54U,
                              &tdsp_model_wrapper_B.r18.chunks[0U]);
        uMultiWordShr(&tdsp_model_wrapper_B.r18.chunks[0U], 2, (uint32_T)
                      -normBitsVal, &tdsp_model_wrapper_B.r17.chunks[0U], 2);
        ssuMultiWordMul(&tdsp_model_wrapper_B.u_c, 1,
                        &tdsp_model_wrapper_B.r17.chunks[0U], 2,
                        &tdsp_model_wrapper_B.r35.chunks[0U], 2);
        sMultiWordShrNear(&tdsp_model_wrapper_B.r35.chunks[0U], 2, 79U,
                          &tdsp_model_wrapper_B.r34.chunks[0U], 2);
        tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
          (&tdsp_model_wrapper_B.r34.chunks[0U], 2);
        if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
          tdsp_model_wrapper_B.u_c = 4294967295ULL;
        }

        rtb_imu_dt_s = (uint32_T)tdsp_model_wrapper_B.u_c;
      } else {
        tdsp_model_wrapper_B.u_c = 41489283328ULL;
        sLong2MultiWord(tdsp_model_wrapper_B.xNrm,
                        &tdsp_model_wrapper_B.r20.chunks[0U], 2);
        MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r20.chunks[0U], 2, 54U,
                              &tdsp_model_wrapper_B.r19.chunks[0U]);
        uMultiWordShl(&tdsp_model_wrapper_B.r19.chunks[0U], 2, (uint32_T)
                      normBitsVal, &tdsp_model_wrapper_B.r18.chunks[0U], 2);
        MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r18.chunks[0U], 2, 54U,
                              &tdsp_model_wrapper_B.r17.chunks[0U]);
        ssuMultiWordMul(&tdsp_model_wrapper_B.u_c, 1,
                        &tdsp_model_wrapper_B.r17.chunks[0U], 2,
                        &tdsp_model_wrapper_B.r34.chunks[0U], 2);
        sMultiWordShrNear(&tdsp_model_wrapper_B.r34.chunks[0U], 2, 42U,
                          &tdsp_model_wrapper_B.r33.chunks[0U], 2);
        tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
          (&tdsp_model_wrapper_B.r33.chunks[0U], 2);
        if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
          tdsp_model_wrapper_B.u_c = 4294967295ULL;
        }

        rtb_imu_dt_s = (uint32_T)tdsp_model_wrapper_B.u_c;
      }
    }

    if (rtb_imu_dt_s > 2147483647U) {
      tdsp_model_wrapper_B.s = MAX_uint32_T;
    } else {
      tdsp_model_wrapper_B.s = rtb_imu_dt_s << 1;
    }

    if (tdsp_model_wrapper_B.s == 0U) {
      /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_world' */
      if ((int32_T)tdsp_model_wrapper_B.x < 0) {
        tdsp_model_wrapper_B.c_varargin_1 = MIN_int64_T;
      } else {
        tdsp_model_wrapper_B.c_varargin_1 = MAX_int64_T;
      }

      if ((int32_T)tdsp_model_wrapper_B.z0 < 0) {
        tdsp_model_wrapper_B.z0 = MIN_int64_T;
      } else {
        tdsp_model_wrapper_B.z0 = MAX_int64_T;
      }

      if ((int32_T)tdsp_model_wrapper_B.c_c < 0) {
        tdsp_model_wrapper_B.c_c = MIN_int64_T;
      } else {
        tdsp_model_wrapper_B.c_c = MAX_int64_T;
      }

      /* End of Outputs for SubSystem: '<S8>/calc_q_accel_world' */
    } else {
      /* Outputs for Atomic SubSystem: '<S8>/calc_q_accel_world' */
      tdsp_model_wrapper_B.c_varargin_1 = ((int64_T)(int32_T)
        tdsp_model_wrapper_B.x << 28) / tdsp_model_wrapper_B.s;
      tdsp_model_wrapper_B.z0 = ((int64_T)(int32_T)tdsp_model_wrapper_B.z0 << 28)
        / tdsp_model_wrapper_B.s;
      tdsp_model_wrapper_B.c_c = ((int64_T)(int32_T)tdsp_model_wrapper_B.c_c <<
        28) / tdsp_model_wrapper_B.s;

      /* End of Outputs for SubSystem: '<S8>/calc_q_accel_world' */
    }

    if (tdsp_model_wrapper_B.c_c > 268435455LL) {
      tdsp_model_wrapper_B.k = MAX_int32_T;
    } else if (tdsp_model_wrapper_B.c_c <= -268435456LL) {
      tdsp_model_wrapper_B.k = MIN_int32_T;
    } else {
      tdsp_model_wrapper_B.k = (int32_T)tdsp_model_wrapper_B.c_c << 3;
    }

    if (tdsp_model_wrapper_B.k > 1073741824) {
      tdsp_model_wrapper_B.k = 1073741824;
    } else if (tdsp_model_wrapper_B.k < -1073741824) {
      tdsp_model_wrapper_B.k = -1073741824;
    }

    if (tdsp_model_wrapper_B.z0 > 268435455LL) {
      tdsp_model_wrapper_B.idx_k = MAX_int32_T;
    } else if (tdsp_model_wrapper_B.z0 <= -268435456LL) {
      tdsp_model_wrapper_B.idx_k = MIN_int32_T;
    } else {
      tdsp_model_wrapper_B.idx_k = (int32_T)tdsp_model_wrapper_B.z0 << 3;
    }

    if (tdsp_model_wrapper_B.c_varargin_1 > 268435455LL) {
      tdsp_model_wrapper_B.c_c = -2147483647LL;
      n_idx_0 = MAX_int32_T;
    } else if (tdsp_model_wrapper_B.c_varargin_1 <= -268435456LL) {
      tdsp_model_wrapper_B.c_c = 2147483648LL;
      n_idx_0 = MIN_int32_T;
    } else {
      n_idx_0 = (int32_T)tdsp_model_wrapper_B.c_varargin_1 << 3;
      tdsp_model_wrapper_B.c_c = -(int64_T)n_idx_0;
    }

    if (-(int64_T)n_idx_0 > 2147483647LL) {
      tdsp_model_wrapper_B.c_c = 2147483647LL;
    }

    sLong2MultiWord((int64_T)tdsp_model_wrapper_B.idx_k *
                    tdsp_model_wrapper_B.idx_k,
                    &tdsp_model_wrapper_B.r40.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r40.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r39.chunks[0U]);
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.c_c * (int32_T)
                    tdsp_model_wrapper_B.c_c, &tdsp_model_wrapper_B.r41.chunks
                    [0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r41.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r40.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r39.chunks[0U],
                 &tdsp_model_wrapper_B.r40.chunks[0U],
                 &tdsp_model_wrapper_B.r38.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r38.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r37.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r37.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r36.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r36.chunks[0U], 2, 29U,
                      &tdsp_model_wrapper_B.r35.chunks[0U], 2);
    tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
      (&tdsp_model_wrapper_B.r35.chunks[0U], 2);
    if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
      tdsp_model_wrapper_B.u_c = 4294967295ULL;
    }

    if ((uint32_T)tdsp_model_wrapper_B.u_c <= 0U) {
      rtb_imu_dt_s = 0U;
    } else {
      if ((uint32_T)tdsp_model_wrapper_B.u_c > 65535U) {
        normBitsVal = 16;
      } else {
        normBitsVal = 0;
      }

      tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c >> normBitsVal;
      if (tdsp_model_wrapper_B.s > 255U) {
        tdsp_model_wrapper_B.s >>= 8;
        normBitsVal = (int16_T)(normBitsVal | 8);
      }

      if (tdsp_model_wrapper_B.s > 15U) {
        tdsp_model_wrapper_B.s >>= 4;
        normBitsVal = (int16_T)(normBitsVal | 4);
      }

      if (tdsp_model_wrapper_B.s > 3U) {
        tdsp_model_wrapper_B.s >>= 2;
        normBitsVal = (int16_T)(normBitsVal | 2);
      }

      tdsp_model_wrapper_B.s >>= 1;
      if (tdsp_model_wrapper_B.s > 32767U) {
        tdsp_model_wrapper_B.s = 32767U;
      }

      n_idx_0 = (int32_T)((uint32_T)normBitsVal | tdsp_model_wrapper_B.s) + 1;
      if (n_idx_0 > 32767) {
        n_idx_0 = 32767;
      }

      if (n_idx_0 - 31 >= 0) {
        tdsp_model_wrapper_B.u_c = (tdsp_model_wrapper_B.u_c << 32) >> (n_idx_0
          - 31);
        tdsp_model_wrapper_B.u_c = (uint64_T)((tdsp_model_wrapper_B.u_c &
          1073741824ULL) != 0ULL) + (tdsp_model_wrapper_B.u_c >> 31);
        if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
          tdsp_model_wrapper_B.u_c = 4294967295ULL;
        }

        tdsp_model_wrapper_B.c_varargin_1 = (int64_T)tdsp_model_wrapper_B.u_c <<
          1;
      } else {
        tdsp_model_wrapper_B.u_c <<= 31 - n_idx_0;
        if (tdsp_model_wrapper_B.u_c > 2147483647ULL) {
          tdsp_model_wrapper_B.s = MAX_uint32_T;
        } else {
          tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c << 1;
        }

        tdsp_model_wrapper_B.c_varargin_1 = (int64_T)tdsp_model_wrapper_B.s << 1;
      }

      normBitsVal = (int16_T)((n_idx_0 - 31) >> 1);
      if (normBitsVal << 1 != n_idx_0 - 31) {
        tdsp_model_wrapper_B.c_varargin_1 <<= 1;
      }

      tdsp_model_wrapper_B.u_c = 41489283328ULL;
      sLong2MultiWord(tdsp_model_wrap_localCORDICSQRT
                      (tdsp_model_wrapper_B.c_varargin_1),
                      &tdsp_model_wrapper_B.r39.chunks[0U], 2);
      sMultiWordShl(&tdsp_model_wrapper_B.r39.chunks[0U], 2, 37U,
                    &tdsp_model_wrapper_B.r38.chunks[0U], 2);
      sMultiWord2MultiWord(&tdsp_model_wrapper_B.r38.chunks[0U], 2,
                           &tdsp_model_wrapper_B.r19.chunks[0U], 2);
      MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r19.chunks[0U], 2, 54U,
                            &tdsp_model_wrapper_B.r18.chunks[0U]);
      uMultiWordShr(&tdsp_model_wrapper_B.r18.chunks[0U], 2, (uint32_T)
                    -normBitsVal, &tdsp_model_wrapper_B.r17.chunks[0U], 2);
      ssuMultiWordMul(&tdsp_model_wrapper_B.u_c, 1,
                      &tdsp_model_wrapper_B.r17.chunks[0U], 2,
                      &tdsp_model_wrapper_B.r37.chunks[0U], 2);
      sMultiWordShrNear(&tdsp_model_wrapper_B.r37.chunks[0U], 2, 74U,
                        &tdsp_model_wrapper_B.r36.chunks[0U], 2);
      tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
        (&tdsp_model_wrapper_B.r36.chunks[0U], 2);
      if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
        tdsp_model_wrapper_B.u_c = 4294967295ULL;
      }

      rtb_imu_dt_s = (uint32_T)tdsp_model_wrapper_B.u_c;
    }

    if (rtb_imu_dt_s >= 2147456U) {
      if (tdsp_model_wrapper_B.k >= 0) {
        n_idx_0 = tdsp_model_wr_iScalarCordicACos(tdsp_model_wrapper_B.k, 31, e);
      } else {
        n_idx_0 = 1686629713 - tdsp_model_wr_iScalarCordicACos
          (-tdsp_model_wrapper_B.k, 31, e);
      }

      sLong2MultiWord(n_idx_0 * 21474836LL, &tdsp_model_wrapper_B.r39.chunks[0U],
                      2);
      MultiWordSignedWrap(&tdsp_model_wrapper_B.r39.chunks[0U], 2, 63U,
                          &tdsp_model_wrapper_B.r38.chunks[0U]);
      sMultiWordShrNear(&tdsp_model_wrapper_B.r38.chunks[0U], 2, 31U,
                        &tdsp_model_wrapper_B.r37.chunks[0U], 2);
      tdsp_model_wrapper_B.c_varargin_1 = MultiWord2sLong
        (&tdsp_model_wrapper_B.r37.chunks[0U]);
      if (tdsp_model_wrapper_B.c_varargin_1 > 2147483647LL) {
        tdsp_model_wrapper_B.c_varargin_1 = 2147483647LL;
      } else if (tdsp_model_wrapper_B.c_varargin_1 < -2147483648LL) {
        tdsp_model_wrapper_B.c_varargin_1 = -2147483648LL;
      }

      tdsp_model_wrapper_B.c_varargin_1 = ((int64_T)(int32_T)
        tdsp_model_wrapper_B.c_varargin_1 << 1) >> 1;
      eml_al_cordic_quad_correctio_bz(tdsp_model_wrapper_B.c_varargin_1,
        &y_quad_adjust, &tdsp_model_wrapper_B.z0);
      tdsp_model_wrapper_B.x = 1304065748LL;
      tdsp_model_wrapper_B.y = 0LL;
      cordic_rotation_kernel_privat_m(&tdsp_model_wrapper_B.x,
        &tdsp_model_wrapper_B.y, tdsp_model_wrapper_B.z0);
      if (y_quad_adjust) {
        tdsp_model_wrapper_B.xNrm = ((uint64_T)-tdsp_model_wrapper_B.y &
          4294967296ULL) != 0ULL ? -tdsp_model_wrapper_B.y | -4294967296LL :
          (int64_T)((uint64_T)-tdsp_model_wrapper_B.y & 4294967295ULL);
        if (tdsp_model_wrapper_B.xNrm > 2147483647LL) {
          tdsp_model_wrapper_B.xNrm = 2147483647LL;
        } else if (tdsp_model_wrapper_B.xNrm < -2147483648LL) {
          tdsp_model_wrapper_B.xNrm = -2147483648LL;
        }

        rtb_delta_q_gyro_idx_3 = (int32_T)tdsp_model_wrapper_B.xNrm;
      } else {
        if (tdsp_model_wrapper_B.y > 2147483647LL) {
          tdsp_model_wrapper_B.y = 2147483647LL;
        } else if (tdsp_model_wrapper_B.y < -2147483648LL) {
          tdsp_model_wrapper_B.y = -2147483648LL;
        }

        rtb_delta_q_gyro_idx_3 = (int32_T)tdsp_model_wrapper_B.y;
      }

      eml_al_cordic_quad_correctio_bz(tdsp_model_wrapper_B.c_varargin_1,
        &y_quad_adjust, &tdsp_model_wrapper_B.z0);
      tdsp_model_wrapper_B.x = 1304065748LL;
      tdsp_model_wrapper_B.c_varargin_1 = 0LL;
      cordic_rotation_kernel_privat_m(&tdsp_model_wrapper_B.x,
        &tdsp_model_wrapper_B.c_varargin_1, tdsp_model_wrapper_B.z0);
      if (y_quad_adjust) {
        tdsp_model_wrapper_B.c_varargin_1 = ((((uint64_T)-tdsp_model_wrapper_B.x
          & 4294967296ULL) != 0ULL ? -tdsp_model_wrapper_B.x | -4294967296LL :
          (int64_T)((uint64_T)-tdsp_model_wrapper_B.x & 4294967295ULL)) + 1LL) >>
          1;
        if (tdsp_model_wrapper_B.c_varargin_1 > 2147483647LL) {
          tdsp_model_wrapper_B.c_varargin_1 = 2147483647LL;
        }

        n_idx_2 = (int32_T)tdsp_model_wrapper_B.c_varargin_1;
      } else {
        tdsp_model_wrapper_B.c_varargin_1 = (tdsp_model_wrapper_B.x + 1LL) >> 1;
        if (tdsp_model_wrapper_B.c_varargin_1 > 2147483647LL) {
          tdsp_model_wrapper_B.c_varargin_1 = 2147483647LL;
        } else if (tdsp_model_wrapper_B.c_varargin_1 < -2147483648LL) {
          tdsp_model_wrapper_B.c_varargin_1 = -2147483648LL;
        }

        n_idx_2 = (int32_T)tdsp_model_wrapper_B.c_varargin_1;
      }

      tdsp_model_wrapper_B.u_c = (uint64_T)(((int64_T)tdsp_model_wrapper_B.idx_k
        << 32) / rtb_imu_dt_s);
      tdsp_model_wrapper_B.u1 = (uint64_T)rtb_delta_q_gyro_idx_3;
      sMultiWordMul(&tdsp_model_wrapper_B.u_c, 1, &tdsp_model_wrapper_B.u1, 1,
                    &tdsp_model_wrapper_B.r39.chunks[0U], 2);
      sMultiWordShrNear(&tdsp_model_wrapper_B.r39.chunks[0U], 2, 32U,
                        &tdsp_model_wrapper_B.r38.chunks[0U], 2);
      tdsp_model_wrapper_B.c_varargin_1 = sMultiWord2sLongSat
        (&tdsp_model_wrapper_B.r38.chunks[0U], 2);
      if (tdsp_model_wrapper_B.c_varargin_1 > 2147483647LL) {
        tdsp_model_wrapper_B.c_varargin_1 = 2147483647LL;
      } else if (tdsp_model_wrapper_B.c_varargin_1 < -2147483648LL) {
        tdsp_model_wrapper_B.c_varargin_1 = -2147483648LL;
      }

      n_idx_1 = (int32_T)tdsp_model_wrapper_B.c_varargin_1;
      tdsp_model_wrapper_B.u_c = (uint64_T)(((int64_T)(int32_T)
        tdsp_model_wrapper_B.c_c << 32) / rtb_imu_dt_s);
      sMultiWordMul(&tdsp_model_wrapper_B.u_c, 1, &tdsp_model_wrapper_B.u1, 1,
                    &tdsp_model_wrapper_B.r40.chunks[0U], 2);
      sMultiWordShrNear(&tdsp_model_wrapper_B.r40.chunks[0U], 2, 32U,
                        &tdsp_model_wrapper_B.r39.chunks[0U], 2);
      tdsp_model_wrapper_B.c_c = sMultiWord2sLongSat
        (&tdsp_model_wrapper_B.r39.chunks[0U], 2);
      if (tdsp_model_wrapper_B.c_c > 2147483647LL) {
        tdsp_model_wrapper_B.c_c = 2147483647LL;
      } else if (tdsp_model_wrapper_B.c_c < -2147483648LL) {
        tdsp_model_wrapper_B.c_c = -2147483648LL;
      }

      rtb_delta_q_gyro_idx_3 = (int32_T)tdsp_model_wrapper_B.c_c;
    }

    /* End of MATLAB Function: '<S14>/calc_q_cf_FixPt' */
    /* End of Outputs for SubSystem: '<S8>/calc_q_cf' */

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    /* MATLAB Function: '<S16>/calc_q_orientation_FixPt' incorporates:
     *  MATLAB Function: '<S15>/calc_q_gyro_orientaion_FixPt'
     */
    sLong2MultiWord((int64_T)n_idx_2 * (int32_T)tdsp_model_wrapper_B.ytmp,
                    &tdsp_model_wrapper_B.r49.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r49.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r48.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)n_idx_1 * (int32_T)tdsp_model_wrapper_B.b_c1,
                    &tdsp_model_wrapper_B.r50.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r50.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r49.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r48.chunks[0U],
                 &tdsp_model_wrapper_B.r49.chunks[0U],
                 &tdsp_model_wrapper_B.r47.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r47.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r46.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r46.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r45.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r45.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r44.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)rtb_delta_q_gyro_idx_3 * (int32_T)
                    tdsp_model_wrapper_B.c1, &tdsp_model_wrapper_B.r46.chunks[0U],
                    2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r46.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r45.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r44.chunks[0U],
                 &tdsp_model_wrapper_B.r45.chunks[0U],
                 &tdsp_model_wrapper_B.r43.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r43.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r42.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r42.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r41.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r41.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r40.chunks[0U], 2);
    tdsp_model_wrapper_B.c_c = MultiWord2sLong(&tdsp_model_wrapper_B.r40.chunks
      [0U]);
    if (tdsp_model_wrapper_B.c_c > 2147483647LL) {
      tdsp_model_wrapper_B.c_c = 2147483647LL;
    } else if (tdsp_model_wrapper_B.c_c < -2147483648LL) {
      tdsp_model_wrapper_B.c_c = -2147483648LL;
    }

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)n_idx_2 * (int32_T)tdsp_model_wrapper_B.b_c1,
                    &tdsp_model_wrapper_B.r50.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r50.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r49.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp * n_idx_1,
                    &tdsp_model_wrapper_B.r51.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r51.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r50.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r49.chunks[0U],
                 &tdsp_model_wrapper_B.r50.chunks[0U],
                 &tdsp_model_wrapper_B.r48.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r48.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r47.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r47.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r46.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r46.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r45.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)rtb_delta_q_gyro_idx_3 * (int32_T)
                    tdsp_model_wrapper_B.xtmp, &tdsp_model_wrapper_B.r47.chunks
                    [0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r47.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r46.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r45.chunks[0U],
                 &tdsp_model_wrapper_B.r46.chunks[0U],
                 &tdsp_model_wrapper_B.r44.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r44.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r43.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r43.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r42.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r42.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r41.chunks[0U], 2);
    tdsp_model_wrapper_B.c_varargin_1 = MultiWord2sLong
      (&tdsp_model_wrapper_B.r41.chunks[0U]);
    if (tdsp_model_wrapper_B.c_varargin_1 > 2147483647LL) {
      tdsp_model_wrapper_B.c_varargin_1 = 2147483647LL;
    } else if (tdsp_model_wrapper_B.c_varargin_1 < -2147483648LL) {
      tdsp_model_wrapper_B.c_varargin_1 = -2147483648LL;
    }

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)n_idx_2 * (int32_T)tdsp_model_wrapper_B.c1,
                    &tdsp_model_wrapper_B.r51.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r51.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r50.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)n_idx_1 * (int32_T)tdsp_model_wrapper_B.xtmp,
                    &tdsp_model_wrapper_B.r52.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r52.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r51.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r50.chunks[0U],
                 &tdsp_model_wrapper_B.r51.chunks[0U],
                 &tdsp_model_wrapper_B.r49.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r49.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r48.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r48.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r47.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r47.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r46.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp *
                    rtb_delta_q_gyro_idx_3, &tdsp_model_wrapper_B.r48.chunks[0U],
                    2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r48.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r47.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r46.chunks[0U],
                 &tdsp_model_wrapper_B.r47.chunks[0U],
                 &tdsp_model_wrapper_B.r45.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r45.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r44.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r44.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r43.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r43.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r42.chunks[0U], 2);
    tdsp_model_wrapper_B.ytmp = MultiWord2sLong
      (&tdsp_model_wrapper_B.r42.chunks[0U]);
    if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
      tdsp_model_wrapper_B.ytmp = 2147483647LL;
    } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
      tdsp_model_wrapper_B.ytmp = -2147483648LL;
    }

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)n_idx_2 * (int32_T)tdsp_model_wrapper_B.xtmp,
                    &tdsp_model_wrapper_B.r52.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r52.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r51.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)n_idx_1 * (int32_T)tdsp_model_wrapper_B.c1,
                    &tdsp_model_wrapper_B.r53.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r53.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r52.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r51.chunks[0U],
                 &tdsp_model_wrapper_B.r52.chunks[0U],
                 &tdsp_model_wrapper_B.r50.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r50.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r49.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r49.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r48.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r48.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r47.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_gyro_orientaion' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.b_c1 *
                    rtb_delta_q_gyro_idx_3, &tdsp_model_wrapper_B.r49.chunks[0U],
                    2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_gyro_orientaion' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r49.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r48.chunks[0U]);
    MultiWordSub(&tdsp_model_wrapper_B.r47.chunks[0U],
                 &tdsp_model_wrapper_B.r48.chunks[0U],
                 &tdsp_model_wrapper_B.r46.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r46.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r45.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r45.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r44.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r44.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r43.chunks[0U], 2);
    tdsp_model_wrapper_B.b_c1 = MultiWord2sLong
      (&tdsp_model_wrapper_B.r43.chunks[0U]);
    if (tdsp_model_wrapper_B.b_c1 > 2147483647LL) {
      tdsp_model_wrapper_B.b_c1 = 2147483647LL;
    } else if (tdsp_model_wrapper_B.b_c1 < -2147483648LL) {
      tdsp_model_wrapper_B.b_c1 = -2147483648LL;
    }

    /* Outputs for Atomic SubSystem: '<S8>/normalization' */
    /* MATLAB Function: '<S17>/normalization_FixPt' incorporates:
     *  MATLAB Function: '<S16>/calc_q_orientation_FixPt'
     */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.c_c * (int32_T)
                    tdsp_model_wrapper_B.c_c, &tdsp_model_wrapper_B.r57.chunks
                    [0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r57.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r56.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.c_varargin_1 *
                    (int32_T)tdsp_model_wrapper_B.c_varargin_1,
                    &tdsp_model_wrapper_B.r58.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r58.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r57.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r56.chunks[0U],
                 &tdsp_model_wrapper_B.r57.chunks[0U],
                 &tdsp_model_wrapper_B.r55.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r55.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r5.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r5.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r4.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r4.chunks[0U], 3,
      &tdsp_model_wrapper_B.r54.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r54.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r53.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r53.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r52.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp * (int32_T)
                    tdsp_model_wrapper_B.ytmp, &tdsp_model_wrapper_B.r54.chunks
                    [0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r54.chunks[0U], 2, 62U,
                        &tdsp_model_wrapper_B.r53.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r52.chunks[0U],
                 &tdsp_model_wrapper_B.r53.chunks[0U],
                 &tdsp_model_wrapper_B.r51.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r51.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r50.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r50.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.r49.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r49.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r48.chunks[0U]);

    /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
    sLong2MultiWord((int64_T)(int32_T)tdsp_model_wrapper_B.b_c1 * (int32_T)
                    tdsp_model_wrapper_B.b_c1, &tdsp_model_wrapper_B.r50.chunks
                    [0U], 2);

    /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r50.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r49.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r48.chunks[0U],
                 &tdsp_model_wrapper_B.r49.chunks[0U],
                 &tdsp_model_wrapper_B.r47.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r47.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 61U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r46.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r46.chunks[0U], 2, 61U,
                  &tdsp_model_wrapper_B.r45.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r45.chunks[0U], 2, 29U,
                      &tdsp_model_wrapper_B.r44.chunks[0U], 2);
    tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
      (&tdsp_model_wrapper_B.r44.chunks[0U], 2);
    if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
      tdsp_model_wrapper_B.u_c = 4294967295ULL;
    }

    if ((uint32_T)tdsp_model_wrapper_B.u_c <= 0U) {
      rtb_imu_dt_s = 0U;
    } else {
      if ((uint32_T)tdsp_model_wrapper_B.u_c > 65535U) {
        normBitsVal = 16;
      } else {
        normBitsVal = 0;
      }

      tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c >> normBitsVal;
      if (tdsp_model_wrapper_B.s > 255U) {
        tdsp_model_wrapper_B.s >>= 8;
        normBitsVal = (int16_T)(normBitsVal | 8);
      }

      if (tdsp_model_wrapper_B.s > 15U) {
        tdsp_model_wrapper_B.s >>= 4;
        normBitsVal = (int16_T)(normBitsVal | 4);
      }

      if (tdsp_model_wrapper_B.s > 3U) {
        tdsp_model_wrapper_B.s >>= 2;
        normBitsVal = (int16_T)(normBitsVal | 2);
      }

      tdsp_model_wrapper_B.s >>= 1;
      if (tdsp_model_wrapper_B.s > 32767U) {
        tdsp_model_wrapper_B.s = 32767U;
      }

      tdsp_model_wrapper_B.idx_k = (int32_T)((uint32_T)normBitsVal |
        tdsp_model_wrapper_B.s) + 1;
      if (tdsp_model_wrapper_B.idx_k > 32767) {
        tdsp_model_wrapper_B.idx_k = 32767;
      }

      if (tdsp_model_wrapper_B.idx_k - 31 >= 0) {
        tdsp_model_wrapper_B.u_c = (tdsp_model_wrapper_B.u_c << 32) >>
          (tdsp_model_wrapper_B.idx_k - 31);
        tdsp_model_wrapper_B.u_c = (uint64_T)((tdsp_model_wrapper_B.u_c &
          1073741824ULL) != 0ULL) + (tdsp_model_wrapper_B.u_c >> 31);
        if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
          tdsp_model_wrapper_B.u_c = 4294967295ULL;
        }

        tdsp_model_wrapper_B.y = (int64_T)tdsp_model_wrapper_B.u_c << 1;
      } else {
        tdsp_model_wrapper_B.u_c <<= 31 - tdsp_model_wrapper_B.idx_k;
        if (tdsp_model_wrapper_B.u_c > 2147483647ULL) {
          tdsp_model_wrapper_B.s = MAX_uint32_T;
        } else {
          tdsp_model_wrapper_B.s = (uint32_T)tdsp_model_wrapper_B.u_c << 1;
        }

        tdsp_model_wrapper_B.y = (int64_T)tdsp_model_wrapper_B.s << 1;
      }

      normBitsVal = (int16_T)((tdsp_model_wrapper_B.idx_k - 31) >> 1);
      if (normBitsVal << 1 != tdsp_model_wrapper_B.idx_k - 31) {
        tdsp_model_wrapper_B.y <<= 1;
      }

      tdsp_model_wrapper_B.xNrm = tdsp_model_wrapper_B.y + 2147483648LL;
      tdsp_model_wrapper_B.y = ((uint64_T)(tdsp_model_wrapper_B.y - 2147483648LL)
        & 68719476736ULL) != 0ULL ? (tdsp_model_wrapper_B.y - 2147483648LL) |
        -68719476736LL : (int64_T)((uint64_T)(tdsp_model_wrapper_B.y -
        2147483648LL) & 68719476735ULL);
      tdsp_model_wrapper_B.k = 4;
      for (tdsp_model_wrapper_B.idx_k = 0; tdsp_model_wrapper_B.idx_k < 31;
           tdsp_model_wrapper_B.idx_k++) {
        tdsp_model_wrapper_B.xtmp = tdsp_model_wrapper_B.xNrm >>
          (tdsp_model_wrapper_B.idx_k + 1);
        if (tdsp_model_wrapper_B.y < 0LL) {
          tdsp_model_wrapper_B.c1 = (tdsp_model_wrapper_B.y >>
            (tdsp_model_wrapper_B.idx_k + 1)) + tdsp_model_wrapper_B.xNrm;
          tdsp_model_wrapper_B.xNrm = ((uint64_T)tdsp_model_wrapper_B.c1 &
            68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.c1 | -68719476736LL :
            (int64_T)((uint64_T)tdsp_model_wrapper_B.c1 & 68719476735ULL);
          tdsp_model_wrapper_B.c1 = tdsp_model_wrapper_B.y +
            tdsp_model_wrapper_B.xtmp;
          tdsp_model_wrapper_B.y = ((uint64_T)tdsp_model_wrapper_B.c1 &
            68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.c1 | -68719476736LL :
            (int64_T)((uint64_T)tdsp_model_wrapper_B.c1 & 68719476735ULL);
        } else {
          tdsp_model_wrapper_B.c1 = tdsp_model_wrapper_B.xNrm -
            (tdsp_model_wrapper_B.y >> (tdsp_model_wrapper_B.idx_k + 1));
          tdsp_model_wrapper_B.xNrm = ((uint64_T)tdsp_model_wrapper_B.c1 &
            68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.c1 | -68719476736LL :
            (int64_T)((uint64_T)tdsp_model_wrapper_B.c1 & 68719476735ULL);
          tdsp_model_wrapper_B.c1 = tdsp_model_wrapper_B.y -
            tdsp_model_wrapper_B.xtmp;
          tdsp_model_wrapper_B.y = ((uint64_T)tdsp_model_wrapper_B.c1 &
            68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.c1 | -68719476736LL :
            (int64_T)((uint64_T)tdsp_model_wrapper_B.c1 & 68719476735ULL);
        }

        if (tdsp_model_wrapper_B.idx_k + 1 == tdsp_model_wrapper_B.k) {
          tdsp_model_wrapper_B.xtmp = tdsp_model_wrapper_B.xNrm >>
            (tdsp_model_wrapper_B.idx_k + 1);
          if (tdsp_model_wrapper_B.y < 0LL) {
            tdsp_model_wrapper_B.c1 = (tdsp_model_wrapper_B.y >>
              (tdsp_model_wrapper_B.idx_k + 1)) + tdsp_model_wrapper_B.xNrm;
            tdsp_model_wrapper_B.xNrm = ((uint64_T)tdsp_model_wrapper_B.c1 &
              68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.c1 | -68719476736LL
              : (int64_T)((uint64_T)tdsp_model_wrapper_B.c1 & 68719476735ULL);
            tdsp_model_wrapper_B.c1 = tdsp_model_wrapper_B.y +
              tdsp_model_wrapper_B.xtmp;
            tdsp_model_wrapper_B.y = ((uint64_T)tdsp_model_wrapper_B.c1 &
              68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.c1 | -68719476736LL
              : (int64_T)((uint64_T)tdsp_model_wrapper_B.c1 & 68719476735ULL);
          } else {
            tdsp_model_wrapper_B.c1 = tdsp_model_wrapper_B.xNrm -
              (tdsp_model_wrapper_B.y >> (tdsp_model_wrapper_B.idx_k + 1));
            tdsp_model_wrapper_B.xNrm = ((uint64_T)tdsp_model_wrapper_B.c1 &
              68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.c1 | -68719476736LL
              : (int64_T)((uint64_T)tdsp_model_wrapper_B.c1 & 68719476735ULL);
            tdsp_model_wrapper_B.c1 = tdsp_model_wrapper_B.y -
              tdsp_model_wrapper_B.xtmp;
            tdsp_model_wrapper_B.y = ((uint64_T)tdsp_model_wrapper_B.c1 &
              68719476736ULL) != 0ULL ? tdsp_model_wrapper_B.c1 | -68719476736LL
              : (int64_T)((uint64_T)tdsp_model_wrapper_B.c1 & 68719476735ULL);
          }

          tdsp_model_wrapper_B.k = 3 * tdsp_model_wrapper_B.k + 1;
        }
      }

      tdsp_model_wrapper_B.u_c = 41489283328ULL;
      sLong2MultiWord(tdsp_model_wrapper_B.xNrm,
                      &tdsp_model_wrapper_B.r48.chunks[0U], 2);
      sMultiWordShl(&tdsp_model_wrapper_B.r48.chunks[0U], 2, 37U,
                    &tdsp_model_wrapper_B.r47.chunks[0U], 2);
      sMultiWord2MultiWord(&tdsp_model_wrapper_B.r47.chunks[0U], 2,
                           &tdsp_model_wrapper_B.r19.chunks[0U], 2);
      MultiWordUnsignedWrap(&tdsp_model_wrapper_B.r19.chunks[0U], 2, 54U,
                            &tdsp_model_wrapper_B.r18.chunks[0U]);
      uMultiWordShr(&tdsp_model_wrapper_B.r18.chunks[0U], 2, (uint32_T)
                    -normBitsVal, &tdsp_model_wrapper_B.r17.chunks[0U], 2);
      ssuMultiWordMul(&tdsp_model_wrapper_B.u_c, 1,
                      &tdsp_model_wrapper_B.r17.chunks[0U], 2,
                      &tdsp_model_wrapper_B.r46.chunks[0U], 2);
      sMultiWordShrNear(&tdsp_model_wrapper_B.r46.chunks[0U], 2, 74U,
                        &tdsp_model_wrapper_B.r45.chunks[0U], 2);
      tdsp_model_wrapper_B.u_c = sMultiWord2uLongSat
        (&tdsp_model_wrapper_B.r45.chunks[0U], 2);
      if (tdsp_model_wrapper_B.u_c > 4294967295ULL) {
        tdsp_model_wrapper_B.u_c = 4294967295ULL;
      }

      rtb_imu_dt_s = (uint32_T)tdsp_model_wrapper_B.u_c;
    }

    if (rtb_imu_dt_s == 0U) {
      /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
      if ((int32_T)tdsp_model_wrapper_B.c_c < 0) {
        tdsp_model_wrapper_B.c1 = MIN_int64_T;
      } else {
        tdsp_model_wrapper_B.c1 = MAX_int64_T;
      }

      /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    } else {
      /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
      tdsp_model_wrapper_B.c1 = ((int64_T)(int32_T)tdsp_model_wrapper_B.c_c <<
        32) / rtb_imu_dt_s;

      /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    }

    tdsp_model_wrapper_B.c1 = (((uint64_T)tdsp_model_wrapper_B.c1 & 1ULL) !=
      0ULL) + (tdsp_model_wrapper_B.c1 >> 1);
    if (tdsp_model_wrapper_B.c1 > 2147483647LL) {
      tdsp_model_wrapper_B.c1 = 2147483647LL;
    } else if (tdsp_model_wrapper_B.c1 < -2147483648LL) {
      tdsp_model_wrapper_B.c1 = -2147483648LL;
    }

    tdsp_model_wrapper_DW.Delay_DSTATE[0] = (int32_T)tdsp_model_wrapper_B.c1;
    if (rtb_imu_dt_s == 0U) {
      /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
      if ((int32_T)tdsp_model_wrapper_B.c_varargin_1 < 0) {
        tdsp_model_wrapper_B.c1 = MIN_int64_T;
      } else {
        tdsp_model_wrapper_B.c1 = MAX_int64_T;
      }

      /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    } else {
      /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
      tdsp_model_wrapper_B.c1 = ((int64_T)(int32_T)
        tdsp_model_wrapper_B.c_varargin_1 << 32) / rtb_imu_dt_s;

      /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    }

    tdsp_model_wrapper_B.c1 = (((uint64_T)tdsp_model_wrapper_B.c1 & 1ULL) !=
      0ULL) + (tdsp_model_wrapper_B.c1 >> 1);
    if (tdsp_model_wrapper_B.c1 > 2147483647LL) {
      tdsp_model_wrapper_B.c1 = 2147483647LL;
    } else if (tdsp_model_wrapper_B.c1 < -2147483648LL) {
      tdsp_model_wrapper_B.c1 = -2147483648LL;
    }

    tdsp_model_wrapper_DW.Delay_DSTATE[1] = (int32_T)tdsp_model_wrapper_B.c1;
    if (rtb_imu_dt_s == 0U) {
      /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
      if ((int32_T)tdsp_model_wrapper_B.ytmp < 0) {
        tdsp_model_wrapper_B.c1 = MIN_int64_T;
      } else {
        tdsp_model_wrapper_B.c1 = MAX_int64_T;
      }

      /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    } else {
      /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
      tdsp_model_wrapper_B.c1 = ((int64_T)(int32_T)tdsp_model_wrapper_B.ytmp <<
        32) / rtb_imu_dt_s;

      /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    }

    tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.c1 & 1ULL) !=
      0ULL) + (tdsp_model_wrapper_B.c1 >> 1);
    if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
      tdsp_model_wrapper_B.ytmp = 2147483647LL;
    } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
      tdsp_model_wrapper_B.ytmp = -2147483648LL;
    }

    tdsp_model_wrapper_DW.Delay_DSTATE[2] = (int32_T)tdsp_model_wrapper_B.ytmp;
    if (rtb_imu_dt_s == 0U) {
      /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
      if ((int32_T)tdsp_model_wrapper_B.b_c1 < 0) {
        tdsp_model_wrapper_B.c1 = MIN_int64_T;
      } else {
        tdsp_model_wrapper_B.c1 = MAX_int64_T;
      }

      /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    } else {
      /* Outputs for Atomic SubSystem: '<S8>/calc_q_orientation' */
      tdsp_model_wrapper_B.c1 = ((int64_T)(int32_T)tdsp_model_wrapper_B.b_c1 <<
        32) / rtb_imu_dt_s;

      /* End of Outputs for SubSystem: '<S8>/calc_q_orientation' */
    }

    tdsp_model_wrapper_B.ytmp = (((uint64_T)tdsp_model_wrapper_B.c1 & 1ULL) !=
      0ULL) + (tdsp_model_wrapper_B.c1 >> 1);
    if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
      tdsp_model_wrapper_B.ytmp = 2147483647LL;
    } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
      tdsp_model_wrapper_B.ytmp = -2147483648LL;
    }

    tdsp_model_wrapper_DW.Delay_DSTATE[3] = (int32_T)tdsp_model_wrapper_B.ytmp;

    /* End of MATLAB Function: '<S17>/normalization_FixPt' */
    /* End of Outputs for SubSystem: '<S8>/normalization' */

    /* Outputs for Atomic SubSystem: '<S8>/qn_to_theta_z' */
    /* MATLAB Function: '<S18>/qn_to_theta_z_FixPt' */
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[0] *
                    tdsp_model_wrapper_DW.Delay_DSTATE[3],
                    &tdsp_model_wrapper_B.r53.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r53.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r52.chunks[0U]);
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[1] *
                    tdsp_model_wrapper_DW.Delay_DSTATE[2],
                    &tdsp_model_wrapper_B.r54.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r54.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r53.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r52.chunks[0U],
                 &tdsp_model_wrapper_B.r53.chunks[0U],
                 &tdsp_model_wrapper_B.r51.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r51.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r50.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r50.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r49.chunks[0U], 2);
    sMultiWordShl(&tdsp_model_wrapper_B.r49.chunks[0U], 2, 1U,
                  &tdsp_model_wrapper_B.r48.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r48.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r47.chunks[0U]);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r47.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r46.chunks[0U], 2);
    tdsp_model_wrapper_B.ytmp = MultiWord2sLong
      (&tdsp_model_wrapper_B.r46.chunks[0U]);
    if (tdsp_model_wrapper_B.ytmp > 2147483647LL) {
      tdsp_model_wrapper_B.ytmp = 2147483647LL;
    } else if (tdsp_model_wrapper_B.ytmp < -2147483648LL) {
      tdsp_model_wrapper_B.ytmp = -2147483648LL;
    }

    tdsp_model_wrapper_B.r51 = tmp;
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[2] *
                    tdsp_model_wrapper_DW.Delay_DSTATE[2],
                    &tdsp_model_wrapper_B.r59.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r59.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r58.chunks[0U]);
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.Delay_DSTATE[3] *
                    tdsp_model_wrapper_DW.Delay_DSTATE[3],
                    &tdsp_model_wrapper_B.r60.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r60.chunks[0U], 2, 63U,
                        &tdsp_model_wrapper_B.r59.chunks[0U]);
    MultiWordAdd(&tdsp_model_wrapper_B.r58.chunks[0U],
                 &tdsp_model_wrapper_B.r59.chunks[0U],
                 &tdsp_model_wrapper_B.r57.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r57.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r3.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r3.chunks[0U], 3, 63U,
                  &tdsp_model_wrapper_B.r2.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r56.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r56.chunks[0U], 2, 63U,
                  &tdsp_model_wrapper_B.r55.chunks[0U], 2);
    sMultiWordShl(&tdsp_model_wrapper_B.r55.chunks[0U], 2, 1U,
                  &tdsp_model_wrapper_B.r54.chunks[0U], 2);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r54.chunks[0U], 2, 61U,
                        &tdsp_model_wrapper_B.r53.chunks[0U]);
    MultiWordSignedWrap(&tdsp_model_wrapper_B.r53.chunks[0U], 2, 60U,
                        &tdsp_model_wrapper_B.r52.chunks[0U]);
    MultiWordSub(&tmp.chunks[0U], &tdsp_model_wrapper_B.r52.chunks[0U],
                 &tdsp_model_wrapper_B.r50.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r50.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 60U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r49.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r49.chunks[0U], 2, 60U,
                  &tdsp_model_wrapper_B.r48.chunks[0U], 2);
    sMultiWordShrNear(&tdsp_model_wrapper_B.r48.chunks[0U], 2, 30U,
                      &tdsp_model_wrapper_B.r47.chunks[0U], 2);
    tdsp_model_wrapper_B.b_c1 = MultiWord2sLong
      (&tdsp_model_wrapper_B.r47.chunks[0U]);
    if (tdsp_model_wrapper_B.b_c1 > 2147483647LL) {
      tdsp_model_wrapper_B.b_c1 = 2147483647LL;
    } else if (tdsp_model_wrapper_B.b_c1 < -2147483648LL) {
      tdsp_model_wrapper_B.b_c1 = -2147483648LL;
    }

    if ((int32_T)tdsp_model_wrapper_B.ytmp < 0) {
      tdsp_model_wrapper_B.c1 = -(int64_T)(int32_T)tdsp_model_wrapper_B.ytmp;
      y_quad_adjust = true;
      y_nonzero = true;
    } else {
      tdsp_model_wrapper_B.c1 = (int32_T)tdsp_model_wrapper_B.ytmp;
      y_quad_adjust = false;
      y_nonzero = ((int32_T)tdsp_model_wrapper_B.ytmp > 0);
    }

    if ((int32_T)tdsp_model_wrapper_B.b_c1 < 0) {
      tdsp_model_wrapper_B.b_c1 = -(int64_T)(int32_T)tdsp_model_wrapper_B.b_c1;
      x_quad_adjust = true;
    } else {
      tdsp_model_wrapper_B.b_c1 = (int32_T)tdsp_model_wrapper_B.b_c1;
      x_quad_adjust = false;
    }

    n_idx_0 = 0;
    tdsp_model_wrapper_B.xtmp = tdsp_model_wrapper_B.b_c1;
    tdsp_model_wrapper_B.ytmp = tdsp_model_wrapper_B.c1;
    for (tdsp_model_wrapper_B.idx_k = 0; tdsp_model_wrapper_B.idx_k < 31;
         tdsp_model_wrapper_B.idx_k++) {
      if (tdsp_model_wrapper_B.c1 < 0LL) {
        tdsp_model_wrapper_B.ytmp = tdsp_model_wrapper_B.b_c1 -
          tdsp_model_wrapper_B.ytmp;
        tdsp_model_wrapper_B.b_c1 = ((uint64_T)tdsp_model_wrapper_B.ytmp &
          8589934592ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp | -8589934592LL :
          (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp & 8589934591ULL);
        tdsp_model_wrapper_B.ytmp = tdsp_model_wrapper_B.c1 +
          tdsp_model_wrapper_B.xtmp;
        tdsp_model_wrapper_B.c1 = ((uint64_T)tdsp_model_wrapper_B.ytmp &
          8589934592ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp | -8589934592LL :
          (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp & 8589934591ULL);
        n_idx_0 -= inpLUT[tdsp_model_wrapper_B.idx_k];
      } else {
        tdsp_model_wrapper_B.ytmp += tdsp_model_wrapper_B.b_c1;
        tdsp_model_wrapper_B.b_c1 = ((uint64_T)tdsp_model_wrapper_B.ytmp &
          8589934592ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp | -8589934592LL :
          (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp & 8589934591ULL);
        tdsp_model_wrapper_B.ytmp = tdsp_model_wrapper_B.c1 -
          tdsp_model_wrapper_B.xtmp;
        tdsp_model_wrapper_B.c1 = ((uint64_T)tdsp_model_wrapper_B.ytmp &
          8589934592ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp | -8589934592LL :
          (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp & 8589934591ULL);
        n_idx_0 += inpLUT[tdsp_model_wrapper_B.idx_k];
      }

      tdsp_model_wrapper_B.xtmp = tdsp_model_wrapper_B.b_c1 >>
        (tdsp_model_wrapper_B.idx_k + 1);
      tdsp_model_wrapper_B.ytmp = tdsp_model_wrapper_B.c1 >>
        (tdsp_model_wrapper_B.idx_k + 1);
    }

    /* End of Outputs for SubSystem: '<S8>/qn_to_theta_z' */

    /* Update for Delay: '<S8>/Delay' */
    tdsp_model_wrapper_DW.icLoad = false;

    /* Outputs for Atomic SubSystem: '<S8>/qn_to_theta_z' */
    /* MATLAB Function: '<S18>/qn_to_theta_z_FixPt' */
    if (y_nonzero) {
      if (x_quad_adjust) {
        if (y_quad_adjust) {
          tdsp_model_wrapper_B.ytmp = n_idx_0 - 1686629713LL;
          if (n_idx_0 - 1686629713LL < -2147483648LL) {
            tdsp_model_wrapper_B.ytmp = -2147483648LL;
          }

          n_idx_0 = (int32_T)tdsp_model_wrapper_B.ytmp;
        } else {
          tdsp_model_wrapper_B.ytmp = 1686629713LL - n_idx_0;
          if (1686629713LL - n_idx_0 > 2147483647LL) {
            tdsp_model_wrapper_B.ytmp = 2147483647LL;
          }

          n_idx_0 = (int32_T)tdsp_model_wrapper_B.ytmp;
        }
      } else if (y_quad_adjust) {
        if (n_idx_0 <= MIN_int32_T) {
          n_idx_0 = MAX_int32_T;
        } else {
          n_idx_0 = -n_idx_0;
        }
      }
    } else if (x_quad_adjust) {
      n_idx_0 = 1686629713;
    } else {
      n_idx_0 = 0;
    }

    /* Outputs for Atomic SubSystem: '<S4>/MATLAB Function' */
    /* Outputs for Atomic SubSystem: '<S4>/calc_init' */
    /* MATLAB Function: '<S7>/MATLAB Function_FixPt' incorporates:
     *  Constant: '<Root>/n_directions'
     *  MATLAB Function: '<S18>/qn_to_theta_z_FixPt'
     *  MATLAB Function: '<S9>/calc_init_FixPt'
     */
    sLong2MultiWord((int64_T)tdsp_model_wrapper_DW.psi - n_idx_0,
                    &tdsp_model_wrapper_B.r51.chunks[0U], 2);

    /* End of Outputs for SubSystem: '<S4>/calc_init' */
    /* End of Outputs for SubSystem: '<S8>/qn_to_theta_z' */
    /* End of Outputs for SubSystem: '<S4>/RUN_CF_HEADTRACKING' */
    sMultiWordShl(&tdsp_model_wrapper_B.r51.chunks[0U], 2, 37U,
                  &tdsp_model_wrapper_B.r50.chunks[0U], 2);
    uLong2MultiWord(2158892032ULL, &tdsp_model_wrapper_B.r51.chunks[0U], 2);
    sMultiWordDivZero(&tdsp_model_wrapper_B.r50.chunks[0U], 2,
                      &tdsp_model_wrapper_B.r51.chunks[0U], 2,
                      &tdsp_model_wrapper_B.r2.chunks[0U], 3,
                      &tdsp_model_wrapper_B.r52.chunks[0U], 2,
                      &tdsp_model_wrapper_B.r53.chunks[0U], 2,
                      &tdsp_model_wrapper_B.r54.chunks[0U], 2);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r2.chunks[0U], 3,
      &tdsp_model_wrapper_B.r49.chunks[0U], 2);
    sMultiWord2MultiWord(&tdsp_model_wrapper_B.r49.chunks[0U], 2,
                         &tdsp_model_wrapper_B.r1.chunks[0U], 3);
    sMultiWordShl(&tdsp_model_wrapper_B.r1.chunks[0U], 3, 62U,
                  &tdsp_model_wrapper_B.r.chunks[0U], 3);
    sMultiWord2sMultiWordSat(&tdsp_model_wrapper_B.r.chunks[0U], 3,
      &tdsp_model_wrapper_B.r48.chunks[0U], 2);
    sMultiWordShr(&tdsp_model_wrapper_B.r48.chunks[0U], 2, 62U,
                  &tdsp_model_wrapper_B.u.chunks[0U], 2);
    if (sMultiWordLt(&tdsp_model_wrapper_B.u.chunks[0U], &tmp_0.chunks[0U], 2))
    {
      sMultiWordShrCeil(&tdsp_model_wrapper_B.u.chunks[0U], 2, 31U,
                        &tdsp_model_wrapper_B.r50.chunks[0U], 2);
      tdsp_model_wrapper_B.ytmp = MultiWord2sLong
        (&tdsp_model_wrapper_B.r50.chunks[0U]) - 1LL;
      if (tdsp_model_wrapper_B.ytmp > 34359738367LL) {
        tdsp_model_wrapper_B.ytmp = 34359738367LL;
      } else if (tdsp_model_wrapper_B.ytmp < -34359738368LL) {
        tdsp_model_wrapper_B.ytmp = -34359738368LL;
      }

      tdsp_model_wrapper_B.x = (tdsp_model_wrapper_B.ytmp + 1LL) >> 1;
      if (tdsp_model_wrapper_B.x > 17179869183LL) {
        tdsp_model_wrapper_B.x = 17179869183LL;
      } else if (tdsp_model_wrapper_B.x < -17179869184LL) {
        tdsp_model_wrapper_B.x = -17179869184LL;
      }
    } else {
      sMultiWordShr(&tdsp_model_wrapper_B.u.chunks[0U], 2, 31U,
                    &tdsp_model_wrapper_B.r49.chunks[0U], 2);
      tdsp_model_wrapper_B.x = (MultiWord2sLong
        (&tdsp_model_wrapper_B.r49.chunks[0U]) + 1LL) >> 1;
    }

    tdsp_model_wrapper_B.ytmp = (div_nde_s64_floor(tdsp_model_wrapper_B.x << 25,
      25LL) >> 26) * 3355443200LL;
    tdsp_model_wrapper_B.ytmp = (tdsp_model_wrapper_B.x << 26) - (((uint64_T)
      tdsp_model_wrapper_B.ytmp & 1152921504606846976ULL) != 0ULL ?
      tdsp_model_wrapper_B.ytmp | -1152921504606846976LL : (int64_T)((uint64_T)
      tdsp_model_wrapper_B.ytmp & 1152921504606846975ULL));
    tdsp_model_wrapper_B.ytmp = ((((uint64_T)tdsp_model_wrapper_B.ytmp &
      1152921504606846976ULL) != 0ULL ? tdsp_model_wrapper_B.ytmp |
      -1152921504606846976LL : (int64_T)((uint64_T)tdsp_model_wrapper_B.ytmp &
      1152921504606846975ULL)) + 33554432LL) >> 26;
    if (tdsp_model_wrapper_B.ytmp < 0LL) {
      tdsp_model_wrapper_B.ytmp = 0LL;
    } else if (tdsp_model_wrapper_B.ytmp > 4294967295LL) {
      tdsp_model_wrapper_B.ytmp = 4294967295LL;
    }

    tdsp_model_wrapper_B.idx = (uint32_T)tdsp_model_wrapper_B.ytmp;

    /* End of MATLAB Function: '<S7>/MATLAB Function_FixPt' */
    /* End of Outputs for SubSystem: '<S4>/MATLAB Function' */
  }

  /* End of RelationalOperator: '<S2>/FixPt Relational Operator' */
  /* End of Outputs for SubSystem: '<Root>/HEADTRACKING' */

  /* RateTransition: '<Root>/Rate Transition4' */
  tdsp_model_wrapper_DW.RateTransition4_Buffer0 = tdsp_model_wrapper_B.idx;

  /* Update for UnitDelay: '<S2>/Delay Input1'
   *
   * Block description for '<S2>/Delay Input1':
   *
   *  Store in Global RAM
   */
  tdsp_model_wrapper_DW.DelayInput1_DSTATE =
    tdsp_model_wrapper_B.RateTransition2;

  /* Update for UnitDelay: '<S3>/UD'
   *
   * Block description for '<S3>/UD':
   *
   *  Store in Global RAM
   */
  tdsp_model_wrapper_DW.UD_DSTATE = tdsp_model_wrapper_B.RateTransition2;
}

/* Model initialize function */
void tdsp_model_wrapper_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)tdsp_model_wrapper_M, 0,
                sizeof(RT_MODEL_tdsp_model_wrapper_T));

  /* block I/O */
  (void) memset(((void *) &tdsp_model_wrapper_B), 0,
                sizeof(B_tdsp_model_wrapper_T));

  /* states (dwork) */
  (void) memset((void *)&tdsp_model_wrapper_DW, 0,
                sizeof(DW_tdsp_model_wrapper_T));

  /* external inputs */
  (void)memset(&tdsp_model_wrapper_U, 0, sizeof(ExtU_tdsp_model_wrapper_T));

  /* external outputs */
  tdsp_model_wrapper_Y.audio_out = 0;
  tdsp_model_wrapper_PrevZCX.Delay_Reset_ZCE = UNINITIALIZED_ZCSIG;

  /* SystemInitialize for Enabled SubSystem: '<Root>/HEADTRACKING' */
  /* SystemInitialize for Chart: '<S4>/INIT-RUN-CHART' */
  tdsp_model_wrapper_DW.counter_i = 0U;
  tdsp_model_wrapper_B.reset = true;
  tdsp_model_wrapper_B.collect = false;
  tdsp_model_wrapper_B.finalize = false;
  tdsp_model_wrapper_DW.is_active_c1_tdsp_model_wrapper = 0U;
  tdsp_model_wrapper_DW.is_c1_tdsp_model_wrapper =
    tdsp_model_w_IN_NO_ACTIVE_CHILD;

  /* SystemInitialize for Atomic SubSystem: '<S4>/RUN_CF_HEADTRACKING' */
  /* InitializeConditions for Delay: '<S8>/Delay' */
  tdsp_model_wrapper_DW.icLoad = true;

  /* End of SystemInitialize for SubSystem: '<S4>/RUN_CF_HEADTRACKING' */

  /* SystemInitialize for Atomic SubSystem: '<S4>/calc_init' */
  /* SystemInitialize for MATLAB Function: '<S9>/calc_init_FixPt' */
  tdsp_model_wrapper_DW.q[0] = 1073741824;
  tdsp_model_wrapper_DW.q[1] = 0;
  tdsp_model_wrapper_DW.q[2] = 0;
  tdsp_model_wrapper_DW.q[3] = 0;
  tdsp_model_wrapper_DW.counter = 0U;
  tdsp_model_wrapper_DW.g_sum[0] = 0;
  tdsp_model_wrapper_DW.a_sum[0] = 0;
  tdsp_model_wrapper_DW.gb[0] = 0;
  tdsp_model_wrapper_DW.g_sum[1] = 0;
  tdsp_model_wrapper_DW.a_sum[1] = 0;
  tdsp_model_wrapper_DW.gb[1] = 0;
  tdsp_model_wrapper_DW.g_sum[2] = 0;
  tdsp_model_wrapper_DW.a_sum[2] = 0;
  tdsp_model_wrapper_DW.gb[2] = 0;
  tdsp_model_wrapper_DW.psi = 0;

  /* End of SystemInitialize for SubSystem: '<S4>/calc_init' */
  /* End of SystemInitialize for SubSystem: '<Root>/HEADTRACKING' */

  /* SystemInitialize for Atomic SubSystem: '<Root>/HRIR_SELECTION_AND_FILTERING' */
  /* InitializeConditions for DiscreteFir: '<S5>/Discrete FIR Filter' */
  tdsp_model_wrapper_DW.DiscreteFIRFilter_circBuf = 0;
  memset(&tdsp_model_wrapper_DW.DiscreteFIRFilter_states[0], 0, 217U * sizeof
         (int16_T));

  /* End of SystemInitialize for SubSystem: '<Root>/HRIR_SELECTION_AND_FILTERING' */
}

/* Model terminate function */
void tdsp_model_wrapper_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
