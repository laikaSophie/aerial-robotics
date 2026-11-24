//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
// File: main.cpp
//
// MATLAB Coder version            : 26.2
// C/C++ source code generated on  : 13-Nov-2026 11:31:47
//

/*************************************************************************/
/* This automatically generated example C++ main file shows how to call  */
/* entry-point functions that MATLAB Coder generated. You must customize */
/* this file for your application. Do not modify this file directly.     */
/* Instead, make a copy of this file, modify it, and integrate it into   */
/* your development environment.                                         */
/*                                                                       */
/* This file initializes entry-point function arguments to a default     */
/* size and value before calling the entry-point functions. It does      */
/* not store or use any values returned from the entry-point functions.  */
/* If necessary, it does pre-allocate memory for returned values.        */
/* You can use this file as a starting point for a main function that    */
/* you can deploy in your application.                                   */
/*                                                                       */
/* After you copy the file, and before you deploy it, you must make the  */
/* following changes:                                                    */
/* * For variable-size function arguments, change the example sizes to   */
/* the sizes that your application requires.                             */
/* * Change the example values of function arguments to the values that  */
/* your application requires.                                            */
/* * If the entry-point functions return values, store these values or   */
/* otherwise use them as required by your application.                   */
/*                                                                       */
/*************************************************************************/

// Include Files
#include "main.h"
#include "rt_nonfinite.h"
#include "simular_dron.h"
#include "simular_dron_initialize.h"
#include "simular_dron_terminate.h"
#include "simular_dron_types.h"
#include "coder_array.h"

// Function Definitions
//
// Arguments    : int argc
//                char **argv
// Return Type  : int
//
int main(int, char **)
{
  // Initialize the application.
  // You do not need to do this more than one time.
  simular_dron_initialize();
  // Invoke the entry-point functions.
  // You can call entry-point functions multiple times.
  main_simular_dron();
  // Terminate the application.
  // You do not need to do this more than one time.
  simular_dron_terminate();
  return 0;
}

//
// Arguments    : void
// Return Type  : void
//
void main_simular_dron()
{
  static double tA_data[4001];
  static double tB_data[4001];
  coder::array<double, 2U> XA;
  coder::array<double, 2U> XB;
  struct0_T MA;
  struct0_T MB;
  int tA_size;
  int tB_size;
  // Call the entry-point 'simular_dron'.
  simular_dron(&MA, &MB, tA_data, &tA_size, XA, tB_data, &tB_size, XB);
}

//
// File trailer for main.cpp
//
// [EOF]
//
