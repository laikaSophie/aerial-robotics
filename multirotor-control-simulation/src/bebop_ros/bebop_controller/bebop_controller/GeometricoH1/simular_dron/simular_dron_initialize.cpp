//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: simular_dron_initialize.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

// Include Files
#include "simular_dron_initialize.h"
#include "rt_nonfinite.h"
#include "simular_dron_data.h"
#include "omp.h"

// Function Definitions
//
// Arguments    : void
// Return Type  : void
//
void simular_dron_initialize()
{
  omp_init_nest_lock(&simular_dron_nestLockGlobal);
  isInitialized_simular_dron = true;
}

//
// File trailer for simular_dron_initialize.cpp
//
// [EOF]
//
