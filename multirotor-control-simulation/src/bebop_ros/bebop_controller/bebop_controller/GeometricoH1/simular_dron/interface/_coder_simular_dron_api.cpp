//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: _coder_simular_dron_api.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

// Include Files
#include "_coder_simular_dron_api.h"
#include "_coder_simular_dron_mex.h"
#include "coder_array_mex.h"

// Variable Definitions
emlrtCTX emlrtRootTLSGlobal{nullptr};

emlrtContext emlrtContextGlobal{
    true,                                                 // bFirstTime
    false,                                                // bInitialized
    131691U,                                              // fVersionInfo
    nullptr,                                              // fErrorFunction
    "simular_dron",                                       // fFunctionName
    nullptr,                                              // fRTCallStack
    false,                                                // bDebugMode
    {2045744189U, 2170104910U, 2743257031U, 4284093946U}, // fSigWrd
    nullptr                                               // fSigMem
};

// Function Declarations
static void emlrtExitTimeCleanupDtorFcn(void *r);

static const mxArray *emlrt_marshallOut(const struct0_T &u);

static const mxArray *emlrt_marshallOut(const real_T u[3]);

static const mxArray *emlrt_marshallOut(real_T u_data[], const int32_T &u_size);

static const mxArray *emlrt_marshallOut(coder::array<real_T, 2U> &u);

// Function Definitions
//
// Arguments    : void *r
// Return Type  : void
//
static void emlrtExitTimeCleanupDtorFcn(void *r)
{
  emlrtExitTimeCleanup(&emlrtContextGlobal);
}

//
// Arguments    : const struct0_T &u
// Return Type  : const mxArray *
//
static const mxArray *emlrt_marshallOut(const struct0_T &u)
{
  static const char_T *sv[5]{"rms", "max_abs", "iae", "att_rms", "thrust_rms"};
  const mxArray *b_y;
  const mxArray *c_y;
  const mxArray *m;
  const mxArray *y;
  y = nullptr;
  emlrtAssign(&y, emlrtCreateStructMatrix(1, 1, 5, (const char_T **)&sv[0]));
  emlrtSetFieldR2017b(y, 0, "rms", emlrt_marshallOut(u.rms), 0);
  emlrtSetFieldR2017b(y, 0, "max_abs", emlrt_marshallOut(u.max_abs), 1);
  emlrtSetFieldR2017b(y, 0, "iae", emlrt_marshallOut(u.iae), 2);
  b_y = nullptr;
  m = emlrtCreateDoubleScalar(u.att_rms);
  emlrtAssign(&b_y, m);
  emlrtSetFieldR2017b(y, 0, "att_rms", b_y, 3);
  c_y = nullptr;
  m = emlrtCreateDoubleScalar(u.thrust_rms);
  emlrtAssign(&c_y, m);
  emlrtSetFieldR2017b(y, 0, "thrust_rms", c_y, 4);
  return y;
}

//
// Arguments    : const real_T u[3]
// Return Type  : const mxArray *
//
static const mxArray *emlrt_marshallOut(const real_T u[3])
{
  static const int32_T iv[2]{1, 3};
  const mxArray *m;
  const mxArray *y;
  real_T *pData;
  y = nullptr;
  m = emlrtCreateNumericArray(2, (const void *)&iv[0], mxDOUBLE_CLASS, mxREAL);
  pData = emlrtMxGetPr(m);
  pData[0] = u[0];
  pData[1] = u[1];
  pData[2] = u[2];
  emlrtAssign(&y, m);
  return y;
}

//
// Arguments    : real_T u_data[]
//                const int32_T &u_size
// Return Type  : const mxArray *
//
static const mxArray *emlrt_marshallOut(real_T u_data[], const int32_T &u_size)
{
  static const int32_T i{0};
  const mxArray *m;
  const mxArray *y;
  void *existingData;
  y = nullptr;
  m = emlrtCreateNumericArray(1, (const void *)&i, mxDOUBLE_CLASS, mxREAL);
  existingData = emlrtMxGetData((mxArray *)m);
  if (existingData != (void *)&u_data[0]) {
    emlrtFreeMex(existingData);
  }
  emlrtMxSetData((mxArray *)m, &u_data[0]);
  emlrtSetDimensions((mxArray *)m, &u_size, 1);
  emlrtAssign(&y, m);
  return y;
}

//
// Arguments    : coder::array<real_T, 2U> &u
// Return Type  : const mxArray *
//
static const mxArray *emlrt_marshallOut(coder::array<real_T, 2U> &u)
{
  static const int32_T iv[2]{0, 0};
  const mxArray *m;
  const mxArray *y;
  void *existingData;
  y = nullptr;
  m = emlrtCreateNumericArray(2, (const void *)&iv[0], mxDOUBLE_CLASS, mxREAL);
  existingData = emlrtMxGetData((mxArray *)m);
  if (existingData != (void *)&u[0]) {
    emlrtFreeMex(existingData);
  }
  emlrtMxSetData((mxArray *)m, &u[0]);
  emlrtSetDimensions((mxArray *)m, u.size(), 2);
  u.set_owner(false);
  emlrtAssign(&y, m);
  return y;
}

//
// Arguments    : int32_T nlhs
//                const mxArray *plhs[6]
// Return Type  : void
//
void simular_dron_api(int32_T nlhs, const mxArray *plhs[6])
{
  coder::array<real_T, 2U> XA;
  coder::array<real_T, 2U> XB;
  emlrtStack st{
      nullptr, // site
      nullptr, // tls
      nullptr  // prev
  };
  struct0_T MA;
  struct0_T MB;
  real_T(*tA_data)[4001];
  real_T(*tB_data)[4001];
  int32_T tA_size;
  int32_T tB_size;
  st.tls = emlrtRootTLSGlobal;
  tA_data = (real_T(*)[4001])mxMalloc(sizeof(real_T[4001]));
  tB_data = (real_T(*)[4001])mxMalloc(sizeof(real_T[4001]));
  emlrtHeapReferenceStackEnterFcnR2012b(&st);
  // Invoke the target function
  simular_dron(&MA, &MB, *tA_data, &tA_size, XA, *tB_data, &tB_size, XB);
  // Marshall function outputs
  plhs[0] = emlrt_marshallOut(MA);
  if (nlhs > 1) {
    plhs[1] = emlrt_marshallOut(MB);
  }
  if (nlhs > 2) {
    plhs[2] = emlrt_marshallOut(*tA_data, tA_size);
  }
  if (nlhs > 3) {
    plhs[3] = emlrt_marshallOut(XA);
  }
  if (nlhs > 4) {
    plhs[4] = emlrt_marshallOut(*tB_data, tB_size);
  }
  if (nlhs > 5) {
    plhs[5] = emlrt_marshallOut(XB);
  }
  emlrtHeapReferenceStackLeaveFcnR2012b(&st);
}

//
// Arguments    : void
// Return Type  : void
//
void simular_dron_atexit()
{
  emlrtStack st{
      nullptr, // site
      nullptr, // tls
      nullptr  // prev
  };
  mexFunctionCreateRootTLS();
  st.tls = emlrtRootTLSGlobal;
  emlrtPushHeapReferenceStackR2021a(&st, false, nullptr,
                                    (void *)&emlrtExitTimeCleanupDtorFcn,
                                    nullptr, nullptr, nullptr);
  emlrtEnterRtStackR2012b(&st);
  emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
  simular_dron_xil_terminate();
  simular_dron_xil_shutdown();
  emlrtExitTimeCleanup(&emlrtContextGlobal);
}

//
// Arguments    : void
// Return Type  : void
//
void simular_dron_initialize()
{
  emlrtStack st{
      nullptr, // site
      nullptr, // tls
      nullptr  // prev
  };
  mexFunctionCreateRootTLS();
  st.tls = emlrtRootTLSGlobal;
  emlrtClearAllocCountR2012b(&st, false, 0U, nullptr);
  emlrtEnterRtStackR2012b(&st);
  emlrtFirstTimeR2012b(emlrtRootTLSGlobal);
}

//
// Arguments    : void
// Return Type  : void
//
void simular_dron_terminate()
{
  emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
}

//
// File trailer for _coder_simular_dron_api.cpp
//
// [EOF]
//
